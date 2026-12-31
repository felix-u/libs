#if !defined(BASE_GPU_H)
#define BASE_GPU_H

typedef struct {
    V4 rectangle;
    V4 rounded_rectangle;
    f32 rounded_radius;
    u32 rounded_square_corners;
} Rectangle_Clip;

typedef u8 Text_Flags;
enum {
    Text_Flag_TABULAR_FIGURES = 1 << 0,
    Text_Flag_UNDERLINE       = 1 << 1,
    Text_Flag_STRIKETHROUGH   = 1 << 2,
    Text_Flag_MEASURE_TRAILING_SPACES = 1 << 3,
    Text_Flag_CENTER_LINES    = 1 << 4,
};
#define TEXT_FLAGS_AFFECTING_SHAPING (Text_Flag_TABULAR_FIGURES)

typedef enum {
    Text_Weight_Boost_NONE = 0,
    Text_Weight_Boost_STEM_DARKENING,
    Text_Weight_Boost_SQUARE_ROOT,

    Text_Weight_Boost_COUNT,
} Text_Weight_Boost;

static Text_Measurement base_gpu_draw_or_measure_text(Platform *platform, String font_file, String text, V2 position, f32 font_size, f32 font_weight, f32 optical_size, Text_Flags flags, f32 wrap_width, u32 color, Rectangle_Clip clip);

typedef u32 Icon_Id;
static void    base_gpu_draw_icon(Platform *platform, Icon_Id icon, f32 turns, V4 rectangle, u32 current_color, Rectangle_Clip clip, f32 outline_width);
static Icon_Id base_icon_from_embedded_file(Platform *platform, String name);
static V2      base_icon_size(Icon_Id icon);

typedef enum {
    Corner_TOP_LEFT,
    Corner_TOP_RIGHT,
    Corner_BOTTOM_LEFT,
    Corner_BOTTOM_RIGHT,

    Corner_COUNT,
} Corner;

typedef struct {
    V4 rectangle;
    Rectangle_Clip clip;
    u32 background_colors[Corner_COUNT];
    u32 border_color;
    f32 border_width;
    f32 corner_radii[Corner_COUNT];
    f32 shadow_standard_deviation;
    GPU_Texture_Id texture;
    V4 texture_rectangle;
    GPU_Texture_Filter texture_filter;
    M4 transform;
} Rectangle_Draw;

static void base_gpu_draw_rectangle(Platform *platform, const Rectangle_Draw *rectangle);


#endif // BASE_GPU_H


#if defined(BASE_GPU_IMPLEMENTATION)

static u32 gpu__cache_bucket(const GPU_Cache *cache, u64 key) {
    return (u32)(key ^ (key >> 32)) & ((1u << cache->exponent) - 1);
}

static void gpu__cache_link_as_newest(GPU_Cache *cache, u32 slot) {
    GPU_Cache_Entry *entry = &cache->entries[slot];
    entry->older_slot = cache->newest_slot;
    entry->newer_slot = 0;
    if (cache->newest_slot != 0) cache->entries[cache->newest_slot].newer_slot = slot;
    else cache->oldest_slot = slot;
    cache->newest_slot = slot;
}

static void gpu__cache_unlink(GPU_Cache *cache, u32 slot) {
    GPU_Cache_Entry *entry = &cache->entries[slot];
    if (entry->older_slot != 0) cache->entries[entry->older_slot].newer_slot = entry->newer_slot;
    else cache->oldest_slot = entry->newer_slot;
    if (entry->newer_slot != 0) cache->entries[entry->newer_slot].older_slot = entry->older_slot;
    else cache->newest_slot = entry->older_slot;
}

static GPU_Cache gpu__cache_make(Arena *persistent_arena, u32 exponent) {
    u32 capacity = 1u << exponent;
    GPU_Cache cache = {
        .entries = arena_make(persistent_arena, capacity + 1, GPU_Cache_Entry),
        .first_slot_from_bucket = arena_make(persistent_arena, capacity, u32),
        .exponent = exponent,
    };
    for (u32 slot = 1; slot <= capacity; slot += 1) gpu__cache_link_as_newest(&cache, slot);
    return cache;
}

static void gpu__cache_mark_used(GPU_Cache *cache, u32 slot, u64 frame_index) {
    GPU_Cache_Entry *entry = &cache->entries[slot];
    if (entry->last_used_frame != frame_index) {
        gpu__cache_unlink(cache, slot);
        gpu__cache_link_as_newest(cache, slot);
        entry->last_used_frame = frame_index;
    }
}

static u32 gpu__cache_oldest_evictable_slot(const GPU_Cache *cache) {
    u32 capacity = 1u << cache->exponent;
    u32 slot = cache->oldest_slot;
    bool searching = slot != 0;
    for (u32 slot_number = 0; searching && slot_number <= capacity; slot_number += 1) {
        GPU_Cache_Entry entry = cache->entries[slot];
        bool is_evictable = entry.is_used && !entry.must_not_be_evicted;
        if (!is_evictable) slot = entry.newer_slot;
        searching = !is_evictable && slot != 0;
    }
    assert(!searching);
    return slot;
}

#define GPU_MAX_MESHES_EXPONENT 12
#define GPU_MAX_TEXTURES_EXPONENT 10
#define GPU_ID_SLOT_BITS 20
#define GPU_ID_GENERATION_MASK ((1u << (32 - GPU_ID_SLOT_BITS)) - 1)
_Static_assert(GPU_MAX_MESHES_EXPONENT < GPU_ID_SLOT_BITS && GPU_MAX_TEXTURES_EXPONENT < GPU_ID_SLOT_BITS, "every cache slot fits in an Id");
static void gpu__cache_remove(GPU_Cache *cache, u32 slot) {
    GPU_Cache_Entry *entry = &cache->entries[slot];

    u32 *link = &cache->first_slot_from_bucket[gpu__cache_bucket(cache, entry->key)];
    u32 capacity = 1u << cache->exponent;
    u32 slot_number = 0;
    while (*link != slot && slot_number <= capacity) {
        slot_number += 1;
        link = &cache->entries[*link].next_in_bucket;
    }
    assert(slot_number <= capacity);
    *link = entry->next_in_bucket;

    gpu__cache_unlink(cache, slot);
    entry->older_slot = 0;
    entry->newer_slot = cache->oldest_slot;
    if (cache->oldest_slot != 0) cache->entries[cache->oldest_slot].older_slot = slot;
    else cache->newest_slot = slot;
    cache->oldest_slot = slot;
    entry->is_used = false;
    entry->must_not_be_evicted = false;
    entry->generation = (entry->generation + 1) & GPU_ID_GENERATION_MASK;
}

static u64 gpu__cached_mesh_byte_size(const GPU_Cached_Mesh *mesh) {
    return mesh->vertices_size + (u64)mesh->index_count * gpu_index_format_size[mesh->index_format];
}

static u64 gpu__cached_texture_byte_size(const GPU_Cached_Texture *texture) {
    enum { DEPTH_BYTES_PER_PIXEL = 4 };
    u64 pixel_count = (u64)texture->width * texture->height;
    u64 color_byte_size = pixel_count * gpu_texture_bytes_per_pixel[texture->format];
    u64 byte_size = color_byte_size;
    if (texture->flags & GPU_Texture_Flag_MIPMAPS) byte_size += color_byte_size / 3;
    if (texture->flags & GPU_Texture_Flag_DEPTH_BUFFER) byte_size += pixel_count * DEPTH_BYTES_PER_PIXEL;
    return byte_size;
}

static u32 gpu__id_from_slot(const GPU_Cache *cache, u32 slot) {
    return (cache->entries[slot].generation << GPU_ID_SLOT_BITS) | slot;
}

static u32 gpu__slot_from_id(const GPU_Cache *cache, u32 id, bool *ok) {
    u32 generation = id >> GPU_ID_SLOT_BITS;
    u32 capacity = 1u << cache->exponent;

    u32 slot = id & ((1u << GPU_ID_SLOT_BITS) - 1);
    bool slot_is_in_range = slot != 0 && slot <= capacity;
    u32 checked_slot = slot_is_in_range ? slot : 0;
    const GPU_Cache_Entry *entry = &cache->entries[checked_slot];
    bool is_valid = slot_is_in_range && entry->is_used && entry->generation == generation;

    *ok = is_valid;
    return is_valid ? slot : 0;
}

typedef struct {
    u32 slot;
    bool was_found;
} GPU_Cache_Lookup;

static void gpu__texture_delete(Platform *platform, u32 slot) {
    GPU_State *gpu = &platform->gpu;
    GPU_Cached_Texture *cached = &gpu->textures[slot];
    gpu_backend_texture_delete(platform, slot);
    gpu->cached_bytes -= gpu__cached_texture_byte_size(cached);
    *cached = (GPU_Cached_Texture){0};
}

static void gpu__evict_oldest(Platform *platform, GPU_Cache *cache) {
    GPU_State *gpu = &platform->gpu;
    u32 slot = gpu__cache_oldest_evictable_slot(cache);
    bool can_evict = slot != 0 && cache->entries[slot].last_used_frame != gpu->frame_index;
    if (!can_evict) panic("every cached GPU resource is a render target or was used this frame, so none can be evicted; raise GPU_MAX_*_EXPONENT or gpu.memory_limit_in_bytes");

    if (cache == &gpu->mesh_cache) {
        GPU_Cached_Mesh *cached = &gpu->meshes[slot];
        gpu_backend_mesh_delete(platform, slot);
        if (!cached->is_streamed) gpu->cached_bytes -= gpu__cached_mesh_byte_size(cached);
        *cached = (GPU_Cached_Mesh){0};
    } else {
        gpu__texture_delete(platform, slot);
    }

    gpu__cache_remove(cache, slot);
    gpu->stats.evictions += 1;
}

static void gpu__make_bytes_available(Platform *platform, u64 byte_count) {
    GPU_State *gpu = &platform->gpu;
    u32 evicted_count_max = (1u << gpu->mesh_cache.exponent) + (1u << gpu->texture_cache.exponent);
    for (u32 evicted_count = 0; evicted_count < evicted_count_max && gpu->cached_bytes + byte_count > gpu->memory_limit_in_bytes; evicted_count += 1) {
        u32 oldest_mesh = gpu__cache_oldest_evictable_slot(&gpu->mesh_cache);
        u64 mesh_frame = oldest_mesh != 0 ? gpu->mesh_cache.entries[oldest_mesh].last_used_frame : ~0ull;
        u32 oldest_texture = gpu__cache_oldest_evictable_slot(&gpu->texture_cache);
        u64 texture_frame = oldest_texture != 0 ? gpu->texture_cache.entries[oldest_texture].last_used_frame : ~0ull;
        gpu__evict_oldest(platform, mesh_frame <= texture_frame ? &gpu->mesh_cache : &gpu->texture_cache);
    }
}

static GPU_Cache_Lookup gpu__cache_find_or_insert(Platform *platform, GPU_Cache *cache, u64 key, bool is_keyed_by_content, bool may_insert, bool *ok) {
    GPU_Cache_Lookup lookup = {0};
    u32 bucket = gpu__cache_bucket(cache, key);
    u32 capacity = 1u << cache->exponent;
    u32 slot_number = 0;
    for (u32 slot = cache->first_slot_from_bucket[bucket]; slot != 0 && !lookup.was_found && slot_number <= capacity; slot = cache->entries[slot].next_in_bucket) {
        slot_number += 1;
        const GPU_Cache_Entry *entry = &cache->entries[slot];
        lookup.was_found = entry->key == key && entry->is_keyed_by_content == is_keyed_by_content;
        if (lookup.was_found) lookup.slot = slot;
    }
    assert(slot_number <= capacity);

    GPU_State *gpu = &platform->gpu;
    if (lookup.was_found) gpu__cache_mark_used(cache, lookup.slot, gpu->frame_index);
    else if (may_insert) {
        if (cache->entries[cache->oldest_slot].is_used) gpu__evict_oldest(platform, cache);

        lookup.slot = cache->oldest_slot;
        GPU_Cache_Entry *entry = &cache->entries[lookup.slot];
        assert(!entry->is_used);
        entry->key = key;
        entry->last_used_frame = gpu->frame_index;
        entry->is_used = true;
        entry->is_keyed_by_content = is_keyed_by_content;
        entry->next_in_bucket = cache->first_slot_from_bucket[bucket];
        cache->first_slot_from_bucket[bucket] = lookup.slot;
        gpu__cache_unlink(cache, lookup.slot);
        gpu__cache_link_as_newest(cache, lookup.slot);
    }

    *ok = lookup.slot != 0;
    return lookup;
}

static void gpu__command_push(Platform *platform, const GPU_Command *command) {
    GPU_State *gpu = &platform->gpu;
    gpu->commands = arena_array_reserve(platform->frame_arena, gpu->commands, gpu->command_count, &gpu->command_capacity, gpu->command_count + 1);
    gpu->commands[gpu->command_count] = *command;
    gpu->command_count += 1;
}

static u64 gpu__stream_push(Arena *frame_arena, META(invalidates) GPU_Stream *stream, const void *data, u64 size, u64 alignment) {
    u64 offset = (stream->size + alignment - 1) / alignment * alignment;
    u64 new_size = offset + size;
    stream->data = arena_array_reserve(frame_arena, stream->data, stream->size, &stream->capacity, new_size);
    memset(&stream->data[stream->size], 0, size_t_from_u64(offset - stream->size));
    memcpy(&stream->data[offset], data, size_t_from_u64(size));
    stream->size = new_size;
    return offset;
}

static void gpu__begin_frame(Platform *platform) {
    GPU_State *gpu = &platform->gpu;

    gpu->frame_index += 1;
    gpu->commands = 0;
    gpu->command_count = 0;
    gpu->has_read_this_frame = false;
    gpu->command_capacity = 0;
    for (GPU_Stream_Kind kind = 0; kind < GPU_Stream_Kind_COUNT; kind += 1) {
        gpu->streams[kind].data = 0;
        gpu->streams[kind].size = 0;
        gpu->streams[kind].capacity = 0;
    }
    gpu->stats = (GPU_Frame_Stats){0};
}

static void gpu__changed_area_add(GPU_Changed_Areas *changed, V4 area) {
    bool must_add_area = area.x < area.z && area.y < area.w;
    for (u32 round = 0; must_add_area && round <= GPU_MAX_CHANGED_AREAS; round += 1) {
        enum { AREA_CHECK_COUNT_MAX = (GPU_MAX_CHANGED_AREAS + 1) * (GPU_MAX_CHANGED_AREAS + 1) };
        for (u32 check_number = 0, i = 0; check_number < AREA_CHECK_COUNT_MAX && i < changed->count; check_number += 1) {
            V4 other = changed->areas[i];
            bool overlaps = area.x < other.z && other.x < area.z && area.y < other.w && other.y < area.w;
            if (overlaps) {
                area = (V4){ .x = MIN(area.x, other.x), .y = MIN(area.y, other.y), .z = MAX(area.z, other.z), .w = MAX(area.w, other.w) };
                changed->count -= 1;
                changed->areas[i] = changed->areas[changed->count];
                i = 0;
            } else i += 1;
        }
        changed->areas[changed->count] = area;
        changed->count += 1;

        must_add_area = changed->count > GPU_MAX_CHANGED_AREAS;
        if (must_add_area) {
            u32 first_joined = 0;
            u32 second_joined = 0;
            f32 least_added_size = 0;
            for (u32 first = 0; first < changed->count; first += 1) for (u32 second = first + 1; second < changed->count; second += 1) {
                V4 a = changed->areas[first];
                V4 b = changed->areas[second];
                V4 both = { .x = MIN(a.x, b.x), .y = MIN(a.y, b.y), .z = MAX(a.z, b.z), .w = MAX(a.w, b.w) };
                f32 added_size = (both.z - both.x) * (both.w - both.y) - (a.z - a.x) * (a.w - a.y) - (b.z - b.x) * (b.w - b.y);
                bool is_best = second_joined == 0 || added_size < least_added_size;
                if (is_best) {
                    first_joined = first;
                    second_joined = second;
                    least_added_size = added_size;
                    area = both;
                }
            }
            changed->count -= 1;
            changed->areas[second_joined] = changed->areas[changed->count];
            changed->count -= 1;
            changed->areas[first_joined] = changed->areas[changed->count];
        }
    }
}

static bool gpu__changed_areas_touch(const GPU_Changed_Areas *changed, V4 rectangle) {
    bool is_touched = false;
    for (u32 i = 0; i < changed->count && !is_touched; i += 1) {
        V4 area = changed->areas[i];
        is_touched = area.x < rectangle.z && rectangle.x < area.z && area.y < rectangle.w && rectangle.y < area.w;
    }
    return is_touched;
}

static bool gpu__changed_areas_add_dependent(Platform *platform, GPU_Changed_Areas *changed, V4 dependent, const GPU_Drawn *drawn) {
    V2 window_size = platform->frame.window_size;
    bool is_visible = drawn->left < drawn->right;
    f32 redrawn_left = floorf(is_visible ? MIN(dependent.x, (f32)drawn->left) : dependent.x);
    f32 redrawn_top = floorf(is_visible ? MIN(dependent.y, (f32)drawn->top) : dependent.y);
    f32 redrawn_right = ceilf(is_visible ? MAX(dependent.z, (f32)drawn->right) : dependent.z);
    f32 redrawn_bottom = ceilf(is_visible ? MAX(dependent.w, (f32)drawn->bottom) : dependent.w);
    V4 redrawn = {
        .x = MAX(redrawn_left, 0),
        .y = MAX(redrawn_top, 0),
        .z = MIN(redrawn_right, window_size.x),
        .w = MIN(redrawn_bottom, window_size.y),
    };
    bool is_covered = false;
    for (u32 i = 0; i < changed->count; i += 1) {
        V4 area = changed->areas[i];
        bool area_covers = area.x <= redrawn.x && area.y <= redrawn.y && redrawn.z <= area.z && redrawn.w <= area.w;
        is_covered = is_covered || area_covers;
    }
    bool has_dependent_bounds = dependent.x < dependent.z && dependent.y < dependent.w;
    bool must_grow = has_dependent_bounds && !is_covered && gpu__changed_areas_touch(changed, redrawn);
    if (must_grow) gpu__changed_area_add(changed, redrawn);
    return must_grow;
}

static void gpu__changed_areas_add_dependents(Platform *platform, GPU_Changed_Areas *changed, const GPU_Drawn *draws, const bool *dependent_is_whole) {
    bool must_check_dependents = changed->count > 0;
    GPU_State *gpu = &platform->gpu;
    u64 command_count = gpu->command_count;
    for (u64 round = 0; must_check_dependents && round <= command_count; round += 1) {
        must_check_dependents = false;
        for (u64 command_index = 0; command_index < command_count; command_index += 1) if (dependent_is_whole[command_index]) {
            bool has_grown = gpu__changed_areas_add_dependent(platform, changed, gpu->commands[command_index].draw.dependent_bounds, &draws[1 + command_index]);
            must_check_dependents = must_check_dependents || has_grown;
        }
    }
}

static V4 gpu__command_covered_area(Platform *platform, const GPU_Command *command) {
    V4 covered = { .z = platform->frame.window_size.x, .w = platform->frame.window_size.y };
    bool is_copy = command->kind == GPU_Command_Kind_COPY;
    const GPU_Draw *draw = &command->draw;
    bool is_draw = command->kind == GPU_Command_Kind_DRAW;
    bool has_bounds = is_draw && memcmp(&draw->bounds, &(V4){0}, sizeof draw->bounds) != 0;
    bool has_clip = is_draw && memcmp(&draw->clip, &(V4){0}, sizeof draw->clip) != 0;
    V4 limits[] = { has_bounds ? draw->bounds : covered, has_clip ? draw->clip : covered, is_copy ? draw->rectangle : covered };
    for (u32 i = 0; i < COUNT_OF(limits); i += 1) {
        V4 limit = { .x = floorf(limits[i].x), .y = floorf(limits[i].y), .z = ceilf(limits[i].z), .w = ceilf(limits[i].w) };
        covered = (V4){
            .x = MAX(covered.x, limit.x),
            .y = MAX(covered.y, limit.y),
            .z = MIN(covered.z, limit.z),
            .w = MIN(covered.w, limit.w),
        };
    }
    bool is_visible = covered.x < covered.z && covered.y < covered.w;
    if (!is_visible) covered = (V4){0};
    return covered;
}

static bool gpu__end_frame(Platform *platform) {
    GPU_State *gpu = &platform->gpu;
    u64 draw_count = 1 + gpu->command_count;
    GPU_Drawn *draws = arena_make(platform->frame_arena, size_t_from_u64(draw_count), GPU_Drawn);
    App_Frame_Info *frame = &platform->frame;
    u64 window_clear_hash = ds_hash_fx_64(&frame->window_size, sizeof frame->window_size);
    window_clear_hash = ds_hash_fx_64_update(window_clear_hash, &platform->clear_color, sizeof platform->clear_color);
    draws[0] = (GPU_Drawn){ .content_hash = window_clear_hash, .right = (i16)frame->window_size.x, .bottom = (i16)frame->window_size.y };
    typedef struct {
        u64 held_content_hash;
        bool is_drawn;
        bool is_sampled;
        bool must_be_drawn_when_sampled;
        bool is_needed;
        bool is_window_copy;
        bool shows_window;
        bool shown_window_changed;
        u8 padding[1];
    } Texture_Use;
    Texture_Use *texture_uses = arena_make(platform->frame_arena, (1u << GPU_MAX_TEXTURES_EXPONENT) + 1, Texture_Use);
    u64 command_count = gpu->command_count;
    for (u64 command_index = 0; command_index < command_count; command_index += 1) {
        GPU_Command *command = &gpu->commands[command_index];
        const GPU_Draw *draw = &command->draw;

        bool is_draw = command->kind == GPU_Command_Kind_DRAW;
        if (is_draw) {
            M4 clip_from_pixels = {0};
            const GPU_Cached_Texture *target = &gpu->textures[command->target_slot];
            V2 target_size = command->has_target ? (V2){ .x = (f32)target->width, .y = (f32)target->height } : frame->window_size;
            clip_from_pixels.columns[0] = (V4){ .x = 2.f / target_size.x, .y = 0, .z = 0, .w = 0 };
            f32 y_direction = command->has_target ? gpu->texture_target_y_direction : -1.f;
            clip_from_pixels.columns[1] = (V4){ .x = 0, .y = y_direction * 2.f / target_size.y, .z = 0, .w = 0 };
            clip_from_pixels.columns[2] = (V4){ .x = 0, .y = 0, .z = 1, .w = 0 };
            V2 origin = command->target_origin;
            clip_from_pixels.columns[3] = (V4){ .x = -1.f - 2.f * origin.x / target_size.x, .y = -y_direction * (1.f + 2.f * origin.y / target_size.y), .z = 0, .w = 1 };
            bool transform_is_zero = memcmp(&draw->transform, &(M4){0}, sizeof draw->transform) == 0;
            GPU_Shader_Input input = {
                .transform = transform_is_zero ? clip_from_pixels : calc_m4_mul_m4_column_major(clip_from_pixels, draw->transform),
                .rectangle = draw->rectangle,
                .target_size = target_size,
                .target_origin = origin,
                .target_y_direction = y_direction,
            };
            memcpy(gpu->streams[GPU_Stream_Kind_UNIFORM].data + command->input_offset, &input, GPU_SHADER_INPUT_BLOCK_SIZE);
        }

        typedef struct {
            u32 kind;
            u32 has_target;
            u32 target_slot;
            u32 clear_color;
            u32 copy_destination_slot;
            u32 shader_index;
            u32 has_mesh;
            u32 texture_slots[GPU_MAX_TEXTURES_PER_DRAW];
            u32 instance_count;
            u32 fixed_state;
            u32 cull_mode;
            V4 clip;
            V4 rectangle;
            V4 bounds;
            V4 dependent_bounds;
            V2 copy_offset;
            u64 mesh_content_hash;
            u64 arguments_size;
            u64 instances_size;
            u64 texture_pixels_versions[GPU_MAX_TEXTURES_PER_DRAW];
            u64 texture_drawn_content_hashes[GPU_MAX_TEXTURES_PER_DRAW];
        } Hashed_Command;
        _Static_assert(sizeof(Hashed_Command) == 216, "no padding, so equal commands hash equally");
        Hashed_Command hashed = {
            .kind = (u32)command->kind,
            .has_target = command->has_target,
            .target_slot = command->target_slot,
            .clear_color = command->clear_color,
            .copy_destination_slot = command->copy_destination_slot,
            .shader_index = draw->shader != 0 ? (u32)(draw->shader - gpu_shaders) : 0,
            .has_mesh = command->has_mesh,
            .instance_count = draw->instance_count,
            .fixed_state = (u32)draw->topology | ((u32)draw->blend_mode << 8) | ((u32)draw->depth_test << 16) | ((u32)draw->depth_write << 24),
            .cull_mode = (u32)draw->cull_mode,
            .clip = draw->clip,
            .rectangle = draw->rectangle,
            .bounds = draw->bounds,
            .dependent_bounds = draw->dependent_bounds,
            .copy_offset = command->copy_offset,
            .mesh_content_hash = command->has_mesh ? gpu->mesh_cache.entries[command->mesh_slot].key : 0,
            .arguments_size = draw->arguments.size,
            .instances_size = draw->instances.size,
        };
        memcpy(hashed.texture_slots, command->texture_slots, sizeof hashed.texture_slots);
        for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) {
            const GPU_Cached_Texture *texture = &gpu->textures[command->texture_slots[i]];
            hashed.texture_pixels_versions[i] = texture->pixels_version;
            hashed.texture_drawn_content_hashes[i] = texture->drawn_content_hash;
        }
        u64 content_hash = ds_hash_fx_64(&hashed, sizeof hashed);

        const u8 *uniform_data = gpu->streams[GPU_Stream_Kind_UNIFORM].data;
        if (is_draw) content_hash = ds_hash_fx_64_update(content_hash, uniform_data + command->input_offset, GPU_SHADER_INPUT_BLOCK_SIZE);
        if (draw->arguments.size > 0) content_hash = ds_hash_fx_64_update(content_hash, uniform_data + command->arguments_offset, draw->arguments.size);
        if (draw->instances.size > 0) {
            const u8 *vertex_data = gpu->streams[GPU_Stream_Kind_VERTEX].data;
            content_hash = ds_hash_fx_64_update(content_hash, vertex_data + command->instances_offset, draw->instances.size);
        }

        bool is_copy = command->kind == GPU_Command_Kind_COPY;
        bool copies_texture = is_copy && command->has_target;
        if (copies_texture) content_hash = ds_hash_fx_64_update(content_hash, &gpu->textures[command->target_slot].drawn_content_hash, sizeof(u64));

        u32 sampled_slots[GPU_MAX_TEXTURES_PER_DRAW + 1] = { copies_texture ? command->target_slot : 0 };
        if (is_draw) memcpy(&sampled_slots[1], command->texture_slots, sizeof command->texture_slots);
        bool copies_window = is_copy && !command->has_target;
        bool samples_texture_drawn_again = copies_window;
        bool samples_window_copy = false;
        bool samples_shown_window = false;
        for (u32 i = 0; i < COUNT_OF(sampled_slots); i += 1) {
            Texture_Use *sampled = &texture_uses[sampled_slots[i]];
            sampled->is_sampled = true;
            samples_texture_drawn_again = samples_texture_drawn_again || sampled->must_be_drawn_when_sampled;
            samples_window_copy = samples_window_copy || sampled->is_window_copy;
            samples_shown_window = samples_shown_window || sampled->shows_window;
        }
        bool has_dependent_bounds = draw->dependent_reach > 0 && draw->dependent_bounds.x < draw->dependent_bounds.z && draw->dependent_bounds.y < draw->dependent_bounds.w;
        command->samples_window_copy = samples_window_copy;
        bool samples_window = samples_window_copy || samples_shown_window;
        command->shows_window = is_draw && command->has_target && has_dependent_bounds && samples_window;

        bool is_draw_into_texture = command->has_target && command->kind != GPU_Command_Kind_READ;
        bool writes_texture = is_copy || is_draw_into_texture;
        if (writes_texture) {
            u32 written_slot = is_copy ? command->copy_destination_slot : command->target_slot;
            Texture_Use *written = &texture_uses[written_slot];
            u64 *drawn_content_hash = &gpu->textures[written_slot].drawn_content_hash;
            if (!written->is_drawn) {
                written->held_content_hash = *drawn_content_hash;
                *drawn_content_hash = 0;
            }
            bool all_draws_show_window = !written->is_drawn || written->shows_window == command->shows_window;
            assert(all_draws_show_window && "a texture that shows the window can only have draws with dependent bounds that sample the window");
            bool copy_replaces_all = is_copy && !!(gpu->textures[written_slot].flags & GPU_Texture_Flag_COPY_REPLACES_ALL);
            if (copy_replaces_all) *drawn_content_hash = 0;
            written->is_drawn = true;
            written->is_window_copy = copy_replaces_all && copies_window;
            written->shows_window = command->shows_window;
            bool content_may_be_old = written->must_be_drawn_when_sampled || samples_texture_drawn_again || written->is_sampled;
            written->must_be_drawn_when_sampled = !command->shows_window && content_may_be_old;
            *drawn_content_hash = ds_hash_fx_64_update(*drawn_content_hash, &content_hash, sizeof content_hash);
        }

        V4 covered = {0};
        if (!command->has_target) covered = gpu__command_covered_area(platform, command);

        draws[1 + command_index] = (GPU_Drawn){
            .content_hash = content_hash,
            .left = (i16)covered.x,
            .top = (i16)covered.y,
            .right = (i16)covered.z,
            .bottom = (i16)covered.w,
        };
    }

    bool *dependent_is_whole = arena_make(platform->frame_arena, size_t_from_u64(MAX(gpu->command_count, 1)), bool);
    for (u64 command_index = 0; command_index < command_count; command_index += 1) {
        const GPU_Command *command = &gpu->commands[command_index];
        bool samples_shown_window = false;
        for (u32 texture_index = 0; texture_index < GPU_MAX_TEXTURES_PER_DRAW; texture_index += 1) samples_shown_window = samples_shown_window || texture_uses[command->texture_slots[texture_index]].shows_window;
        bool reach_is_known = command->draw.dependent_reach > 0 && samples_shown_window && !command->has_target;
        dependent_is_whole[command_index] = !command->shows_window && !reach_is_known;
    }

    bool frame_is_unchanged = draw_count == gpu->presented_draw_count;
    frame_is_unchanged = frame_is_unchanged && memcmp(draws, gpu->presented_draws, size_t_from_u64(draw_count * sizeof *draws)) == 0;

    bool frame_is_needed = !frame_is_unchanged || gpu->has_read_this_frame;
    bool should_render = frame->window_size.x > 0 && frame->window_size.y > 0 && frame_is_needed;
    bool drawn_textures_are_lost = !should_render && !frame_is_unchanged;
    if (drawn_textures_are_lost) for (u32 slot = 1; slot <= (1u << GPU_MAX_TEXTURES_EXPONENT); slot += 1) if (texture_uses[slot].is_drawn) gpu->textures[slot].drawn_content_hash = texture_uses[slot].held_content_hash;

    if (should_render) {
        gpu->changed_areas_last_frame = gpu->changed_areas;
        gpu->changed_areas.count = 0;
    }

    V4 whole_window = { .z = frame->window_size.x, .w = frame->window_size.y };
    bool *shown_window_changed = arena_make(platform->frame_arena, size_t_from_u64(MAX(gpu->command_count, 1)), bool);
    bool whole_window_changed = false;
    u64 old_draw_index = 0;
    GPU_Command no_command = {0};
    for (u64 draw_index = 0; should_render && draw_index <= draw_count && !whole_window_changed; draw_index += 1) {
        enum { SEARCH_DRAW_COUNT_MAX = 64 };
        u64 search_end = MIN(old_draw_index + SEARCH_DRAW_COUNT_MAX, gpu->presented_draw_count);
        bool is_past_last_draw = draw_index == draw_count;
        u64 found_index = is_past_last_draw ? gpu->presented_draw_count : old_draw_index;
        while (!is_past_last_draw && found_index < search_end && gpu->presented_draws[found_index].content_hash != draws[draw_index].content_hash) found_index += 1;
        bool was_drawn_before = !is_past_last_draw && found_index < search_end;

        bool old_draws_are_gone = is_past_last_draw || was_drawn_before;
        const GPU_Drawn *changed_draws = old_draws_are_gone ? &gpu->presented_draws[old_draw_index] : &draws[draw_index];
        u64 changed_draw_count = old_draws_are_gone ? found_index - old_draw_index : 1;
        if (was_drawn_before) old_draw_index = found_index + 1;

        for (u64 changed_index = 0; changed_index < changed_draw_count && !whole_window_changed; changed_index += 1) {
            const GPU_Drawn *changed = &changed_draws[changed_index];
            V4 area = { .x = changed->left, .y = changed->top, .z = changed->right, .w = changed->bottom };
            gpu__changed_area_add(&gpu->changed_areas, area);
            V4 first_area = gpu->changed_areas.areas[0];
            whole_window_changed = gpu->changed_areas.count > 0 && first_area.x <= 0 && first_area.y <= 0 && first_area.z >= whole_window.z && first_area.w >= whole_window.w;
        }

        bool has_command = draw_index > 0 && !is_past_last_draw;
        u64 command_index = has_command ? draw_index - 1 : 0;
        GPU_Command *command = has_command ? &gpu->commands[command_index] : &no_command;
        const GPU_Draw *draw = &command->draw;
        V4 seen = draw->dependent_bounds;
        seen.z = MIN(seen.z, whole_window.z);
        seen.w = MIN(seen.w, whole_window.w);
        bool shows_window = command->shows_window;
        bool shows_window_copy = shows_window && command->samples_window_copy;

        if (shows_window) command->must_draw_all = gpu->textures[command->target_slot].drawn_content_hash != texture_uses[command->target_slot].held_content_hash;
        bool copy_is_old = command->must_draw_all || !was_drawn_before;
        bool must_copy_all = shows_window_copy && copy_is_old;
        if (must_copy_all) gpu__changed_area_add(&gpu->changed_areas, seen);

        bool is_changed = command->must_draw_all;
        if (shows_window_copy) is_changed = is_changed || gpu__changed_areas_touch(&gpu->changed_areas, seen);
        for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) is_changed = is_changed || texture_uses[command->texture_slots[i]].shown_window_changed;
        if (has_command) shown_window_changed[command_index] = is_changed;
        if (shows_window && is_changed) texture_uses[command->target_slot].shown_window_changed = true;

        bool is_whole = has_command && dependent_is_whole[command_index];
        const GPU_Drawn *drawn = &draws[has_command ? draw_index : 0];
        if (is_whole) (void)gpu__changed_areas_add_dependent(platform, &gpu->changed_areas, draw->dependent_bounds, drawn);

        V4 reach_limit = { .x = drawn->left, .y = drawn->top, .z = drawn->right, .w = drawn->bottom };
        if (shows_window_copy) reach_limit = seen;
        GPU_Changed_Areas below = gpu->changed_areas;
        bool reaches_window = command->samples_window_copy || !command->has_target;
        bool spreads_changes = is_changed && !is_whole && reaches_window;
        f32 reach = shows_window_copy ? 2.f * draw->dependent_reach : draw->dependent_reach;
        for (u32 i = 0; spreads_changes && i < below.count; i += 1) {
            V4 area = below.areas[i];
            bool is_seen = area.x < seen.z && seen.x < area.z && area.y < seen.w && seen.y < area.w;
            if (is_seen) {
                V4 reached = {
                    .x = MAX(area.x - reach, reach_limit.x),
                    .y = MAX(area.y - reach, reach_limit.y),
                    .z = MIN(area.z + reach, reach_limit.z),
                    .w = MIN(area.w + reach, reach_limit.w),
                };

                gpu__changed_area_add(&gpu->changed_areas, reached);
            }
        }
    }
    if (whole_window_changed) for (u64 command_index = 0; command_index < command_count; command_index += 1) shown_window_changed[command_index] = true;
    if (should_render) gpu__changed_areas_add_dependents(platform, &gpu->changed_areas, draws, dependent_is_whole);

    enum { WINDOW_BUFFER_COUNT_MAX = 2 };
    assert(gpu->window_buffer_count <= WINDOW_BUFFER_COUNT_MAX);
    GPU_Changed_Areas redrawn = gpu->changed_areas;
    bool buffer_misses_last_frame = should_render && gpu->window_buffer_count == WINDOW_BUFFER_COUNT_MAX;
    if (buffer_misses_last_frame) {
        for (u32 i = 0; i < gpu->changed_areas_last_frame.count; i += 1) gpu__changed_area_add(&redrawn, gpu->changed_areas_last_frame.areas[i]);
        gpu__changed_areas_add_dependents(platform, &redrawn, draws, dependent_is_whole);
    }

    bool redraws_whole_window = gpu->window_buffer_count == 0 || gpu->has_read_this_frame;
    for (u32 i = 0; i < redrawn.count; i += 1) {
        V4 area = redrawn.areas[i];
        bool area_is_whole_window = area.x <= 0 && area.y <= 0 && area.z >= whole_window.z && area.w >= whole_window.w;
        redraws_whole_window = redraws_whole_window || area_is_whole_window;
    }
    if (redraws_whole_window) redrawn = (GPU_Changed_Areas){ .areas = { whole_window }, .count = 1 };

    enum { REDRAW_CHECK_PERIOD_IN_FRAMES = 3 };
    _Static_assert(REDRAW_CHECK_PERIOD_IN_FRAMES % WINDOW_BUFFER_COUNT_MAX != 0, "every window buffer gets checked");
    u64 redraw_check_bytes = 2 * (u64)whole_window.z * (u64)whole_window.w * sizeof(u32);
    bool redraw_check_fits = redraw_check_bytes < (platform->frame_arena->capacity - platform->frame_arena->offset) / 2;
    bool checks_redraw = redraw_check_fits && BUILD_DEBUG && platform->wants_redraw_checks && should_render && !redraws_whole_window && gpu->presented_frame_count % REDRAW_CHECK_PERIOD_IN_FRAMES == 0;
    GPU_Command *full_redraw_commands = 0;
    if (checks_redraw) {
        full_redraw_commands = arena_make(platform->frame_arena, size_t_from_u64(draw_count), GPU_Command);
        full_redraw_commands[0] = (GPU_Command){ .kind = GPU_Command_Kind_CLEAR, .clear_color = platform->clear_color };
        memcpy(&full_redraw_commands[1], gpu->commands, size_t_from_u64(gpu->command_count * sizeof *gpu->commands));
    }

    bool *command_is_kept = arena_make(platform->frame_arena, size_t_from_u64(MAX(gpu->command_count, 1)), bool);
    for (u64 command_index = gpu->command_count; should_render && command_index > 0; command_index -= 1) {
        const GPU_Command *command = &gpu->commands[command_index - 1];
        bool is_copy = command->kind == GPU_Command_Kind_COPY;
        bool is_read = command->kind == GPU_Command_Kind_READ;
        bool is_draw_into_texture = command->has_target && !is_read;
        bool writes_texture = is_copy || is_draw_into_texture;
        u32 written_slot = 0;
        if (writes_texture) written_slot = is_copy ? command->copy_destination_slot : command->target_slot;
        const GPU_Cached_Texture *written_texture = &gpu->textures[written_slot];
        Texture_Use *written = &texture_uses[written_slot];

        bool is_needed = true;
        if (writes_texture) is_needed = written_texture->drawn_content_hash != written->held_content_hash;
        if (writes_texture && command->shows_window) is_needed = is_needed || shown_window_changed[command_index - 1];
        if (writes_texture && !command->shows_window && written->must_be_drawn_when_sampled) is_needed = is_needed || written->is_needed;

        bool copy_replaces_all = is_copy && !!(written_texture->flags & GPU_Texture_Flag_COPY_REPLACES_ALL);
        if (copy_replaces_all) is_needed = written->is_needed;
        bool is_draw = command->kind == GPU_Command_Kind_DRAW;
        if (copy_replaces_all) written->is_needed = false;

        const GPU_Drawn *drawn = &draws[command_index];
        V4 covered = { .x = drawn->left, .y = drawn->top, .z = drawn->right, .w = drawn->bottom };
        bool is_touched = command->has_target || gpu__changed_areas_touch(&redrawn, covered);
        bool is_kept = is_needed && is_touched;
        command_is_kept[command_index - 1] = is_kept;

        bool is_copy_or_read = is_copy || is_read;
        bool reads_target = command->has_target && is_copy_or_read;
        if (is_kept && reads_target) texture_uses[command->target_slot].is_needed = true;
        if (is_kept && is_draw) for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) texture_uses[command->texture_slots[i]].is_needed = true;
    }

    u32 kept_command_count = 0;
    for (u64 command_index = 0; command_index < command_count; command_index += 1) if (command_is_kept[command_index]) {
        gpu->commands[kept_command_count] = gpu->commands[command_index];
        kept_command_count += 1;
    }

    if (should_render) {
        gpu->presented_draws = arena_array_reserve(platform->persistent_arena, gpu->presented_draws, gpu->presented_draw_count, &gpu->presented_draw_capacity, draw_count);
        memcpy(gpu->presented_draws, draws, size_t_from_u64(draw_count * sizeof *draws));
        gpu->presented_draw_count = draw_count;
        gpu->presented_frame_count += 1;
    }

    typedef struct {
        u32 first_command;
        u32 last_command;
        u32 command_count;
        u32 instance_count;
        V4 bounds;
        bool has_bounds;
        bool is_barrier;
    } Batch;
    Batch *batches = arena_make(platform->frame_arena, MAX(kept_command_count, 1), Batch);
    u32 *next_command_in_batch = arena_make(platform->frame_arena, MAX(kept_command_count, 1), u32);
    u32 batch_count = 0;
    u32 segment_first_batch = 0;
    for (u32 command_index = 0; command_index < kept_command_count; command_index += 1) {
        GPU_Command *command = &gpu->commands[command_index];
        next_command_in_batch[command_index] = UINT32_MAX;

        bool is_draw = command->kind == GPU_Command_Kind_DRAW;
        GPU_Draw *draw = &command->draw;
        bool has_instances = is_draw && draw->instances.size > 0;
        u32 instance_count = draw->instance_count;
        if (instance_count == 0) instance_count = has_instances ? (u32)(draw->instances.size / draw->shader->instance_stride) : 1;

        V4 bounds = draw->bounds;
        bool has_bounds = is_draw && memcmp(&bounds, &(V4){0}, sizeof bounds) != 0;
        V4 clip = draw->clip;
        bool has_clip = memcmp(&clip, &(V4){0}, sizeof clip) != 0;
        bool clip_cuts_nothing = clip.x <= bounds.x && clip.y <= bounds.y && bounds.z <= clip.z && bounds.w <= clip.w;
        if (has_bounds && has_clip && clip_cuts_nothing) draw->clip = (V4){0};
        if (has_bounds && has_clip && !clip_cuts_nothing) bounds = (V4){ .x = MAX(bounds.x, clip.x), .y = MAX(bounds.y, clip.y), .z = MIN(bounds.z, clip.z), .w = MIN(bounds.w, clip.w) };

        bool is_barrier = !is_draw || !has_bounds || draw->depth_test != GPU_Depth_Test_NONE;
        bool can_join = !is_barrier && has_instances;
        u32 joined_batch = UINT32_MAX;
        bool is_blocked = is_barrier;
        const u8 *uniform_data = gpu->streams[GPU_Stream_Kind_UNIFORM].data;
        // TODO(felix): Benchmark this search and limit how far back it goes. Its cost grows with the square of the draw count when few draws can be joined.
        for (u32 candidate = batch_count; candidate > segment_first_batch && joined_batch == UINT32_MAX && !is_blocked; candidate -= 1) {
            Batch *batch = &batches[candidate - 1];
            const GPU_Command *first = &gpu->commands[batch->first_command];
            bool same_target = first->has_target == command->has_target && first->target_slot == command->target_slot;
            same_target = same_target && memcmp(&first->target_origin, &command->target_origin, sizeof command->target_origin) == 0;
            bool matches = can_join && !batch->is_barrier && first->kind == GPU_Command_Kind_DRAW && same_target;
            matches = matches && first->draw.shader == draw->shader && first->has_mesh == command->has_mesh && first->mesh_slot == command->mesh_slot;
            matches = matches && memcmp(first->texture_slots, command->texture_slots, sizeof command->texture_slots) == 0;
            matches = matches && memcmp(&first->draw.clip, &draw->clip, sizeof draw->clip) == 0 && memcmp(&first->draw.transform, &draw->transform, sizeof draw->transform) == 0;
            matches = matches && first->draw.topology == draw->topology && first->draw.blend_mode == draw->blend_mode && first->draw.cull_mode == draw->cull_mode && first->draw.depth_write == draw->depth_write;
            matches = matches && (first->draw.instances.size > 0) == has_instances;
            matches = matches && memcmp(&first->draw.rectangle, &draw->rectangle, sizeof draw->rectangle) == 0;
            matches = matches && first->draw.arguments.size == draw->arguments.size;
            if (matches && draw->arguments.size > 0) matches = memcmp(uniform_data + first->arguments_offset, uniform_data + command->arguments_offset, size_t_from_u64(draw->arguments.size)) == 0;
            if (matches) joined_batch = candidate - 1;
            bool bounds_overlap = bounds.x < batch->bounds.z && batch->bounds.x < bounds.z && bounds.y < batch->bounds.w && batch->bounds.y < bounds.w;
            bool overlaps = !batch->has_bounds || bounds_overlap;
            is_blocked = !matches && overlaps;
        }

        bool joins_batch = joined_batch != UINT32_MAX;
        if (joins_batch) {
            Batch *batch = &batches[joined_batch];
            next_command_in_batch[batch->last_command] = command_index;
            batch->last_command = command_index;
            batch->command_count += 1;
            batch->instance_count += instance_count;
            batch->bounds = (V4){ .x = MIN(batch->bounds.x, bounds.x), .y = MIN(batch->bounds.y, bounds.y), .z = MAX(batch->bounds.z, bounds.z), .w = MAX(batch->bounds.w, bounds.w) };
        }
        if (!joins_batch) {
            batches[batch_count] = (Batch){
                .first_command = command_index,
                .last_command = command_index,
                .command_count = 1,
                .instance_count = instance_count,
                .bounds = bounds,
                .has_bounds = has_bounds,
                .is_barrier = is_barrier,
            };
            batch_count += 1;
        }
        if (is_barrier) segment_first_batch = batch_count;
    }

    u64 split_capacity = ((u64)batch_count + 1) * MAX(redrawn.count, 1);
    GPU_Command *split_commands = arena_make(platform->frame_arena, size_t_from_u64(split_capacity), GPU_Command);
    u64 split_count = 0;
    for (u32 pass_index = 0; should_render && pass_index <= batch_count; pass_index += 1) {
        bool is_first_clear = pass_index == 0;
        Batch first_clear = { .command_count = 1 };
        const Batch *batch = is_first_clear ? &first_clear : &batches[pass_index - 1];
        GPU_Command merged = { .kind = GPU_Command_Kind_CLEAR, .clear_color = platform->clear_color };
        if (!is_first_clear) merged = gpu->commands[batch->first_command];

        bool must_merge_instances = batch->command_count > 1;
        if (must_merge_instances) {
            u64 instance_bytes = (u64)batch->instance_count * merged.draw.shader->instance_stride;
            u8 *instance_data = arena_make(platform->frame_arena, size_t_from_u64(instance_bytes), u8);
            u64 instance_used = 0;
            u32 member_count = batch->command_count;
            u32 member_number = 0;
            for (u32 member = batch->first_command; member != UINT32_MAX && member_number <= member_count; member = next_command_in_batch[member]) {
                member_number += 1;
                const GPU_Command *member_command = &gpu->commands[member];
                u64 size = member_command->draw.instances.size;
                if (member_command->draw.instance_count > 0) size = (u64)member_command->draw.instance_count * merged.draw.shader->instance_stride;
                memcpy(instance_data + instance_used, gpu->streams[GPU_Stream_Kind_VERTEX].data + member_command->instances_offset, size_t_from_u64(size));
                instance_used += size;
            }
            assert(member_number <= member_count);
            merged.instances_offset = gpu__stream_push(platform->frame_arena, &gpu->streams[GPU_Stream_Kind_VERTEX], instance_data, instance_bytes, 16);
            merged.draw.instances.size = instance_bytes;
            merged.draw.instance_count = batch->instance_count;
        }

        bool is_copy = merged.kind == GPU_Command_Kind_COPY;
        V4 *limit = is_copy ? &merged.draw.rectangle : &merged.draw.clip;
        V4 whole_limit = *limit;
        bool has_limit = is_copy || memcmp(&whole_limit, &(V4){0}, sizeof whole_limit) != 0;
        if (!has_limit) whole_limit = whole_window;
        bool splits_shown_window = merged.shows_window && !merged.must_draw_all && !redraws_whole_window;
        if (splits_shown_window) whole_limit = merged.draw.rectangle;

        bool splits_window = !merged.has_target && !redraws_whole_window;
        bool is_split = splits_window || splits_shown_window;
        u32 part_count = is_split ? redrawn.count : 1;
        for (u32 part_index = 0; part_index < part_count; part_index += 1) {
            V4 area = redrawn.areas[part_index];
            V4 part = area;
            if (splits_shown_window) {
                part = whole_limit;
                V4 seen = merged.draw.dependent_bounds;
                f32 window_pixels_per_pixel = (seen.z - seen.x) / (whole_limit.z - whole_limit.x);
                f32 reach = merged.samples_window_copy ? -merged.draw.dependent_reach : merged.draw.dependent_reach;
                if (area.x > seen.x) part.x = whole_limit.x + ceilf((area.x - reach - seen.x) / window_pixels_per_pixel);
                if (area.y > seen.y) part.y = whole_limit.y + ceilf((area.y - reach - seen.y) / window_pixels_per_pixel);
                if (area.z < MIN(seen.z, whole_window.z)) part.z = whole_limit.x + floorf((area.z + reach - seen.x) / window_pixels_per_pixel);
                if (area.w < MIN(seen.w, whole_window.w)) part.w = whole_limit.y + floorf((area.w + reach - seen.y) / window_pixels_per_pixel);
            }
            part = (V4){ .x = MAX(part.x, whole_limit.x), .y = MAX(part.y, whole_limit.y), .z = MIN(part.z, whole_limit.z), .w = MIN(part.w, whole_limit.w) };
            if (is_split) *limit = part;

            bool part_is_visible = part.x < part.z && part.y < part.w;
            bool is_drawn = !is_split || part_is_visible;
            if (splits_window) {
                bool bounds_are_in_area = area.x < batch->bounds.z && batch->bounds.x < area.z && area.y < batch->bounds.w && batch->bounds.y < area.w;
                bool batch_is_in_area = !batch->has_bounds || bounds_are_in_area;
                is_drawn = is_drawn && batch_is_in_area;
            }
            if (is_drawn) {
                split_commands[split_count] = merged;
                split_count += 1;
            }
        }
    }

    if (should_render) {
        gpu->commands = split_commands;
        gpu->command_count = split_count;
        gpu->command_capacity = split_capacity;
        gpu->stats.commands = (u32)split_count;
        gpu_backend_commands_draw(platform);
    }

    if (checks_redraw) {
        enum { Redraw_PARTIAL, Redraw_FULL, Redraw_COUNT };
        u32 width = (u32)whole_window.z;
        u32 height = (u32)whole_window.w;
        GPU_Texture description = {
            .key = 0x636865636b000000ull,
            .width = width,
            .height = height,
            .format = GPU_Texture_Format_RGBA8,
            .flags = GPU_Texture_Flag_RENDER_TARGET,
        };
        GPU_Texture_Id window_copy = gpu_texture_id(platform, &description);
        u32 *pixels[Redraw_COUNT] = {0};
        for (u32 redraw = 0; redraw < Redraw_COUNT; redraw += 1) {
            bool is_full = redraw == Redraw_FULL;
            gpu->commands = is_full ? full_redraw_commands : 0;
            gpu->command_count = is_full ? draw_count : 0;
            gpu->command_capacity = gpu->command_count;
            pixels[redraw] = arena_make(platform->frame_arena, (size_t)width * height, u32);
            gpu_copy(platform, 0, window_copy, whole_window, (V2){0});
            gpu_read_pixels_rgba8_at_frame_end(platform, window_copy, whole_window, pixels[redraw]);
            gpu_backend_commands_draw(platform);
        }

        enum { COLOR_MASK = 0xffffff };
        u32 different_count = 0;
        u32 last_different_index = 0;
        for (u32 i = 0; i < width * height; i += 1) if (((pixels[Redraw_PARTIAL][i] ^ pixels[Redraw_FULL][i]) & COLOR_MASK) != 0) {
            different_count += 1;
            last_different_index = i;
        }
        if (different_count > 0) panic("%u pixels differ from a full redraw, the last at %u, %u; a draw reads pixels outside its dependent bounds or reach, or a changed area was missed", different_count, last_different_index % width, last_different_index / width);
    }

    for (u32 slot = 1; slot <= (1u << GPU_MAX_TEXTURES_EXPONENT); slot += 1) {
        bool is_render_target = !!(gpu->textures[slot].flags & GPU_Texture_Flag_RENDER_TARGET);
        bool must_be_freed = is_render_target && gpu->texture_cache.entries[slot].last_used_frame != gpu->frame_index;
        if (must_be_freed) {
            gpu__texture_delete(platform, slot);
            gpu__cache_remove(&gpu->texture_cache, slot);
        }
    }

    gpu->stats.cached_bytes = gpu->cached_bytes;
    if (should_render) platform->gpu_stats_of_last_frame = gpu->stats;
    return should_render;
}

static void gpu__forget_lost_resources(Platform *platform) {
    GPU_State *gpu = &platform->gpu;
    GPU_Cache *caches[] = { &gpu->mesh_cache, &gpu->texture_cache };
    for (u32 cache_index = 0; cache_index < COUNT_OF(caches); cache_index += 1) {
        GPU_Cache *cache = caches[cache_index];
        u32 capacity = 1u << cache->exponent;
        for (u32 slot = 1; slot <= capacity; slot += 1) if (cache->entries[slot].is_used) gpu__cache_remove(cache, slot);
    }
    memset(gpu->meshes, 0, ((1u << GPU_MAX_MESHES_EXPONENT) + 1) * sizeof *gpu->meshes);
    memset(gpu->textures, 0, ((1u << GPU_MAX_TEXTURES_EXPONENT) + 1) * sizeof *gpu->textures);
    gpu->cached_bytes = 0;
    gpu->presented_draw_count = 0;
    platform->frame.gpu_was_restored = true;
}

static void gpu__init(Platform *platform) {
    Arena *persistent_arena = platform->persistent_arena;

    META(embed = "src/base/third_party/Inter/InterVariable.ttf")
    platform->font_file = base_embedded_files_get(S("src/base/third_party/Inter/InterVariable.ttf"));
    ensure(platform->font_file.count > 0);
    META(embed = "src/base/third_party/Inter/InterVariable-Italic.ttf")
    platform->font_file_italic = base_embedded_files_get(S("src/base/third_party/Inter/InterVariable-Italic.ttf"));
    ensure(platform->font_file_italic.count > 0);

    enum { DEFAULT_MEMORY_LIMIT_IN_BYTES = 1 << 30 };
    GPU_State *gpu = &platform->gpu;
    if (gpu->memory_limit_in_bytes == 0) gpu->memory_limit_in_bytes = DEFAULT_MEMORY_LIMIT_IN_BYTES;

    gpu->mesh_cache = gpu__cache_make(persistent_arena, GPU_MAX_MESHES_EXPONENT);
    gpu->meshes = arena_make(persistent_arena, (1u << GPU_MAX_MESHES_EXPONENT) + 1, GPU_Cached_Mesh);
    gpu->texture_cache = gpu__cache_make(persistent_arena, GPU_MAX_TEXTURES_EXPONENT);
    gpu->textures = arena_make(persistent_arena, (1u << GPU_MAX_TEXTURES_EXPONENT) + 1, GPU_Cached_Texture);
}

static void gpu_clear(Platform *platform, GPU_Texture_Id target, u32 color) {
    GPU_State *gpu = &platform->gpu;
    assert(gpu->is_ready);

    bool target_ok = true;
    u32 target_slot = 0;
    bool has_target = target != 0;
    if (has_target) {
        target_slot = gpu__slot_from_id(&gpu->texture_cache, (u32)target, &target_ok);
        target_ok = target_ok && !!(gpu->textures[target_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    }

    if (target_ok) {
        if (has_target) gpu__cache_mark_used(&gpu->texture_cache, target_slot, gpu->frame_index);

        GPU_Command command = {
            .kind = GPU_Command_Kind_CLEAR,
            .has_target = has_target,
            .target_slot = target_slot,
            .clear_color = color,
        };
        gpu__command_push(platform, &command);
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static void gpu_copy(Platform *platform, GPU_Texture_Id source, GPU_Texture_Id destination, V4 rectangle, V2 destination_position) {
    GPU_State *gpu = &platform->gpu;
    assert(gpu->is_ready);

    bool copy_ok = true;
    u32 source_slot = 0;
    bool has_source = source != 0;
    if (has_source) {
        source_slot = gpu__slot_from_id(&gpu->texture_cache, (u32)source, &copy_ok);
        copy_ok = copy_ok && !!(gpu->textures[source_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    }
    bool destination_ok = false;
    u32 destination_slot = gpu__slot_from_id(&gpu->texture_cache, (u32)destination, &destination_ok);
    copy_ok = copy_ok && destination_ok && !!(gpu->textures[destination_slot].flags & GPU_Texture_Flag_RENDER_TARGET);

    if (copy_ok) {
        if (has_source) gpu__cache_mark_used(&gpu->texture_cache, source_slot, gpu->frame_index);
        gpu__cache_mark_used(&gpu->texture_cache, destination_slot, gpu->frame_index);
        GPU_Command command = {
            .kind = GPU_Command_Kind_COPY,
            .has_target = has_source,
            .target_slot = source_slot,
            .copy_destination_slot = destination_slot,
            .copy_offset = { .x = roundf(destination_position.x) - floorf(rectangle.x), .y = roundf(destination_position.y) - floorf(rectangle.y) },
            .draw = { .rectangle = rectangle },
        };
        gpu__command_push(platform, &command);
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static void gpu_draw(Platform *platform, const GPU_Draw *draw) {
    GPU_State *gpu = &platform->gpu;
    assert(gpu->is_ready);

    bool mesh_ok = true;
    u32 mesh_slot = 0;
    bool has_mesh = draw->mesh != 0;
    if (has_mesh) {
        mesh_slot = gpu__slot_from_id(&gpu->mesh_cache, (u32)draw->mesh, &mesh_ok);
        const GPU_Cached_Mesh *mesh = &gpu->meshes[mesh_slot];
        bool stream_is_current = !mesh->is_streamed || mesh->stream_frame == gpu->frame_index;
        mesh_ok = mesh_ok && stream_is_current;
    }

    assert(draw->shader->texture_count == 0 || draw->arguments.data != 0);
    bool textures_ok = true;
    u32 texture_slots[GPU_MAX_TEXTURES_PER_DRAW] = {0};
    u32 texture_count = draw->shader->texture_count;
    for (u32 i = 0; i < texture_count; i += 1) {
        GPU_Texture_Id texture = 0;
        memcpy(&texture, (const char *)draw->arguments.data + draw->shader->texture_offsets[i], sizeof texture);
        assert(texture == 0 || texture != draw->target);
        if (texture != 0) {
            bool texture_ok = true;
            texture_slots[i] = gpu__slot_from_id(&gpu->texture_cache, (u32)texture, &texture_ok);
            textures_ok = textures_ok && texture_ok;
        }
    }

    bool target_ok = true;
    u32 target_slot = 0;
    bool has_target = draw->target != 0;
    if (has_target) {
        target_slot = gpu__slot_from_id(&gpu->texture_cache, (u32)draw->target, &target_ok);
        target_ok = target_ok && !!(gpu->textures[target_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    }

    u64 shader_index = (u64)(draw->shader - gpu_shaders);
    assert(shader_index < gpu_shader_count);
    bool has_clip = memcmp(&draw->clip, &(V4){0}, sizeof draw->clip) != 0;
    V4 clip = { .x = roundf(draw->clip.x), .y = roundf(draw->clip.y), .z = roundf(draw->clip.z), .w = roundf(draw->clip.w) };
    u32 instance_stride = draw->shader->instance_stride;
    bool instances_ok = draw->instances.size == 0 || instance_stride > 0;
    bool draw_ok = mesh_ok && textures_ok && target_ok && instances_ok;
    if (!draw_ok) gpu->stats.failed_draws += 1;
    bool clip_is_empty = clip.x >= clip.z || clip.y >= clip.w;
    bool is_clipped_away = has_clip && clip_is_empty;
    if (draw_ok && !is_clipped_away) {
        assert(draw->arguments.size == draw->shader->arguments_size);
        assert(!draw->depth_write || draw->depth_test != GPU_Depth_Test_NONE);
        bool target_has_depth_buffer = !has_target || !!(gpu->textures[target_slot].flags & GPU_Texture_Flag_DEPTH_BUFFER);
        assert(draw->depth_test == GPU_Depth_Test_NONE || target_has_depth_buffer);

        assert(has_mesh || draw->topology == GPU_Topology_TRIANGLES);
        u32 vertex_stride = has_mesh ? draw->shader->vertex_stride : 0;
        assert(has_mesh == (vertex_stride > 0));
        assert(!has_mesh || gpu->meshes[mesh_slot].vertices_size % vertex_stride == 0);

        bool has_instances = draw->instances.size > 0;
        assert(has_instances || instance_stride == 0);
        assert(!has_instances || draw->instances.size % instance_stride == 0);
        assert(!has_instances || draw->instance_count <= draw->instances.size / instance_stride);

        GPU_Command command = {
            .kind = GPU_Command_Kind_DRAW,
            .has_target = has_target,
            .target_slot = target_slot,
            .draw = *draw,
            .has_mesh = has_mesh,
            .mesh_slot = mesh_slot,
        };
        command.draw.clip = clip;
        memcpy(command.texture_slots, texture_slots, sizeof texture_slots);
        bool transform_is_zero = memcmp(&draw->transform, &(M4){0}, sizeof draw->transform) == 0;
        bool derives_bounds = memcmp(&draw->bounds, &(V4){0}, sizeof draw->bounds) == 0 && !draw->shader->has_vertex_function && transform_is_zero;
        if (derives_bounds) command.draw.bounds = draw->rectangle;
        command.draw.arguments = (GPU_Bytes){ .size = draw->shader->has_arguments_block ? draw->arguments.size : 0 };
        command.draw.instances.data = 0;

        GPU_Shader_Input input_written_at_end_of_frame = {0};
        command.input_offset = gpu__stream_push(platform->frame_arena, &gpu->streams[GPU_Stream_Kind_UNIFORM], &input_written_at_end_of_frame, GPU_SHADER_INPUT_BLOCK_SIZE, gpu->uniform_offset_alignment);
        if (draw->shader->has_arguments_block) {
            command.arguments_offset = gpu__stream_push(platform->frame_arena, &gpu->streams[GPU_Stream_Kind_UNIFORM], draw->arguments.data, draw->arguments.size, gpu->uniform_offset_alignment);
        }
        if (draw->instances.size > 0) {
            command.instances_offset = gpu__stream_push(platform->frame_arena, &gpu->streams[GPU_Stream_Kind_VERTEX], draw->instances.data, draw->instances.size, 16);
        }
        gpu__command_push(platform, &command);

        if (has_mesh) gpu__cache_mark_used(&gpu->mesh_cache, mesh_slot, gpu->frame_index);
        if (has_target) gpu__cache_mark_used(&gpu->texture_cache, target_slot, gpu->frame_index);
        for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) {
            if (texture_slots[i] != 0) gpu__cache_mark_used(&gpu->texture_cache, texture_slots[i], gpu->frame_index);
        }
    }
}

static GPU_Mesh_Id gpu_mesh_id(Platform *platform, const GPU_Mesh *mesh) {
    GPU_State *gpu = &platform->gpu;
    assert(gpu->is_ready);

    u32 index_size = gpu_index_format_size[mesh->index_format];

    bool index_size_ok = mesh->indices.size == 0 || index_size > 0;
    bool lookup_ok = mesh->vertices.size > 0 && index_size_ok;

    GPU_Cache_Lookup lookup = {0};
    if (lookup_ok) {
        u64 content_hash = ds_hash_fnv1a_64(mesh->vertices.data, mesh->vertices.size);
        content_hash = ds_hash_fnv1a_64_update(content_hash, mesh->indices.data, mesh->indices.size);
        content_hash = ds_hash_fnv1a_64_update(content_hash, &mesh->index_format, sizeof mesh->index_format);
        lookup = gpu__cache_find_or_insert(platform, &gpu->mesh_cache, content_hash, true, true, &lookup_ok);
    }

    GPU_Mesh_Id id = 0;
    if (lookup_ok) {
        GPU_Cached_Mesh *cached = &gpu->meshes[lookup.slot];

        if (lookup.was_found) gpu->stats.cache_hits += 1;
        else gpu->stats.cache_misses += 1;

        bool should_promote = lookup.was_found && cached->is_streamed && cached->stream_frame != gpu->frame_index;

        if (should_promote) {
            u64 byte_size = gpu__cached_mesh_byte_size(cached);
            gpu__make_bytes_available(platform, byte_size);
            gpu->cached_bytes += byte_size;
            gpu_backend_mesh_write(platform, lookup.slot, mesh);
            cached->is_streamed = false;
            gpu->stats.bytes_uploaded += byte_size;
            gpu->stats.promotions += 1;
        }

        if (!lookup.was_found) {
            *cached = (GPU_Cached_Mesh){
                .stream_frame = gpu->frame_index,
                .stream_vertices_offset = gpu__stream_push(platform->frame_arena, &gpu->streams[GPU_Stream_Kind_VERTEX], mesh->vertices.data, mesh->vertices.size, 16),
                .vertices_size = mesh->vertices.size,
                .index_count = index_size > 0 ? (u32)(mesh->indices.size / index_size) : 0,
                .index_format = mesh->index_format,
                .is_streamed = true,
            };
            if (mesh->indices.size > 0) {
                cached->stream_indices_offset = gpu__stream_push(platform->frame_arena, &gpu->streams[GPU_Stream_Kind_INDEX], mesh->indices.data, mesh->indices.size, 4);
            }
        }

        id = (GPU_Mesh_Id)gpu__id_from_slot(&gpu->mesh_cache, lookup.slot);
    }

    return id;
}

static void gpu_read_pixels_rgba8_at_frame_end(Platform *platform, GPU_Texture_Id source, V4 rectangle, void *rows_top_first) {
    GPU_State *gpu = &platform->gpu;
    assert(gpu->is_ready);

    bool source_ok = false;
    u32 source_slot = gpu__slot_from_id(&gpu->texture_cache, (u32)source, &source_ok);
    source_ok = source_ok && !!(gpu->textures[source_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    source_ok = source_ok && gpu->textures[source_slot].format == GPU_Texture_Format_RGBA8;

    if (source_ok) {
        gpu__cache_mark_used(&gpu->texture_cache, source_slot, gpu->frame_index);
        GPU_Command command = {
            .kind = GPU_Command_Kind_READ,
            .has_target = true,
            .target_slot = source_slot,
            .read_destination = rows_top_first,
            .draw = { .rectangle = rectangle },
        };
        gpu__command_push(platform, &command);
        gpu->has_read_this_frame = true;
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static GPU_Texture_Id gpu_texture_id(Platform *platform, const GPU_Texture *texture) {
    GPU_State *gpu = &platform->gpu;
    assert(gpu->is_ready);

    assert(texture->key != 0);
    bool has_pixels = texture->pixels.size > 0;
    bool has_description = texture->width > 0 && texture->height > 0;

    u32 pixels_per_row = texture->pixels_per_row != 0 ? texture->pixels_per_row : texture->width;
    u64 bytes_per_pixel = gpu_texture_bytes_per_pixel[texture->format];
    u64 expected_pixels_size = has_description ? ((u64)(texture->height - 1) * pixels_per_row + texture->width) * bytes_per_pixel : 0;
    bool has_enough_pixels = has_description && texture->pixels.size >= expected_pixels_size;
    bool pixels_ok = !has_pixels || has_enough_pixels;

    bool lookup_ok = pixels_ok;
    GPU_Cache_Lookup lookup = {0};
    if (lookup_ok) {
        bool may_insert = has_description;
        lookup = gpu__cache_find_or_insert(platform, &gpu->texture_cache, texture->key, false, may_insert, &lookup_ok);
    }

    GPU_Texture_Id id = 0;
    if (lookup_ok) {
        GPU_Cached_Texture *cached = &gpu->textures[lookup.slot];

        bool description_differs =
            cached->width != texture->width ||
            cached->height != texture->height ||
            cached->format != texture->format ||
            cached->flags != texture->flags;
        bool description_changed = has_description && description_differs;

        if (lookup.was_found && !description_changed) gpu->stats.cache_hits += 1;
        else gpu->stats.cache_misses += 1;

        bool format_is_integer = texture->format == GPU_Texture_Format_RG16UI;
        if (format_is_integer) assert(texture->filter == GPU_Texture_Filter_NEAREST && !(texture->flags & GPU_Texture_Flag_MIPMAPS));

        if (description_changed) {
            gpu__texture_delete(platform, lookup.slot);

            GPU_Cached_Texture described = {
                .width = texture->width,
                .height = texture->height,
                .format = texture->format,
                .flags = texture->flags,
            };
            u64 byte_size = gpu__cached_texture_byte_size(&described);
            gpu__make_bytes_available(platform, byte_size);
            gpu->cached_bytes += byte_size;
            *cached = described;

            gpu->texture_cache.entries[lookup.slot].must_not_be_evicted = !!(texture->flags & GPU_Texture_Flag_RENDER_TARGET);
        }

        bool pixels_changed = has_pixels && !description_changed && cached->pixels_version != texture->pixels_version;
        bool was_requested_this_frame = cached->last_requested_frame == gpu->frame_index;
        bool changes_after_use = pixels_changed && was_requested_this_frame;
        assert(!changes_after_use && "draws run at the end of the frame, so earlier draws would show the new pixels");

        bool needs_write = description_changed || pixels_changed;
        if (needs_write) {
            gpu_backend_texture_write(platform, lookup.slot, texture);
            cached->drawn_content_hash = 0;
            if (has_pixels) gpu->stats.bytes_uploaded += (u64)texture->width * texture->height * bytes_per_pixel;
        }
        if (has_pixels) cached->pixels_version = texture->pixels_version;
        cached->last_requested_frame = gpu->frame_index;

        id = (GPU_Texture_Id)gpu__id_from_slot(&gpu->texture_cache, lookup.slot);
    }

    return id;
}

static GPU_Target_Area gpu_target_fit_to_commands(Platform *platform, GPU_Texture_Id target, u64 first_command_index) {
    GPU_State *gpu = &platform->gpu;
    bool target_ok = false;
    u32 slot = gpu__slot_from_id(&gpu->texture_cache, (u32)target, &target_ok);
    assert(target_ok);

    V4 nothing = { .x = CALC_FLT_MAX, .y = CALC_FLT_MAX, .z = -CALC_FLT_MAX, .w = -CALC_FLT_MAX };
    V4 drawn = nothing;
    V4 used = nothing;
    u64 command_count = gpu->command_count;
    for (u64 command_index = first_command_index; command_index < command_count; command_index += 1) {
        const GPU_Command *command = &gpu->commands[command_index];
        V4 area = gpu__command_covered_area(platform, command);
        bool is_visible = area.x < area.z;
        bool draws_target = command->kind == GPU_Command_Kind_DRAW && command->has_target && command->target_slot == slot;
        if (is_visible && draws_target) drawn = (V4){ .x = MIN(drawn.x, area.x), .y = MIN(drawn.y, area.y), .z = MAX(drawn.z, area.z), .w = MAX(drawn.w, area.w) };
        bool copies_target = command->kind == GPU_Command_Kind_COPY && command->has_target && command->target_slot == slot;
        bool uses_target = draws_target || copies_target;
        if (is_visible && uses_target) used = (V4){ .x = MIN(used.x, area.x), .y = MIN(used.y, area.y), .z = MAX(used.z, area.z), .w = MAX(used.w, area.w) };
    }
    if (drawn.x >= drawn.z) drawn = (V4){0};
    if (used.x >= used.z) used = (V4){ .z = 1.f, .w = 1.f };

    enum { TARGET_SIZE_STEP = 64 };
    const GPU_Cached_Texture *cached = &gpu->textures[slot];
    GPU_Texture description = {
        .key = gpu->texture_cache.entries[slot].key,
        .width = MAX(cached->width, ((u32)(used.z - used.x) + TARGET_SIZE_STEP - 1) / TARGET_SIZE_STEP * TARGET_SIZE_STEP),
        .height = MAX(cached->height, ((u32)(used.w - used.y) + TARGET_SIZE_STEP - 1) / TARGET_SIZE_STEP * TARGET_SIZE_STEP),
        .format = cached->format,
        .flags = cached->flags,
    };
    (void)gpu_texture_id(platform, &description);

    V2 origin = { .x = used.x, .y = used.y };
    for (u64 command_index = first_command_index; command_index < command_count; command_index += 1) {
        GPU_Command *command = &gpu->commands[command_index];
        GPU_Draw *draw = &command->draw;
        bool is_copy = command->kind == GPU_Command_Kind_COPY;
        bool uses_target = command->has_target && command->target_slot == slot;
        if (uses_target) {
            command->target_origin = origin;
            V4 *rectangles[] = { is_copy ? &draw->rectangle : &draw->clip, &draw->bounds };
            for (u32 i = 0; i < COUNT_OF(rectangles); i += 1) {
                V4 *rectangle = rectangles[i];
                bool is_set = memcmp(rectangle, &(V4){0}, sizeof *rectangle) != 0;
                if (is_set) *rectangle = (V4){ .x = rectangle->x - origin.x, .y = rectangle->y - origin.y, .z = rectangle->z - origin.x, .w = rectangle->w - origin.y };
            }
            if (is_copy) command->copy_offset = (V2){ .x = command->copy_offset.x + origin.x, .y = command->copy_offset.y + origin.y };
        }
        bool copies_into_target = is_copy && command->copy_destination_slot == slot;
        if (copies_into_target) {
            draw->rectangle = (V4){ .x = MAX(draw->rectangle.x, used.x), .y = MAX(draw->rectangle.y, used.y), .z = MIN(draw->rectangle.z, used.z), .w = MIN(draw->rectangle.w, used.w) };
            command->copy_offset = (V2){ .x = command->copy_offset.x - origin.x, .y = command->copy_offset.y - origin.y };
        }
    }

    return (GPU_Target_Area){ .drawn = drawn, .origin = origin };
}

#if COMPILER_CLANG
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wlanguage-extension-token"
    #pragma clang diagnostic ignored "-Wsign-conversion"
    #pragma clang diagnostic ignored "-Wswitch-default"
    #pragma clang diagnostic ignored "-Wunused-parameter"
    #pragma clang diagnostic ignored "-Wfloat-equal"
#elif COMPILER_GCC
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wconversion"
    #pragma GCC diagnostic ignored "-Wsign-conversion"
    #pragma GCC diagnostic ignored "-Wswitch-default"
    #pragma GCC diagnostic ignored "-Wunused-parameter"
    #pragma GCC diagnostic ignored "-Wfloat-equal"
    #pragma GCC diagnostic ignored "-Wshadow"
    #pragma GCC diagnostic ignored "-Wdangling-pointer"
    #pragma GCC diagnostic ignored "-Warray-bounds"
    #pragma GCC diagnostic ignored "-Wstringop-overflow"
#elif COMPILER_MSVC
    #pragma warning(push)
    #pragma warning(disable: 4100 4366)

    unsigned char _BitScanForward(unsigned long *index, unsigned long mask);
    unsigned char _BitScanReverse(unsigned long *index, unsigned long mask);
    unsigned int  __popcnt(unsigned int value);
    #pragma intrinsic(_BitScanForward, _BitScanReverse, __popcnt)

    static inline u16 base__kbts_byte_swap_16(u16 x) { return (u16)((x >> 8) | (x << 8)); }
    static inline u32 base__kbts_byte_swap_32(u32 x) { return (x >> 24) | ((x & 0xff0000) >> 8) | ((x & 0xff00) << 8) | ((x & 0xff) << 24); }
    static inline u32 base__kbts_lsb_position_or_bit_width_32(u32 x) { unsigned long index = 32; if (!_BitScanForward(&index, x)) index = 32; return (u32)index; }
    static inline u32 base__kbts_msb_position_or_zero_32(u32 x) { unsigned long index = 0; if (!_BitScanReverse(&index, x)) index = 0; return (u32)index; }
    #define kbts__ByteSwap16 base__kbts_byte_swap_16
    #define kbts__ByteSwap32 base__kbts_byte_swap_32
    #define kbts__PopCount32(x) (kbts_un)__popcnt(x)
    #define kbts__LsbPositionOrBitWidth32 base__kbts_lsb_position_or_bit_width_32
    #define kbts__MsbPositionOrZero32 base__kbts_msb_position_or_zero_32
#elif COMPILER_TCC
    static inline u16 base__kbts_byte_swap_16(u16 x) { return (u16)((x >> 8) | (x << 8)); }
    static inline u32 base__kbts_byte_swap_32(u32 x) { return (x >> 24) | ((x & 0xff0000) >> 8) | ((x & 0xff00) << 8) | ((x & 0xff) << 24); }
    static inline u32 base__kbts_lsb_position_or_bit_width_32(u32 x) { return x == 0 ? 32 : (u32)__builtin_ctz(x); }
    static inline u32 base__kbts_msb_position_or_zero_32(u32 x) { return x == 0 ? 0 : 31 - (u32)__builtin_clz(x); }
    #define kbts__ByteSwap16 base__kbts_byte_swap_16
    #define kbts__ByteSwap32 base__kbts_byte_swap_32
    #define kbts__PopCount32(x) (kbts_un)__builtin_popcount(x)
    #define kbts__LsbPositionOrBitWidth32 base__kbts_lsb_position_or_bit_width_32
    #define kbts__MsbPositionOrZero32 base__kbts_msb_position_or_zero_32
#endif
// NOTE(felix): Patched kb_text_shape.h line 27035 to widen the font pointer to 64 bits before `>> 32`, which overflowed with 4-byte pointers on wasm32.
#define KB_TEXT_SHAPE_IMPLEMENTATION
#define KB_TEXT_SHAPE_STATIC
#define KB_TEXT_SHAPE_NO_CRT
#define KB_TEXT_SHAPE_POINTER_SIZE (BASE_ARCH_BITS / 8)
#define KBTS_MEMSET memset
#define KBTS_MEMCPY memcpy
#include "base/third_party/kb/kb_text_shape.h"
#if COMPILER_CLANG
    #pragma clang diagnostic pop
#elif COMPILER_GCC
    #pragma GCC diagnostic pop
#elif COMPILER_MSVC
    #pragma warning(pop)
#endif

#define TTF_IMPLEMENTATION
#define TTF_FUNCTION static
#include "base/ttf.h"

META(shader_code
    static const f32 superellipse_exponent = 5.0;
    static const f32 circle_exponent = 2.0;

    f32 rounded_rectangle_distance(V2 position, V2 half_size, f32 radius, f32 exponent) {
        V2 corner_offset = abs(position) - half_size + radius;
        V2 outside = max(corner_offset, 0.0);
        f32 distance = min(max(corner_offset.x, corner_offset.y), 0.0) + length(outside) - radius;
        bool is_in_superellipse_corner = exponent != circle_exponent && outside.x > 0.0 && outside.y > 0.0;
        if (is_in_superellipse_corner) {
            f32 p_norm = pow(pow(outside.x, exponent) + pow(outside.y, exponent), 1.0 / exponent);
            V2 p_norm_gradient = pow(outside / p_norm, (V2)(exponent - 1.0));
            distance = (p_norm - radius) / length(p_norm_gradient);
        }
        return distance;
    }

    V2 superellipse_radius_and_exponent_matching_circle(f32 circle_radius, V2 half_size) {
        f32 diagonal_depth = circle_radius * (1.0 - inversesqrt(2.0));
        f32 unclamped_radius = diagonal_depth / (1.0 - pow(2.0, -1.0 / superellipse_exponent));
        f32 radius = min(unclamped_radius, min(half_size.x, half_size.y));
        f32 exponent = radius > 0.0001 ? log(2.0) / -log(1.0 - diagonal_depth / radius) : superellipse_exponent;
        return (V2){ radius, exponent };
    }

    f32 rounded_clip_coverage(V2 pixel, V4 rounded_clip, f32 rounded_clip_radius, f32 rounded_clip_square_corners) {
        V2 clip_half_size = 0.5 * (rounded_clip.zw - rounded_clip.xy);
        V2 clip_position = pixel - 0.5 * (rounded_clip.xy + rounded_clip.zw);
        i32 nearest_corner = (clip_position.y > 0.0 ? 2 : 0) + (clip_position.x > 0.0 ? 1 : 0);
        bool is_square = (((i32)(rounded_clip_square_corners + 0.5) >> nearest_corner) & 1) != 0;
        f32 radius = is_square ? 0.0 : rounded_clip_radius;
        V2 clip_superellipse = superellipse_radius_and_exponent_matching_circle(min(radius, min(clip_half_size.x, clip_half_size.y)), clip_half_size);
        return clamp(0.5 - rounded_rectangle_distance(clip_position, clip_half_size, clip_superellipse.x, clip_superellipse.y), 0.0, 1.0);
    }

    f32 erf7(f32 x) {
        f32 y = clamp(x * 1.1283791671, -100.0, 100.0);
        f32 yy = y * y;
        f32 z = y + (0.24295 + (0.03395 + 0.0104 * yy) * yy) * (y * yy);
        return z / sqrt(1.0 + z * z);
    }

    f32 interleaved_gradient_noise(V2 pixel) {
        return fract(52.9829189 * fract(dot(pixel, (V2){ 0.06711056, 0.00583715 })));
    }

    V3 srgb_from_oklab(V3 oklab) {
        V3 lms_cube_root = (V3){
            oklab.x + 0.3963377774 * oklab.y + 0.2158037573 * oklab.z,
            oklab.x - 0.1055613458 * oklab.y - 0.0638541728 * oklab.z,
            oklab.x - 0.0894841775 * oklab.y - 1.2914855480 * oklab.z
        };
        V3 lms = lms_cube_root * lms_cube_root * lms_cube_root;
        V3 linear = (V3){
             4.0767416621 * lms.x - 3.3077115913 * lms.y + 0.2309699292 * lms.z,
            -1.2684380046 * lms.x + 2.6097574011 * lms.y - 0.3413193965 * lms.z,
            -0.0041960863 * lms.x - 0.7034186147 * lms.y + 1.7076147010 * lms.z
        };
        linear = clamp(linear, 0.0, 1.0);
        V3 encoded_low = 12.92 * linear;
        V3 encoded_high = 1.055 * pow(linear, (V3)(1.0 / 2.4)) - 0.055;
        return mix(encoded_low, encoded_high, step((V3)0.0031308, linear));
    }

    V3 oklab_from_srgb(V3 srgb) {
        V3 linear = mix(srgb / 12.92, pow((max(srgb, 0.0) + 0.055) / 1.055, (V3)2.4), step((V3)0.04045, srgb));
        V3 lms = (V3){
            0.4122214708 * linear.r + 0.5363325363 * linear.g + 0.0514459929 * linear.b,
            0.2119034982 * linear.r + 0.6806995451 * linear.g + 0.1073969566 * linear.b,
            0.0883024619 * linear.r + 0.2817188376 * linear.g + 0.6299787005 * linear.b
        };
        V3 lms_cube_root = pow(max(lms, 0.0), (V3)(1.0 / 3.0));
        return (V3){
            0.2104542553 * lms_cube_root.x + 0.7936177850 * lms_cube_root.y - 0.0040720468 * lms_cube_root.z,
            1.9779984951 * lms_cube_root.x - 2.4285922050 * lms_cube_root.y + 0.4505937099 * lms_cube_root.z,
            0.0259040371 * lms_cube_root.x + 0.7827717662 * lms_cube_root.y - 0.8086757660 * lms_cube_root.z
        };
    }

    V4 color_from_packed(u32 packed_color) {
        return (V4)((V4_u32){ packed_color >> 24, packed_color >> 16, packed_color >> 8, packed_color } & 0xffu) / 255.0;
    }
)

enum { SLUG_TEXTURE_WIDTH = 4096, SLUG_LOG_TEXTURE_WIDTH = 12, SLUG_TEXTURE_ROWS = 64, SLUG_MAX_BANDS = 16, SLUG_MAX_GRADIENT_STOPS = 4 };
_Static_assert(SLUG_TEXTURE_WIDTH == 1 << SLUG_LOG_TEXTURE_WIDTH, "the Slug shaders wrap band data at 4096 texels");

typedef struct {
    f32 x1, y1, x2, y2, x3, y3;
} Slug_Curve;

typedef struct {
    V4 em_bounds;
    V4_i32 band_location;
    V4 band_transform;
    bool has_outline;
} Slug_Glyph;

typedef struct {
    V4 em_bounds;
    V4_i32 band_location;
    V4 band_transform;
    V2 pixels_from_em_x_axis;
    V2 pixels_from_em_y_axis;
    V2 pixels_from_em_origin;
    u32 color;
    f32 stem_darkening;
    u32 weight_boost;
    u32 is_contrast_aware;
} Slug_Instance;

typedef struct {
    V4 gradient_stop_offsets;
    V4 gradient_stop_colors[SLUG_MAX_GRADIENT_STOPS];
    V4 rounded_clip;
    V2 gradient_direction;
    f32 gradient_start;
    u32 gradient_stop_count;
    f32 rounded_clip_radius;
    f32 rounded_clip_square_corners;
    GPU_Texture_Id curves;
    GPU_Texture_Unsigned_Id bands;
} Slug_Arguments;

#include "base/slug/slug.c"

static struct {
    u16 *curve_texels;
    u32 curve_texel_count;
    u16 *band_texels;
    u32 band_texel_count;
    u32 generation;
} slug_atlas;

static u32 slug_curves_in_fullest_band(const Slug_Curve *curves, u32 curve_count, u32 band_count, f32 start, f32 band_size, bool bands_are_horizontal) {
    f32 overlap = 1.f / 1024.f;
    u32 fullest = 0;
    for (u32 band = 0; band < band_count; band += 1) {
        f32 low = start + band_size * (f32)band - overlap;
        f32 high = start + band_size * (f32)(band + 1) + overlap;
        u32 count = 0;
        for (u32 c = 0; c < curve_count; c += 1) {
            const Slug_Curve *curve = &curves[c];
            f32 a = bands_are_horizontal ? curve->y1 : curve->x1;
            f32 b = bands_are_horizontal ? curve->y2 : curve->x2;
            bool start_is_off_band = a < b || a > b;
            f32 d = bands_are_horizontal ? curve->y3 : curve->x3;
            bool end_is_off_band = b < d || b > d;
            bool is_line_along_band = !start_is_off_band && !end_is_off_band;
            f32 curve_low = MIN(a, MIN(b, d));
            f32 curve_high = MAX(a, MAX(b, d));
            bool crosses_band = !is_line_along_band && curve_high >= low && curve_low <= high;
            count += crosses_band;
        }
        fullest = MAX(fullest, count);
    }
    return fullest;
}

static u32 slug_band_count(const Slug_Curve *curves, u32 curve_count, f32 start, f32 length, bool bands_are_horizontal) {
    u32 best_band_count = 1;
    u32 best_fullest = slug_curves_in_fullest_band(curves, curve_count, 1, start, length, bands_are_horizontal);
    for (u32 band_count = 2; band_count <= SLUG_MAX_BANDS; band_count += 1) {
        u32 fullest = slug_curves_in_fullest_band(curves, curve_count, band_count, start, length / (f32)band_count, bands_are_horizontal);
        if (fullest < best_fullest) {
            best_fullest = fullest;
            best_band_count = band_count;
        }
    }
    return best_band_count;
}

static void slug_draw(Platform *platform, const Slug_Instance *instances, u32 instance_count, const Slug_Arguments *arguments, Rectangle_Clip clip) {
    enum { CURVE_TEXTURE_KEY_PART = 1, BAND_TEXTURE_KEY_PART = 2 };
    enum { SLUG_TEXTURE_KEY_TAG = 0x51u };
    u64 generation_key = ((u64)SLUG_TEXTURE_KEY_TAG << 56) | ((u64)slug_atlas.generation << 2);
    u32 curve_rows = slug_atlas.curve_texel_count / SLUG_TEXTURE_WIDTH + 1;
    GPU_Texture curve_description = {
        .key = generation_key | CURVE_TEXTURE_KEY_PART,
        .width = SLUG_TEXTURE_WIDTH,
        .height = curve_rows,
        .format = GPU_Texture_Format_RGBA16F,
        .filter = GPU_Texture_Filter_NEAREST,
        .pixels = { .data = slug_atlas.curve_texels, .size = (u64)SLUG_TEXTURE_WIDTH * curve_rows * 8 },
    };
    u32 band_rows = slug_atlas.band_texel_count / SLUG_TEXTURE_WIDTH + 1;
    GPU_Texture band_description = {
        .key = generation_key | BAND_TEXTURE_KEY_PART,
        .width = SLUG_TEXTURE_WIDTH,
        .height = band_rows,
        .format = GPU_Texture_Format_RG16UI,
        .filter = GPU_Texture_Filter_NEAREST,
        .pixels = { .data = slug_atlas.band_texels, .size = (u64)SLUG_TEXTURE_WIDTH * band_rows * 4 },
    };
    GPU_Texture_Id curve_texture = gpu_texture_id(platform, &curve_description);
    GPU_Texture_Id band_texture = gpu_texture_id(platform, &band_description);

    V4 bounds = {0};
    if (instance_count > 0) {
        bounds = (V4){ .x = CALC_FLT_MAX, .y = CALC_FLT_MAX, .z = -CALC_FLT_MAX, .w = -CALC_FLT_MAX };
        for (u32 i = 0; i < instance_count; i += 1) {
            const Slug_Instance *instance = &instances[i];
            V4 em = instance->em_bounds;
            V2 x_axis = instance->pixels_from_em_x_axis;
            V2 y_axis = instance->pixels_from_em_y_axis;
            V2 origin = instance->pixels_from_em_origin;
            bounds.x = MIN(bounds.x, origin.x + MIN(em.x * x_axis.x, em.z * x_axis.x) + MIN(em.y * y_axis.x, em.w * y_axis.x));
            bounds.y = MIN(bounds.y, origin.y + MIN(em.x * x_axis.y, em.z * x_axis.y) + MIN(em.y * y_axis.y, em.w * y_axis.y));
            bounds.z = MAX(bounds.z, origin.x + MAX(em.x * x_axis.x, em.z * x_axis.x) + MAX(em.y * y_axis.x, em.w * y_axis.x));
            bounds.w = MAX(bounds.w, origin.y + MAX(em.x * x_axis.y, em.z * x_axis.y) + MAX(em.y * y_axis.y, em.w * y_axis.y));
        }
        f32 dilation_margin = 2.f;
        bounds = (V4){ .x = bounds.x - dilation_margin, .y = bounds.y - dilation_margin, .z = bounds.z + dilation_margin, .w = bounds.w + dilation_margin };
    }

    Slug_Arguments clipped_arguments = *arguments;
    clipped_arguments.rounded_clip = clip.rounded_rectangle;
    clipped_arguments.rounded_clip_radius = clip.rounded_radius;
    clipped_arguments.rounded_clip_square_corners = (f32)clip.rounded_square_corners;
    clipped_arguments.curves = curve_texture;
    clipped_arguments.bands = (GPU_Texture_Unsigned_Id)band_texture;
    GPU_Draw draw = {
        .clip = clip.rectangle,
        .shader = &shader_slug,
        .bounds = bounds,
        .arguments = gpu_arguments(clipped_arguments),
        .instances = { .data = instances, .size = instance_count * sizeof *instances },
        .instance_count = instance_count,
        .blend_mode = GPU_Blend_Mode_ALPHA,
        .target = platform->gpu_draw_target,
    };
    gpu_draw(platform, &draw);
}

static Slug_Glyph slug_glyph_build(Platform *platform, ttf_Outline outline, f32 em_per_unit) {
    if (slug_atlas.curve_texels == 0) {
        slug_atlas.curve_texels = arena_make(platform->persistent_arena, SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS * 4, u16);
        slug_atlas.band_texels = arena_make(platform->persistent_arena, SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS * 2, u16);
    }
    Scratch scratch = scratch_begin(platform->frame_arena);
    const ttf_Vertex *vertices = outline.vertices;
    int vertex_count = outline.vertex_count;
    u32 curve_capacity = (u32)MAX(vertex_count, 1);
    Slug_Curve *curves = arena_make(scratch.arena, curve_capacity, Slug_Curve);
    u32 *curve_locations = arena_make(scratch.arena, curve_capacity, u32);
    u32 curve_count = 0;

    int contour_start = 0;
    for (int contour_number = 0; contour_number < vertex_count && contour_start < vertex_count; contour_number += 1) {
        int contour_end = contour_start + 1;
        while (contour_end < vertex_count && vertices[contour_end].kind != ttf_Vertex_Kind_MOVE) contour_end += 1;
        u32 contour_texel_count = (u32)(contour_end - contour_start);
        u32 room_in_row = SLUG_TEXTURE_WIDTH - slug_atlas.curve_texel_count % SLUG_TEXTURE_WIDTH;
        if (contour_texel_count > room_in_row) slug_atlas.curve_texel_count += room_in_row;
        assert(slug_atlas.curve_texel_count + contour_texel_count <= SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS);

        f32 x = calc_f32_from_f16_bits(calc_f16_bits_from_f32(vertices[contour_start].x * em_per_unit));
        f32 y = calc_f32_from_f16_bits(calc_f16_bits_from_f32(vertices[contour_start].y * em_per_unit));
        for (int v = contour_start + 1; v < contour_end; v += 1) {
            const ttf_Vertex *vertex = &vertices[v];
            bool is_curve = vertex->kind == ttf_Vertex_Kind_QUADRATIC;
            u16 end_x = calc_f16_bits_from_f32(vertex->x * em_per_unit);
            u16 control_x = is_curve ? calc_f16_bits_from_f32(vertex->control_x * em_per_unit) : end_x;
            u16 end_y = calc_f16_bits_from_f32(vertex->y * em_per_unit);
            u16 control_y = is_curve ? calc_f16_bits_from_f32(vertex->control_y * em_per_unit) : end_y;
            u16 *texel = &slug_atlas.curve_texels[slug_atlas.curve_texel_count * 4];
            texel[0] = calc_f16_bits_from_f32(x);
            texel[1] = calc_f16_bits_from_f32(y);
            texel[2] = control_x;
            texel[3] = control_y;
            curves[curve_count] = (Slug_Curve){
                .x1 = x, .y1 = y,
                .x2 = calc_f32_from_f16_bits(control_x), .y2 = calc_f32_from_f16_bits(control_y),
                .x3 = calc_f32_from_f16_bits(end_x), .y3 = calc_f32_from_f16_bits(end_y),
            };
            curve_locations[curve_count] = slug_atlas.curve_texel_count;
            curve_count += 1;
            slug_atlas.curve_texel_count += 1;
            x = calc_f32_from_f16_bits(end_x);
            y = calc_f32_from_f16_bits(end_y);
        }
        u16 *last_texel = &slug_atlas.curve_texels[slug_atlas.curve_texel_count * 4];
        last_texel[0] = calc_f16_bits_from_f32(x);
        last_texel[1] = calc_f16_bits_from_f32(y);
        slug_atlas.curve_texel_count += 1;
        contour_start = contour_end;
    }

    Slug_Glyph glyph = {0};
    glyph.has_outline = curve_count > 0;
    if (glyph.has_outline) {
        f32 min_x = curves[0].x1, min_y = curves[0].y1, max_x = curves[0].x1, max_y = curves[0].y1;
        for (u32 c = 0; c < curve_count; c += 1) {
            const Slug_Curve *curve = &curves[c];
            min_x = MIN(min_x, MIN(curve->x1, MIN(curve->x2, curve->x3)));
            max_x = MAX(max_x, MAX(curve->x1, MAX(curve->x2, curve->x3)));
            min_y = MIN(min_y, MIN(curve->y1, MIN(curve->y2, curve->y3)));
            max_y = MAX(max_y, MAX(curve->y1, MAX(curve->y2, curve->y3)));
        }
        f32 height = MAX(max_y - min_y, 1.f / 65536.f);
        u32 horizontal_band_count = slug_band_count(curves, curve_count, min_y, height, true);
        f32 width = MAX(max_x - min_x, 1.f / 65536.f);
        u32 vertical_band_count = slug_band_count(curves, curve_count, min_x, width, false);

        u32 header_count = horizontal_band_count + vertical_band_count;
        u32 room_in_row = SLUG_TEXTURE_WIDTH - slug_atlas.band_texel_count % SLUG_TEXTURE_WIDTH;
        if (header_count > room_in_row) slug_atlas.band_texel_count += room_in_row;

        typedef struct { u32 location; f32 sort_key; } Band_Entry;
        u32 glyph_texel = slug_atlas.band_texel_count;
        Band_Entry *entries = arena_make(scratch.arena, curve_count, Band_Entry);
        f32 overlap = 1.f / 1024.f;
        u32 write = glyph_texel + header_count;
        for (u32 direction = 0; direction < 2; direction += 1) {
            bool bands_are_horizontal = direction == 0;
            f32 start = bands_are_horizontal ? min_y : min_x;
            u32 band_count = bands_are_horizontal ? horizontal_band_count : vertical_band_count;
            f32 band_size = (bands_are_horizontal ? height : width) / (f32)band_count;
            for (u32 band = 0; band < band_count; band += 1) {
                f32 low = start + band_size * (f32)band - overlap;
                f32 high = start + band_size * (f32)(band + 1) + overlap;
                u32 entry_count = 0;
                for (u32 c = 0; c < curve_count; c += 1) {
                    const Slug_Curve *curve = &curves[c];
                    f32 a = bands_are_horizontal ? curve->y1 : curve->x1;
                    f32 b = bands_are_horizontal ? curve->y2 : curve->x2;
                    bool start_is_off_band = a < b || a > b;
                    f32 d = bands_are_horizontal ? curve->y3 : curve->x3;
                    bool end_is_off_band = b < d || b > d;
                    bool is_line_along_band = !start_is_off_band && !end_is_off_band;
                    f32 curve_low = MIN(a, MIN(b, d));
                    f32 curve_high = MAX(a, MAX(b, d));
                    bool crosses_band = !is_line_along_band && curve_high >= low && curve_low <= high;
                    if (crosses_band) {
                        f32 sort_key = bands_are_horizontal ? MAX(curve->x1, MAX(curve->x2, curve->x3)) : MAX(curve->y1, MAX(curve->y2, curve->y3));
                        u32 insert_at = entry_count;
                        while (insert_at > 0 && entries[insert_at - 1].sort_key < sort_key) {
                            entries[insert_at] = entries[insert_at - 1];
                            insert_at -= 1;
                        }
                        entries[insert_at] = (Band_Entry){ .location = curve_locations[c], .sort_key = sort_key };
                        entry_count += 1;
                    }
                }
                assert(entry_count <= SLUG_TEXTURE_WIDTH);
                u32 room_in_row_for_list = SLUG_TEXTURE_WIDTH - write % SLUG_TEXTURE_WIDTH;
                if (entry_count > room_in_row_for_list) write += room_in_row_for_list;
                assert(write - glyph_texel <= 0xffff);
                u32 header = glyph_texel + (bands_are_horizontal ? band : horizontal_band_count + band);
                slug_atlas.band_texels[header * 2 + 0] = (u16)entry_count;
                slug_atlas.band_texels[header * 2 + 1] = (u16)(write - glyph_texel);
                assert(write + entry_count <= SLUG_TEXTURE_WIDTH * SLUG_TEXTURE_ROWS);
                for (u32 e = 0; e < entry_count; e += 1) {
                    slug_atlas.band_texels[write * 2 + 0] = (u16)(entries[e].location % SLUG_TEXTURE_WIDTH);
                    slug_atlas.band_texels[write * 2 + 1] = (u16)(entries[e].location / SLUG_TEXTURE_WIDTH);
                    write += 1;
                }
            }
        }
        slug_atlas.band_texel_count = write;

        glyph.em_bounds = (V4){ .x = min_x, .y = min_y, .z = max_x, .w = max_y };
        glyph.band_location = (V4_i32){
            .x = (i32)(glyph_texel % SLUG_TEXTURE_WIDTH),
            .y = (i32)(glyph_texel / SLUG_TEXTURE_WIDTH),
            .z = (i32)(vertical_band_count - 1),
            .w = (i32)(horizontal_band_count - 1),
        };
        f32 horizontal_band_scale = (f32)horizontal_band_count / height;
        f32 vertical_band_scale = (f32)vertical_band_count / width;
        glyph.band_transform = (V4){ .x = vertical_band_scale, .y = horizontal_band_scale, .z = -min_x * vertical_band_scale, .w = -min_y * horizontal_band_scale };
        slug_atlas.generation += 1;
        if (BUILD_DEBUG) base_platform_request_frame(platform);
    }
    scratch_end(scratch);
    return glyph;
}

enum {
    BASE_MAX_ICONS = 64,
    BASE_ICON_MAX_OUTLINE_GLYPHS = 16,
    BASE_ICON_MAX_QUADRATICS_PER_CUBIC = 64,
    BASE_ICON_OUTLINE_CIRCLE_SEGMENTS = 8,
    BASE_ICON_OUTLINE_SEGMENTS_PER_QUADRATIC = 8,
};
static struct {
    String names[BASE_MAX_ICONS];
    svg_Image images[BASE_MAX_ICONS];
    Slug_Glyph *shape_glyphs[BASE_MAX_ICONS];
    u32 count;
    struct { Icon_Id icon; u32 width_key; Slug_Glyph glyph; } outline_glyphs[BASE_ICON_MAX_OUTLINE_GLYPHS];
    u32 outline_glyph_count;
} base_icons;

static ttf_Outline base_icon_shape_outline(Arena *arena, const svg_Image *image, const svg_Shape *shape, f32 em_per_unit) {
    u32 capacity = 0;
    for (u32 c = 0; c < shape->contour_count; c += 1) capacity += 2 + image->contours[shape->first_contour + c].point_count / 3 * BASE_ICON_MAX_QUADRATICS_PER_CUBIC;
    ttf_Outline outline = { .vertices = arena_make(arena, MAX(capacity, 1), ttf_Vertex) };
    f32 tolerance = 1.f / 4096.f;
    f32 cubic_error_per_third_difference = 0.0481125224f;
    u32 contour_count = shape->contour_count;
    for (u32 c = 0; c < contour_count; c += 1) {
        const svg_Contour *contour = &image->contours[shape->first_contour + c];
        const svg_Point *points = image->points + contour->first_point;
        V2 start = { .x = points[0].x * em_per_unit, .y = -points[0].y * em_per_unit };
        outline.vertices[outline.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_MOVE, .x = start.x, .y = start.y };
        outline.vertex_count += 1;
        V2 end = start;
        u32 point_count = contour->point_count;
        for (u32 k = 1; k + 2 < point_count; k += 3) {
            V2 p0 = end;
            V2 p1 = { .x = points[k].x * em_per_unit, .y = -points[k].y * em_per_unit };
            V2 p2 = { .x = points[k + 1].x * em_per_unit, .y = -points[k + 1].y * em_per_unit };
            V2 p3 = { .x = points[k + 2].x * em_per_unit, .y = -points[k + 2].y * em_per_unit };
            V2 third_difference = calc_v2_add(calc_v2_sub(p3, p0), calc_v2_scale(calc_v2_sub(p1, p2), 3.f));
            f32 error_for_one_piece = cubic_error_per_third_difference * calc_v2_len(third_difference) / tolerance;
            u32 piece_count = 1;
            while (piece_count < BASE_ICON_MAX_QUADRATICS_PER_CUBIC && (f32)(piece_count * piece_count * piece_count) < error_for_one_piece) piece_count += 1;
            for (u32 piece = 0; piece < piece_count; piece += 1) {
                V2 q3 = p3;
                f32 t1 = (f32)(piece + 1) / (f32)piece_count;
                f32 s1 = 1.f - t1;
                bool is_last_piece = piece + 1 == piece_count;
                if (!is_last_piece) {
                    q3 = calc_v2_add(calc_v2_add(calc_v2_scale(p0, s1 * s1 * s1), calc_v2_scale(p1, 3.f * s1 * s1 * t1)), calc_v2_add(calc_v2_scale(p2, 3.f * s1 * t1 * t1), calc_v2_scale(p3, t1 * t1 * t1)));
                }
                f32 t0 = (f32)piece / (f32)piece_count;
                f32 h = t1 - t0;
                V2 q0 = end;
                f32 s0 = 1.f - t0;
                V2 derivative_0 = calc_v2_add(calc_v2_add(calc_v2_scale(calc_v2_sub(p1, p0), 3.f * s0 * s0), calc_v2_scale(calc_v2_sub(p2, p1), 6.f * s0 * t0)), calc_v2_scale(calc_v2_sub(p3, p2), 3.f * t0 * t0));
                V2 q1 = calc_v2_add(q0, calc_v2_scale(derivative_0, h / 3.f));
                V2 derivative_1 = calc_v2_add(calc_v2_add(calc_v2_scale(calc_v2_sub(p1, p0), 3.f * s1 * s1), calc_v2_scale(calc_v2_sub(p2, p1), 6.f * s1 * t1)), calc_v2_scale(calc_v2_sub(p3, p2), 3.f * t1 * t1));
                V2 q2 = calc_v2_sub(q3, calc_v2_scale(derivative_1, h / 3.f));
                V2 control = calc_v2_scale(calc_v2_sub(calc_v2_scale(calc_v2_add(q1, q2), 3.f), calc_v2_add(q0, q3)), 0.25f);
                outline.vertices[outline.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_QUADRATIC, .x = q3.x, .y = q3.y, .control_x = control.x, .control_y = control.y };
                outline.vertex_count += 1;
                end = q3;
            }
        }
        bool is_open = calc_v2_len(calc_v2_sub(end, start)) > 1e-6f;
        if (is_open) {
            outline.vertices[outline.vertex_count] = (ttf_Vertex){
                .kind = ttf_Vertex_Kind_LINE,
                .x = start.x,
                .y = start.y,
                .control_x = start.x,
                .control_y = start.y,
            };
            outline.vertex_count += 1;
        }
    }
    return outline;
}

static void base_gpu_draw_icon(Platform *platform, Icon_Id icon, f32 turns, V4 rectangle, u32 current_color, Rectangle_Clip clip, f32 outline_width) {
    assert(0 < icon && (u32)icon <= base_icons.count);
    f32 box_width = rectangle.z - rectangle.x;
    f32 box_height = rectangle.w - rectangle.y;

    if (box_width > 0 && box_height > 0) {
        u32 icon_index = (u32)icon - 1;
        const svg_Image *image = &base_icons.images[icon_index];
        f32 em_per_unit = 1.f / MAX(image->width, image->height);
        if (base_icons.shape_glyphs[icon_index] == 0) {
            Slug_Glyph *glyphs = arena_make(platform->persistent_arena, MAX(image->shape_count, 1), Slug_Glyph);
            u32 shape_count = image->shape_count;
            for (u32 shape_index = 0; shape_index < shape_count; shape_index += 1) {
                const svg_Shape *shape = &image->shapes[shape_index];
                if (shape->fill.kind != svg_Paint_Kind_NONE) {
                    Scratch scratch = scratch_begin(platform->frame_arena);
                    ttf_Outline outline = base_icon_shape_outline(scratch.arena, image, shape, em_per_unit);
                    glyphs[shape_index] = slug_glyph_build(platform, outline, 1.f);
                    scratch_end(scratch);
                }
            }
            base_icons.shape_glyphs[icon_index] = glyphs;
        }

        f32 radians = turns * 2.f * CALC_PI_F32;
        bool is_quarter_turned = fabsf(sinf(radians)) > 0.5f;
        f32 unrotated_width = is_quarter_turned ? box_height : box_width;
        f32 unrotated_height = is_quarter_turned ? box_width : box_height;
        V2 scale = { .x = unrotated_width / (image->width * em_per_unit), .y = unrotated_height / (image->height * em_per_unit) };
        V2 center = { .x = 0.5f * (rectangle.x + rectangle.z), .y = 0.5f * (rectangle.y + rectangle.w) };
        V2 em_center = { .x = 0.5f * image->width * em_per_unit, .y = 0.5f * image->height * em_per_unit };
        M3 transform = calc_m3_model_column_major(scale, radians, em_center, calc_v2_sub(center, em_center));
        Slug_Instance instance = {
            .pixels_from_em_x_axis = { .x = transform.c[0][0], .y = transform.c[0][1] },
            .pixels_from_em_y_axis = { .x = -transform.c[1][0], .y = -transform.c[1][1] },
            .pixels_from_em_origin = { .x = transform.c[2][0], .y = transform.c[2][1] },
        };

        if (outline_width > 0) {
            f32 image_units_per_pixel = 0.5f * (image->width / box_width + image->height / box_height);
            f32 width = outline_width * image_units_per_pixel * em_per_unit;
            u32 width_key = (u32)roundf(width * 65536.f);
            u32 found = BASE_ICON_MAX_OUTLINE_GLYPHS;
            for (u32 i = 0; i < base_icons.outline_glyph_count; i += 1) {
                bool matches = base_icons.outline_glyphs[i].icon == icon && base_icons.outline_glyphs[i].width_key == width_key;
                if (matches) found = i;
            }
            if (found == BASE_ICON_MAX_OUTLINE_GLYPHS) {
                ensure(base_icons.outline_glyph_count < BASE_ICON_MAX_OUTLINE_GLYPHS);
                Scratch scratch = scratch_begin(platform->frame_arena);
                u32 shape_outline_count = image->shape_count;
                ttf_Outline *shape_outlines = arena_make(scratch.arena, MAX(shape_outline_count, 1), ttf_Outline);
                u32 polygon_capacity = 0;
                u32 vertex_capacity = 0;
                for (u32 shape_index = 0; shape_index < shape_outline_count; shape_index += 1) {
                    const svg_Shape *shape = &image->shapes[shape_index];
                    if (shape->fill.kind != svg_Paint_Kind_NONE) shape_outlines[shape_index] = base_icon_shape_outline(scratch.arena, image, shape, em_per_unit);
                    polygon_capacity += (u32)shape_outlines[shape_index].vertex_count * BASE_ICON_OUTLINE_SEGMENTS_PER_QUADRATIC;
                    vertex_capacity += (u32)shape_outlines[shape_index].vertex_count;
                }
                V2 *polygon = arena_make(scratch.arena, MAX(polygon_capacity, 1), V2);
                vertex_capacity += polygon_capacity * (5 + 1 + BASE_ICON_OUTLINE_CIRCLE_SEGMENTS);
                ttf_Outline grown = { .vertices = arena_make(scratch.arena, MAX(vertex_capacity, 1), ttf_Vertex) };

                f32 largest_area = 0;
                f32 outer_sign = 1.f;
                for (u32 pass = 0; pass < 2; pass += 1) {
                    bool is_growing_pass = pass == 1;
                    for (u32 shape_index = 0; shape_index < shape_outline_count; shape_index += 1) {
                        ttf_Outline shape_outline = shape_outlines[shape_index];
                        int contour_start = 0;
                        for (int contour_number = 0; contour_number < shape_outline.vertex_count && contour_start < shape_outline.vertex_count; contour_number += 1) {
                            int contour_end = contour_start + 1;
                            while (contour_end < shape_outline.vertex_count && shape_outline.vertices[contour_end].kind != ttf_Vertex_Kind_MOVE) contour_end += 1;

                            u32 polygon_count = 0;
                            V2 previous = { .x = shape_outline.vertices[contour_start].x, .y = shape_outline.vertices[contour_start].y };
                            for (int v = contour_start + 1; v < contour_end; v += 1) {
                                const ttf_Vertex *vertex = &shape_outline.vertices[v];
                                bool is_quadratic = vertex->kind == ttf_Vertex_Kind_QUADRATIC;
                                u32 segment_count = is_quadratic ? BASE_ICON_OUTLINE_SEGMENTS_PER_QUADRATIC : 1;
                                for (u32 segment = 1; segment <= segment_count; segment += 1) {
                                    f32 t = (f32)segment / (f32)segment_count;
                                    f32 u = 1.f - t;
                                    polygon[polygon_count] = (V2){
                                        .x = u * u * previous.x + 2.f * u * t * vertex->control_x + t * t * vertex->x,
                                        .y = u * u * previous.y + 2.f * u * t * vertex->control_y + t * t * vertex->y,
                                    };
                                    polygon_count += 1;
                                }
                                previous = (V2){ .x = vertex->x, .y = vertex->y };
                            }

                            f32 area = 0;
                            for (u32 i = 0; i < polygon_count; i += 1) {
                                V2 a = polygon[i];
                                V2 b = polygon[(i + 1) % polygon_count];
                                area += a.x * b.y - b.x * a.y;
                            }
                            if (!is_growing_pass && fabsf(area) > largest_area) {
                                largest_area = fabsf(area);
                                outer_sign = area < 0 ? -1.f : 1.f;
                            }

                            bool is_outer = area * outer_sign > 0;
                            if (is_growing_pass && is_outer) {
                                for (int v = contour_start; v < contour_end; v += 1) {
                                    grown.vertices[grown.vertex_count] = shape_outline.vertices[v];
                                    grown.vertex_count += 1;
                                }
                                for (u32 i = 0; i < polygon_count; i += 1) {
                                    V2 a = polygon[i];
                                    V2 b = polygon[(i + 1) % polygon_count];
                                    f32 length = calc_v2_len(calc_v2_sub(b, a));
                                    if (length > 1e-6f) {
                                        V2 normal = { .x = -(b.y - a.y) * width / length, .y = (b.x - a.x) * width / length };
                                        V2 corners[4] = { calc_v2_sub(a, normal), calc_v2_sub(b, normal), calc_v2_add(b, normal), calc_v2_add(a, normal) };
                                        f32 corner_area = 0;
                                        for (u32 k = 0; k < 4; k += 1) corner_area += corners[k].x * corners[(k + 1) % 4].y - corners[(k + 1) % 4].x * corners[k].y;
                                        bool should_reverse = corner_area * outer_sign < 0;
                                        for (u32 k = 0; k <= 4; k += 1) {
                                            V2 corner = corners[should_reverse ? (4 - k) % 4 : k % 4];
                                            ttf_Vertex_Kind kind = k == 0 ? ttf_Vertex_Kind_MOVE : ttf_Vertex_Kind_LINE;
                                            grown.vertices[grown.vertex_count] = (ttf_Vertex){ .kind = kind, .x = corner.x, .y = corner.y, .control_x = corner.x, .control_y = corner.y };
                                            grown.vertex_count += 1;
                                        }
                                    }

                                    grown.vertices[grown.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_MOVE, .x = a.x + width, .y = a.y };
                                    grown.vertex_count += 1;
                                    f32 segment_angle = outer_sign * 2.f * CALC_PI_F32 / (f32)BASE_ICON_OUTLINE_CIRCLE_SEGMENTS;
                                    f32 control_distance = width / cosf(0.5f * segment_angle);
                                    for (u32 k = 1; k <= BASE_ICON_OUTLINE_CIRCLE_SEGMENTS; k += 1) {
                                        f32 angle = segment_angle * (f32)k;
                                        f32 middle_angle = angle - 0.5f * segment_angle;
                                        bool is_closing = k == BASE_ICON_OUTLINE_CIRCLE_SEGMENTS;
                                        grown.vertices[grown.vertex_count] = (ttf_Vertex){
                                            .kind = ttf_Vertex_Kind_QUADRATIC,
                                            .x = is_closing ? a.x + width : a.x + width * cosf(angle),
                                            .y = is_closing ? a.y : a.y + width * sinf(angle),
                                            .control_x = a.x + control_distance * cosf(middle_angle),
                                            .control_y = a.y + control_distance * sinf(middle_angle),
                                        };
                                        grown.vertex_count += 1;
                                    }
                                }
                            }
                            contour_start = contour_end;
                        }
                    }
                }
                assert((u32)grown.vertex_count <= vertex_capacity);

                base_icons.outline_glyphs[base_icons.outline_glyph_count].icon = icon;
                base_icons.outline_glyphs[base_icons.outline_glyph_count].width_key = width_key;
                base_icons.outline_glyphs[base_icons.outline_glyph_count].glyph = slug_glyph_build(platform, grown, 1.f);
                found = base_icons.outline_glyph_count;
                base_icons.outline_glyph_count += 1;
                scratch_end(scratch);
            }

            const Slug_Glyph *glyph = &base_icons.outline_glyphs[found].glyph;
            if (glyph->has_outline) {
                instance.em_bounds = glyph->em_bounds;
                instance.band_location = glyph->band_location;
                instance.band_transform = glyph->band_transform;
                instance.color = current_color;
                Slug_Arguments arguments = {0};
                slug_draw(platform, &instance, 1, &arguments, clip);
            }
        } else {
            u32 shape_count = image->shape_count;
            for (u32 shape_index = 0; shape_index < shape_count; shape_index += 1) {
                const svg_Shape *shape = &image->shapes[shape_index];
                const Slug_Glyph *glyph = &base_icons.shape_glyphs[icon_index][shape_index];
                bool is_visible = shape->fill.kind != svg_Paint_Kind_NONE && glyph->has_outline;
                if (is_visible) {
                    Slug_Arguments arguments = {0};
                    u32 color = shape->fill.kind == svg_Paint_Kind_CURRENT_COLOR ? current_color : shape->fill.color;
                    if (shape->fill.kind == svg_Paint_Kind_GRADIENT) {
                        const svg_Gradient *gradient = &image->gradients[shape->fill.gradient];
                        ensure(gradient->stop_count <= SLUG_MAX_GRADIENT_STOPS);
                        const f32 *m = gradient->gradient_from_image;
                        arguments.gradient_direction = (V2){ .x = m[0] / em_per_unit, .y = -m[2] / em_per_unit };
                        arguments.gradient_start = m[4];
                        arguments.gradient_stop_count = gradient->stop_count;
                        u32 stop_count = gradient->stop_count;
                        for (u32 stop = 0; stop < stop_count; stop += 1) {
                            const svg_Gradient_Stop *gradient_stop = &image->stops[gradient->first_stop + stop];
                            (&arguments.gradient_stop_offsets.x)[stop] = gradient_stop->offset;
                            V4 stop_color = {0};
                            colour_float_from_packed(gradient_stop->color, (f32 *)&stop_color);
                            stop_color.w *= shape->fill_opacity;
                            arguments.gradient_stop_colors[stop] = stop_color;
                        }
                    }
                    instance.em_bounds = glyph->em_bounds;
                    instance.band_location = glyph->band_location;
                    instance.band_transform = glyph->band_transform;
                    u32 alpha = (u32)roundf((f32)(color & 0xff) * shape->fill_opacity);
                    instance.color = (color & 0xffffff00u) | alpha;
                    slug_draw(platform, &instance, 1, &arguments, clip);
                }
            }
        }
    }
}

// TODO(felix): Once the metaprogram supports comptime execution, parse and embed the icons at compile-time.
static Icon_Id base_icon_from_embedded_file(Platform *platform, String name) {
    Icon_Id icon = 0;
    for (u32 i = 0; i < base_icons.count; i += 1) {
        if (string_equals(base_icons.names[i], name)) icon = (Icon_Id)(i + 1);
    }

    if (icon == 0) {
        String file = base_embedded_files_get(name);
        ensure(file.count > 0);
        ensure(base_icons.count < BASE_MAX_ICONS);

        enum { ICON_PARSE_MEMORY_SIZE = 1 << 19 };
        Scratch scratch = scratch_begin(platform->frame_arena);
        void *memory = arena_make_(scratch.arena, ICON_PARSE_MEMORY_SIZE, 1, false);
        svg_Image parsed = svg_parse(file.data, file.count, memory, ICON_PARSE_MEMORY_SIZE);
        ensure(parsed.error == svg_Error_OK);

        Arena *arena = platform->persistent_arena;
        svg_Image image = parsed;
        image.shapes = arena_push(arena, parsed.shapes, parsed.shape_count * sizeof *parsed.shapes);
        image.contours = arena_push(arena, parsed.contours, parsed.contour_count * sizeof *parsed.contours);
        image.points = arena_push(arena, parsed.points, parsed.point_count * sizeof *parsed.points);
        image.gradients = arena_push(arena, parsed.gradients, parsed.gradient_count * sizeof *parsed.gradients);
        image.stops = arena_push(arena, parsed.stops, parsed.stop_count * sizeof *parsed.stops);

        base_icons.names[base_icons.count] = name;
        base_icons.images[base_icons.count] = image;
        base_icons.count += 1;
        icon = (Icon_Id)base_icons.count;
        scratch_end(scratch);
    }
    return icon;
}

static V2 base_icon_size(Icon_Id icon) {
    assert(0 < icon && (u32)icon <= base_icons.count);
    const svg_Image *image = &base_icons.images[(u32)icon - 1];
    V2 size = { .x = image->width, .y = image->height };
    return size;
}

enum { TEXT_STEM_DARKENING_DIRECTION = 1 };
enum {
    TEXT_GLYPH_CAPACITY = 1 << 13,
    TEXT_LOG_GLYPH_CAPACITY = 13,
    TEXT_MAX_AXES = 3,
    TEXT_DEFAULT_WEIGHT = 400,
    TEXT_MAX_FONTS = 4,
};

static Text_Measurement base_gpu_draw_or_measure_text(Platform *platform, String font_file, String text, V2 position, f32 font_size, f32 font_weight, f32 optical_size, Text_Flags flags, f32 wrap_width, u32 color, Rectangle_Clip clip) {
    assert(font_size > 0);

    typedef struct {
        u64 key;
        bool is_built;
        Slug_Glyph slug;
    } Text_Glyph;

    typedef struct {
        const char *file_data;
        int ascent;
        int descent;
        int line_gap;
        f32 units_per_em;
        f32 cap_height_in_units;
        kbts_shape_context *shape_context;
        kbts_font *shape_font;
        u32 shape_font_handle;
        ttf_Font outlines;
        int axis_count;
        int weight_axis;
        int optical_size_axis;
        f32 axis_defaults[TEXT_MAX_AXES];
        i16 shaped_coordinates[TEXT_MAX_AXES];
        Text_Glyph *glyphs;
        u32 glyph_count;
    } Font;

    assert(font_file.count > 0);
    u32 font_index = 0;
    static Font fonts[TEXT_MAX_FONTS];
    static u32 font_count;
    while (font_index < font_count && fonts[font_index].file_data != font_file.data) font_index += 1;
    bool is_new_font = font_index == font_count;
    if (is_new_font) {
        ensure(font_count < TEXT_MAX_FONTS);
        font_count += 1;
    }
    Font *font = &fonts[font_index];
    if (is_new_font) {
        font->file_data = font_file.data;

        enum { SHAPE_CONTEXT_MEMORY_SIZE = 8 << 20 };
        void *shape_context_memory = arena_make(platform->persistent_arena, SHAPE_CONTEXT_MEMORY_SIZE, u8);
        font->shape_context = kbts_PlaceShapeContextFixedMemory(shape_context_memory, SHAPE_CONTEXT_MEMORY_SIZE);
        // TODO(felix): Fall back to other fonts for CJK, symbols, colour emoji, etc. kbts already shapes with a stack of fallback fonts. We need to choose and embed (or find) the fonts, and render COLR glyphs.
        font->shape_font = kbts_ShapePushFontFromMemory2(font->shape_context, (void *)font_file.data, (int)font_file.count, 0, 0, 0, &font->shape_font_handle);
        ensure(font->shape_font != 0);

        kbts_font_info2_2 metrics = { .Base.Size = sizeof metrics };
        kbts_GetFontInfo2(font->shape_font, &metrics.Base);
        font->units_per_em = (f32)metrics.UnitsPerEm;
        font->cap_height_in_units = (f32)metrics.CapitalHeight;
        font->ascent = metrics.Ascent;
        font->descent = metrics.Descent;
        font->line_gap = metrics.LineGap;
        ensure(font->units_per_em > 0);

        bool outlines_ok = false;
        const unsigned char *ttf_bytes = (const unsigned char *)font_file.data;
        font->outlines = ttf_font(ttf_bytes, &outlines_ok);
        ensure(outlines_ok);

        int instance_count = 0;
        kbts_GetVariationInfo(font->shape_font, &font->axis_count, &instance_count);
        ensure(font->axis_count <= TEXT_MAX_AXES);
        ensure(font->outlines.axis_count == 0 || font->outlines.axis_count == font->axis_count);
        font->weight_axis = -1;
        font->optical_size_axis = -1;
        int axis_count = font->axis_count;
        for (int axis = 0; axis < axis_count; axis += 1) {
            kbts_variation_axis_info axis_info = {0};
            (void)kbts_GetVariationAxisInfo(font->shape_font, axis, &axis_info);
            font->axis_defaults[axis] = axis_info.DefaultValue;
            if (axis_info.Tag == KBTS_FOURCC('w', 'g', 'h', 't')) font->weight_axis = axis;
            if (axis_info.Tag == KBTS_FOURCC('o', 'p', 's', 'z')) font->optical_size_axis = axis;
        }

        font->glyphs = arena_make(platform->persistent_arena, TEXT_GLYPH_CAPACITY, Text_Glyph);
    }

    f32 axis_values[TEXT_MAX_AXES] = {0};
    memcpy(axis_values, font->axis_defaults, sizeof axis_values);
    if (font->weight_axis >= 0) axis_values[font->weight_axis] = font_weight > 0 ? font_weight : (f32)TEXT_DEFAULT_WEIGHT;
    if (font->optical_size_axis >= 0) axis_values[font->optical_size_axis] = optical_size;
    i16 coordinates[TEXT_MAX_AXES] = {0};
    bool can_snap_cap_height = font->cap_height_in_units > 0;
    f32 requested_scale = font_size / font->units_per_em;
    f32 cap_height_rounded = roundf(font->cap_height_in_units * requested_scale);
    f32 cap_height_in_pixels = can_snap_cap_height ? MAX(cap_height_rounded, 1.f) : 0;
    f32 scale = can_snap_cap_height ? cap_height_in_pixels / font->cap_height_in_units : requested_scale;
    f32 pixels_per_em = scale * font->units_per_em;
    f32 ascent = (f32)font->ascent * scale;
    f32 line_height = (f32)(font->ascent - font->descent) * scale;
    f32 line_advance = (f32)(font->ascent - font->descent + font->line_gap) * scale;
    if (font->axis_count > 0) kbts_NormalizeVariationVector(font->shape_font, axis_values, coordinates);
    u64 variation_key = 0;
    for (int axis = 0; axis < TEXT_MAX_AXES; axis += 1) variation_key |= (u64)(u16)coordinates[axis] << (16 * (axis + 1));

    typedef struct {
        u16 id;
        int codepoint;
        kbts_break_flags break_flags;
        i32 advance;
        i32 offset_x;
        i32 offset_y;
    } Shaped_Glyph;

    enum { SHAPE_CACHE_SET_COUNT = 4096, SHAPE_CACHE_WAY_COUNT = 2, SHAPE_CACHE_SIZE_CLASS_COUNT = 32, SHAPE_CACHE_SMALLEST_SIZE_CLASS = 6 };
    typedef struct {
        u64 hash;
        u64 variation_key;
        u32 font_index;
        Text_Flags shaping_flags;
        u32 text_size;
        u32 glyph_count;
        u32 buffer;
        u8 size_class;
    } Shape_Cache_Entry;

    u64 hash = ds_hash_fnv1a_64_update(DS_HASH_FNV1A_64_OFFSET_BASIS, &font_index, sizeof font_index);
    hash = ds_hash_fnv1a_64_update(hash, &variation_key, sizeof variation_key);
    Text_Flags shaping_flags = (Text_Flags)(flags & TEXT_FLAGS_AFFECTING_SHAPING);
    hash = ds_hash_fnv1a_64_update(hash, &shaping_flags, sizeof shaping_flags);
    hash = ds_hash_fnv1a_64_update(hash, text.data, text.count);
    u32 set = (u32)(hash & (SHAPE_CACHE_SET_COUNT - 1));
    static struct {
        Shape_Cache_Entry entries[SHAPE_CACHE_SET_COUNT][SHAPE_CACHE_WAY_COUNT];
        u8 most_recent_way[SHAPE_CACHE_SET_COUNT];
        u32 free_buffers[SHAPE_CACHE_SIZE_CLASS_COUNT];
    } shape_cache;
    Shape_Cache_Entry *ways = shape_cache.entries[set];
    u32 hit_way = SHAPE_CACHE_WAY_COUNT;
    u8 *buffer_base = platform->persistent_arena->memory;
    for (u32 way = 0; way < SHAPE_CACHE_WAY_COUNT; way += 1) {
        const Shape_Cache_Entry *candidate = &ways[way];
        bool matches = candidate->buffer != 0 && candidate->hash == hash && candidate->font_index == font_index;
        matches = matches && candidate->variation_key == variation_key && candidate->shaping_flags == shaping_flags && candidate->text_size == text.count;
        matches = matches && memcmp(buffer_base + candidate->buffer + candidate->glyph_count * sizeof(Shaped_Glyph), text.data, text.count) == 0;
        if (matches) hit_way = way;
    }
    bool is_hit = hit_way < SHAPE_CACHE_WAY_COUNT;
    u32 entry_way = is_hit ? hit_way : 1u - shape_cache.most_recent_way[set];
    shape_cache.most_recent_way[set] = (u8)entry_way;
    Shape_Cache_Entry *entry = &ways[entry_way];

    if (!is_hit) {
        bool coordinates_changed = memcmp(coordinates, font->shaped_coordinates, sizeof coordinates) != 0;
        if (coordinates_changed) {
            (void)kbts_ShapeSetFontVariationVector(font->shape_context, font->shape_font_handle, axis_values);
            memcpy(font->shaped_coordinates, coordinates, sizeof coordinates);
        }

        enum { SHAPED_GLYPHS_PER_BYTE = 2, SHAPED_GLYPHS_EXTRA = 16 };
        u64 shaped_capacity = text.count * SHAPED_GLYPHS_PER_BYTE + SHAPED_GLYPHS_EXTRA;
        Shaped_Glyph *shaped = arena_make(platform->frame_arena, size_t_from_u64(shaped_capacity), Shaped_Glyph);
        kbts_shape_context *context = font->shape_context;
        kbts_ShapeBegin(context, KBTS_DIRECTION_DONT_KNOW, KBTS_LANGUAGE_DONT_KNOW);
        bool has_tabular_figures = !!(shaping_flags & Text_Flag_TABULAR_FIGURES);
        if (has_tabular_figures) kbts_ShapePushFeature(context, KBTS_FEATURE_TAG_tnum, 1);
        kbts_ShapeUtf8(context, text.data, (int)text.count, KBTS_USER_ID_GENERATION_MODE_SOURCE_INDEX);
        if (has_tabular_figures) (void)kbts_ShapePopFeature(context, KBTS_FEATURE_TAG_tnum);
        kbts_ShapeEnd(context);
        ensure(kbts_ShapeError(context) == KBTS_SHAPE_ERROR_NONE);
        kbts_run run = {0};
        u32 shaped_count = 0;
        for (u64 run_number = 0; run_number <= shaped_capacity && kbts_ShapeRun(context, &run); run_number += 1) {
            kbts_glyph *glyph = 0;
            for (u64 glyph_number = 0; glyph_number <= shaped_capacity && kbts_GlyphIteratorNext(&run.Glyphs, &glyph); glyph_number += 1) {
                assert(shaped_count < shaped_capacity);
                kbts_shape_codepoint source = {0};
                (void)kbts_ShapeGetShapeCodepoint(context, glyph->UserIdOrCodepointIndex, &source);
                shaped[shaped_count] = (Shaped_Glyph){
                    .id = glyph->Id,
                    .codepoint = source.Codepoint,
                    .break_flags = source.BreakFlags,
                    .advance = glyph->AdvanceX,
                    .offset_x = glyph->OffsetX,
                    .offset_y = glyph->OffsetY,
                };
                shaped_count += 1;
            }
        }

        u64 buffer_size = shaped_count * sizeof(Shaped_Glyph) + text.count;
        u8 size_class = SHAPE_CACHE_SMALLEST_SIZE_CLASS;
        while (size_class < SHAPE_CACHE_SIZE_CLASS_COUNT && (1ull << size_class) < buffer_size) size_class += 1;
        assert(size_class < SHAPE_CACHE_SIZE_CLASS_COUNT);
        bool can_reuse_buffer = entry->buffer != 0 && entry->size_class >= size_class;
        if (!can_reuse_buffer) {
            if (entry->buffer != 0) {
                memcpy(buffer_base + entry->buffer, &shape_cache.free_buffers[entry->size_class], sizeof(u32));
                shape_cache.free_buffers[entry->size_class] = entry->buffer;
            }
            u32 buffer = shape_cache.free_buffers[size_class];
            if (buffer != 0) {
                memcpy(&shape_cache.free_buffers[size_class], buffer_base + buffer, sizeof(u32));
            } else {
                u64 *memory = arena_make(platform->persistent_arena, size_t_from_u64((1ull << size_class) / sizeof(u64)), u64);
                u64 offset = (u64)((u8 *)memory - buffer_base);
                assert(0 < offset && offset <= 0xffffffffu);
                buffer = (u32)offset;
            }
            entry->buffer = buffer;
            entry->size_class = size_class;
        }
        assert(text.count <= 0xffffffffu);
        entry->hash = hash;
        entry->variation_key = variation_key;
        entry->font_index = font_index;
        entry->shaping_flags = shaping_flags;
        entry->text_size = (u32)text.count;
        entry->glyph_count = shaped_count;
        memcpy(buffer_base + entry->buffer, shaped, shaped_count * sizeof(Shaped_Glyph));
        memcpy(buffer_base + entry->buffer + shaped_count * sizeof(Shaped_Glyph), text.data, text.count);
    }

    f32 stem_darkening_largest_pixels = 0.25f;
    f32 stem_darkening_full_below_size = 12.f;
    f32 stem_darkening_none_above_size = 48.f;
    f32 stem_darkening_fraction = CLAMP((stem_darkening_none_above_size - font_size) / (stem_darkening_none_above_size - stem_darkening_full_below_size), 0, 1.f);
    f32 stem_darkening = (f32)TEXT_STEM_DARKENING_DIRECTION * stem_darkening_largest_pixels * stem_darkening_fraction;
    bool should_draw = color != 0;
    const Shaped_Glyph *shaped_glyphs = (const Shaped_Glyph *)(buffer_base + entry->buffer);
    u64 shaped_glyph_count = entry->glyph_count;
    Slug_Instance *instances = should_draw ? arena_make(platform->frame_arena, size_t_from_u64(MAX(shaped_glyph_count, 1)), Slug_Instance) : 0;
    u32 instance_count = 0;
    bool has_decoration = should_draw && !!(flags & (Text_Flag_UNDERLINE | Text_Flag_STRIKETHROUGH));
    bool centers_lines = should_draw && wrap_width > 0 && !!(flags & Text_Flag_CENTER_LINES);
    bool stores_lines = has_decoration || centers_lines;
    f32 *line_widths = stores_lines ? arena_make(platform->frame_arena, size_t_from_u64(shaped_glyph_count + 1), f32) : 0;
    u32 *line_first_instances = stores_lines ? arena_make(platform->frame_arena, size_t_from_u64(shaped_glyph_count + 1), u32) : 0;

    // TODO(felix): Correctly handle right-to-left runs.

    f32 pen_x = 0;
    f32 line_width = 0;
    f32 widest_line_width = 0;
    u32 line_index = 0;
    f32 word_start_x = 0;
    f32 line_width_before_word = 0;
    u32 word_first_instance = 0;
    bool should_wrap = wrap_width > 0;
    for (u64 i = 0; i < shaped_glyph_count; i += 1) {
        const Shaped_Glyph *glyph = &shaped_glyphs[i];
        bool is_newline = glyph->codepoint == '\n';
        bool is_space = glyph->codepoint == ' ';
        bool previous_is_newline = i > 0 && shaped_glyphs[i - 1].codepoint == '\n';
        bool may_start_line = i == 0 || previous_is_newline || !!(glyph->break_flags & KBTS_BREAK_FLAG_LINE_SOFT);
        bool starts_word = !is_newline && !is_space && may_start_line;
        if (starts_word) {
            word_start_x = pen_x;
            line_width_before_word = line_width;
            word_first_instance = instance_count;
        }

        if (is_newline) {
            widest_line_width = MAX(widest_line_width, line_width);
            if (stores_lines) line_widths[line_index] = line_width;
            pen_x = 0;
            line_width = 0;
            line_index += 1;
            if (stores_lines) line_first_instances[line_index] = instance_count;
        } else {
            int codepoint = glyph->codepoint;
            bool is_default_ignorable = codepoint == 0xad || codepoint == 0x34f || codepoint == 0x61c || codepoint == 0xfeff;
            bool is_mongolian_selector = 0x180b <= codepoint && codepoint <= 0x180f;
            bool is_zero_width = 0x200b <= codepoint && codepoint <= 0x200f;
            bool is_direction_change = 0x202a <= codepoint && codepoint <= 0x202e;
            bool is_invisible_operator = 0x2060 <= codepoint && codepoint <= 0x206f;
            bool is_variation_selector = 0xfe00 <= codepoint && codepoint <= 0xfe0f;
            bool is_tag = 0xe0000 <= codepoint && codepoint <= 0xe0fff;
            is_default_ignorable = is_default_ignorable || is_mongolian_selector || is_zero_width || is_direction_change || is_invisible_operator || is_variation_selector || is_tag;

            u64 glyph_key = (u64)glyph->id | variation_key;
            u32 slot = (u32)((glyph_key * 0x9e3779b97f4a7c15ull) >> (64 - TEXT_LOG_GLYPH_CAPACITY));
            for (u32 probe_count = 0; probe_count < TEXT_GLYPH_CAPACITY && font->glyphs[slot].is_built && font->glyphs[slot].key != glyph_key; probe_count += 1) slot = (slot + 1) & (TEXT_GLYPH_CAPACITY - 1);
            Text_Glyph *text_glyph = &font->glyphs[slot];
            bool is_second_control_block = 0x7f <= codepoint && codepoint <= 0x9f;
            bool is_control = codepoint < 0x20 || is_second_control_block;
            bool has_no_picture = is_control || is_default_ignorable;
            bool is_hidden = glyph->id == 0 && has_no_picture;
            bool needs_building = should_draw && !is_hidden && !text_glyph->is_built;
            f32 advance = is_hidden ? 0 : (f32)glyph->advance * scale;
            if (needs_building) {
                ensure(font->glyph_count < TEXT_GLYPH_CAPACITY / 4 * 3);
                font->glyph_count += 1;
                text_glyph->key = glyph_key;
                text_glyph->is_built = true;
                Scratch scratch = scratch_begin(platform->frame_arena);
                u64 outline_memory_size = font->outlines.outline_memory_size;
                void *outline_memory = arena_make(scratch.arena, size_t_from_u64(outline_memory_size), u8);
                bool outline_ok = false;
                ttf_Outline outline = ttf_glyph_outline(&font->outlines, glyph->id, font->axis_count > 0 ? coordinates : 0, outline_memory, outline_memory_size, &outline_ok);
                ensure(outline_ok);
                text_glyph->slug = slug_glyph_build(platform, outline, 1.f / font->units_per_em);
                scratch_end(scratch);
            }
            const Slug_Glyph *slug = &text_glyph->slug;

            if (should_draw && !is_hidden && slug->has_outline) {
                f32 baseline = roundf(position.y + ascent + (f32)line_index * line_advance);
                instances[instance_count] = (Slug_Instance){
                    .em_bounds = slug->em_bounds,
                    .band_location = slug->band_location,
                    .band_transform = slug->band_transform,
                    .pixels_from_em_x_axis = { .x = pixels_per_em },
                    .pixels_from_em_y_axis = { .y = -pixels_per_em },
                    .pixels_from_em_origin = { .x = position.x + pen_x + (f32)glyph->offset_x * scale, .y = baseline - (f32)glyph->offset_y * scale },
                    .color = color,
                    .stem_darkening = stem_darkening,
                    .weight_boost = (u32)Text_Weight_Boost_STEM_DARKENING,
                    .is_contrast_aware = true,
                };
                instance_count += 1;
            }

            pen_x += advance;
            bool counts_toward_width = !is_space || !!(flags & Text_Flag_MEASURE_TRAILING_SPACES);
            if (counts_toward_width) line_width = pen_x;

            bool is_last_glyph = i + 1 == shaped_glyph_count;
            const Shaped_Glyph *next = is_last_glyph ? 0 : &shaped_glyphs[i + 1];
            bool next_ends_word = is_last_glyph || next->codepoint == ' ' || next->codepoint == '\n' || !!(next->break_flags & KBTS_BREAK_FLAG_LINE_SOFT);
            bool ends_word = !is_space && next_ends_word;
            bool word_overflows_line = should_wrap && ends_word && word_start_x > 0 && line_width > wrap_width;
            if (word_overflows_line) {
                widest_line_width = MAX(widest_line_width, line_width_before_word);
                if (stores_lines) line_widths[line_index] = line_width_before_word;
                f32 baseline_shift = roundf(position.y + ascent + (f32)(line_index + 1) * line_advance) - roundf(position.y + ascent + (f32)line_index * line_advance);
                for (u32 instance = word_first_instance; instance < instance_count; instance += 1) {
                    instances[instance].pixels_from_em_origin.x -= word_start_x;
                    instances[instance].pixels_from_em_origin.y += baseline_shift;
                }
                pen_x -= word_start_x;
                line_width = pen_x;
                line_index += 1;
                if (stores_lines) line_first_instances[line_index] = word_first_instance;
            }
        }
    }
    widest_line_width = MAX(widest_line_width, line_width);
    if (stores_lines) line_widths[line_index] = line_width;

    for (u32 line = 0; centers_lines && line <= line_index; line += 1) {
        u32 end_instance = line < line_index ? line_first_instances[line + 1] : instance_count;
        f32 space_before_line = 0.5f * (wrap_width - line_widths[line]);
        for (u32 instance = line_first_instances[line]; instance < end_instance; instance += 1) instances[instance].pixels_from_em_origin.x += space_before_line;
    }

    if (instance_count > 0) {
        Slug_Arguments arguments = {0};
        slug_draw(platform, instances, instance_count, &arguments, clip);
    }

    if (has_decoration) {
        f32 fallback_thickness = font->units_per_em / 14.f;
        f32 decoration_positions[2] = {
            font->outlines.underline_thickness > 0 ? (f32)font->outlines.underline_position : -font->units_per_em / 10.f,
            font->outlines.strikeout_thickness > 0 ? (f32)font->outlines.strikeout_position : font->cap_height_in_units * 0.5f + fallback_thickness * 0.5f,
        };
        f32 decoration_thicknesses[2] = {
            font->outlines.underline_thickness > 0 ? (f32)font->outlines.underline_thickness : fallback_thickness,
            font->outlines.strikeout_thickness > 0 ? (f32)font->outlines.strikeout_thickness : fallback_thickness,
        };
        Text_Flags decoration_flags[2] = { Text_Flag_UNDERLINE, Text_Flag_STRIKETHROUGH };
        for (u32 decoration = 0; decoration < 2; decoration += 1) {
            bool is_wanted = !!(flags & decoration_flags[decoration]);
            f32 thickness_rounded = roundf(decoration_thicknesses[decoration] * scale);
            f32 thickness = MAX(thickness_rounded, 1.f);
            f32 offset_above_baseline = roundf(decoration_positions[decoration] * scale);
            for (u32 line = 0; is_wanted && line <= line_index; line += 1) {
                if (line_widths[line] > 0) {
                    f32 baseline = roundf(position.y + ascent + (f32)line * line_advance);
                    f32 top = baseline - offset_above_baseline;
                    f32 left = centers_lines ? position.x + 0.5f * (wrap_width - line_widths[line]) : position.x;
                    Rectangle_Draw line_draw = {
                        .rectangle = { .x = left, .y = top, .z = left + line_widths[line], .w = top + thickness },
                        .clip = clip,
                        .background_colors = { color, color, color, color },
                    };
                    base_gpu_draw_rectangle(platform, &line_draw);
                }
            }
        }
    }

    Text_Measurement measurement = {
        .size = { .x = widest_line_width, .y = (f32)line_index * line_advance + line_height },
        .ascent = ascent,
    };
    return measurement;
}

static void base_gpu_draw_rectangle(Platform *platform, const Rectangle_Draw *rectangle) {
    // NOTE(felix): border_radius is the radius of a circular corner. We fit superellipse corners to the same depth on the corner's diagonal, so both kinds match visually. A radius of half the shorter side gives a pill (or a circle for a square) in both modes.
    typedef struct {
        V4 rectangle;
        V4 corner_radii;
        V4 rounded_clip;
        V4 texture_rectangle;
        V4_u32 background_colors;
        u32 border_color;
        u32 flags;
        f32 border_width;
        f32 antialiasing_margin;
        f32 rounded_clip_radius;
        f32 shadow_standard_deviation;
        V3 screen_x_from_rectangle;
        V3 screen_y_from_rectangle;
        V3 screen_w_from_rectangle;
    } Rectangle_Instance;

    enum {
        Rectangle_Instance_Flag_CIRCULAR_CORNERS = 1 << 0,
        Rectangle_Instance_Flag_TEXTURE          = 1 << 1,
        Rectangle_Instance_Flag_TEXTURE_NEAREST  = 1 << 2,
        Rectangle_Instance_Flag_TRANSFORMED      = 1 << 3,
        Rectangle_Instance_Flag_GRADIENT         = 1 << 8,
    };
    enum { RECTANGLE_INSTANCE_SQUARE_CORNERS_SHIFT = 4, RECTANGLE_INSTANCE_SQUARE_CORNERS_MASK = 0xf };

    typedef struct {
        GPU_Texture_Id texture;
        u32 padding[3];
    } Rectangle_Arguments;

    META(shader_code
        typedef struct {
            V4 position;
            META(flat)
            V4 rectangle;
            V4 corner_radii;
            V4 rounded_clip;
            V4 texture_rectangle;
            V4 background_top_left;
            V4 background_top_right;
            V4 background_bottom_left;
            V4 background_bottom_right;
            V4 border_color;
            f32 border_width;
            f32 antialiasing_margin;
            f32 rounded_clip_radius;
            u32 flags;
            V2 shadow_size;
            f32 shadow_corner_radius;
            f32 shadow_min_edge;
            f32 shadow_inverse_levien_deviation;
            f32 shadow_exponent;
            f32 shadow_inverse_exponent;
            f32 shadow_scale;
        } Rectangle_Varyings;

        Rectangle_Varyings rectangle_vertex(GPU_Shader_Input gpu, Rectangle_Instance instance) {
            V4 background[4] = {
                color_from_packed(instance.background_colors.x),
                color_from_packed(instance.background_colors.y),
                color_from_packed(instance.background_colors.z),
                color_from_packed(instance.background_colors.w)
            };
            bool is_gradient = (instance.flags & Rectangle_Instance_Flag_GRADIENT) != 0;
            if (is_gradient) {
                f32 reference_hue = 0.0;
                f32 highest_chroma = 0.0;
                f32 achromatic_chroma = 0.001;
                for (i32 i = 0; i < 4; i += 1) {
                    V3 oklab = oklab_from_srgb(background[i].rgb);
                    f32 chroma = length(oklab.yz);
                    f32 hue = chroma < achromatic_chroma ? 0.0 : atan(oklab.z, oklab.y);
                    background[i].xyz = (V3){ oklab.x, chroma, hue };
                    if (chroma > highest_chroma) {
                        highest_chroma = chroma;
                        reference_hue = hue;
                    }
                }
                f32 full_turn = 6.28318530718;
                for (i32 i = 0; i < 4; i += 1) {
                    f32 hue = background[i].y < achromatic_chroma ? reference_hue : background[i].z;
                    background[i].z = hue - full_turn * round((hue - reference_hue) / full_turn);
                }
            }

            V2 shadow_size = (V2)0.0;
            f32 shadow_corner_radius = 0.0;
            f32 shadow_min_edge = 0.0;
            f32 shadow_inverse_levien_deviation = 0.0;
            f32 shadow_exponent = 0.0;
            f32 shadow_inverse_exponent = 0.0;
            f32 shadow_scale = 0.0;
            if (instance.shadow_standard_deviation > 0.0) {
                V2 size = instance.rectangle.zw - instance.rectangle.xy - 2.0 * instance.antialiasing_margin;
                shadow_min_edge = min(size.x, size.y);
                f32 max_corner_radius = 0.5 * shadow_min_edge;
                f32 levien_deviation = 1.41421356 * instance.shadow_standard_deviation;
                f32 corner_radius = max(max(instance.corner_radii.x, instance.corner_radii.y), max(instance.corner_radii.z, instance.corner_radii.w));
                shadow_corner_radius = min(length((V2){ corner_radius, 2.0 * levien_deviation }), max_corner_radius);
                f32 inner_corner_radius = min(length((V2){ corner_radius, 1.15 * levien_deviation }), max_corner_radius);
                shadow_exponent = 2.0 * shadow_corner_radius / inner_corner_radius;
                shadow_inverse_exponent = 1.0 / shadow_exponent;
                shadow_inverse_levien_deviation = 1.0 / levien_deviation;
                V2 half_size_in_deviations = 0.5 * shadow_inverse_levien_deviation * size;
                V2 edge_falloff = exp(-half_size_in_deviations * half_size_in_deviations);
                f32 eccentricity_correction = 1.25 * levien_deviation * (edge_falloff.x - edge_falloff.y);
                shadow_size = size + (V2){ min(eccentricity_correction, 0.0), -max(eccentricity_correction, 0.0) };
                shadow_scale = 0.5 * erf7(shadow_inverse_levien_deviation * 0.5 * (max(shadow_size.x, shadow_size.y) - 0.5 * corner_radius));
            }

            V3 point = (V3){ mix(instance.rectangle.xy, instance.rectangle.zw, gpu.uv), 1.0 };
            V4 screen_point = (V4){ dot(instance.screen_x_from_rectangle, point), dot(instance.screen_y_from_rectangle, point), 0.0, dot(instance.screen_w_from_rectangle, point) };
            return (Rectangle_Varyings){
                .position = gpu.transform * screen_point,
                .rectangle = instance.rectangle,
                .corner_radii = instance.corner_radii,
                .rounded_clip = instance.rounded_clip,
                .texture_rectangle = instance.texture_rectangle,
                .background_top_left = background[0],
                .background_top_right = background[1],
                .background_bottom_left = background[2],
                .background_bottom_right = background[3],
                .border_color = color_from_packed(instance.border_color),
                .border_width = instance.border_width,
                .antialiasing_margin = instance.antialiasing_margin,
                .rounded_clip_radius = instance.rounded_clip_radius,
                .flags = instance.flags,
                .shadow_size = shadow_size,
                .shadow_corner_radius = shadow_corner_radius,
                .shadow_min_edge = shadow_min_edge,
                .shadow_inverse_levien_deviation = shadow_inverse_levien_deviation,
                .shadow_exponent = shadow_exponent,
                .shadow_inverse_exponent = shadow_inverse_exponent,
                .shadow_scale = shadow_scale,
            };
        }

        V4 rectangle_fragment(GPU_Shader_Input gpu, Rectangle_Varyings varyings, Rectangle_Arguments arguments) {
            V2 box_min = varyings.rectangle.xy + varyings.antialiasing_margin;
            V2 box_max = varyings.rectangle.zw - varyings.antialiasing_margin;
            f32 border_width = varyings.border_width;
            f32 drawn_border_width = border_width;
            bool circular_corners = (varyings.flags & Rectangle_Instance_Flag_CIRCULAR_CORNERS) != 0;
            if (circular_corners) {
                box_min = round(box_min);
                box_max = round(box_max);
                drawn_border_width = border_width > 0.0 ? max(round(border_width), 1.0) : 0.0;
            }

            V2 half_size = 0.5 * (box_max - box_min);
            V2 inner_half_size = max(half_size - drawn_border_width, 0.0);
            V4 corner_radii = varyings.corner_radii;
            V2 pixel = mix(varyings.rectangle.xy, varyings.rectangle.zw, gpu.uv);
            V2 position = pixel - 0.5 * (box_min + box_max);
            f32 corner_radius = position.y < 0.0 ? (position.x < 0.0 ? corner_radii.x : corner_radii.y) : (position.x < 0.0 ? corner_radii.z : corner_radii.w);
            f32 outer_radius = min(corner_radius, min(half_size.x, half_size.y));
            f32 inner_radius = max(outer_radius - drawn_border_width, 0.0);
            f32 outer_exponent = circle_exponent;
            f32 inner_exponent = circle_exponent;
            if (!circular_corners) {
                V2 outer_superellipse = superellipse_radius_and_exponent_matching_circle(outer_radius, half_size);
                outer_radius = outer_superellipse.x;
                outer_exponent = outer_superellipse.y;
                V2 inner_superellipse = superellipse_radius_and_exponent_matching_circle(inner_radius, inner_half_size);
                inner_radius = inner_superellipse.x;
                inner_exponent = inner_superellipse.y;
            }
            f32 outer_distance = rounded_rectangle_distance(position, half_size, outer_radius, outer_exponent);
            f32 inner_distance = rounded_rectangle_distance(position, inner_half_size, inner_radius, inner_exponent);
            V2 screen_pixel = pixel;
            bool is_transformed = (varyings.flags & Rectangle_Instance_Flag_TRANSFORMED) != 0;
            if (is_transformed) {
                f32 units_per_pixel = max(length((V2){ dFdx(outer_distance), dFdy(outer_distance) }), 0.000001);
                outer_distance /= units_per_pixel;
                inner_distance = outer_distance + drawn_border_width;
                screen_pixel = varyings.position.xy;
            }

            V2 blend = clamp((pixel - box_min) / max(box_max - box_min, (V2)0.0001), 0.0, 1.0);
            V2 texture_position = mix(varyings.texture_rectangle.xy, varyings.texture_rectangle.zw, blend);
            bool texture_is_nearest = (varyings.flags & Rectangle_Instance_Flag_TEXTURE_NEAREST) != 0;
            if (texture_is_nearest) {
                V2 texture_size = (V2)textureSize(arguments.texture, 0);
                texture_position = (floor(texture_position * texture_size) + 0.5) / texture_size;
            }
            // NOTE(felix): Gradients are dithered with interleaved gradient noise (Jimenez 2014) to fix banding in the 8-bit target.
            f32 dither = (interleaved_gradient_noise(varyings.position.xy) - 0.5) / 255.0;
            V4 background_color = varyings.background_top_left;
            bool has_texture = (varyings.flags & Rectangle_Instance_Flag_TEXTURE) != 0;
            bool is_gradient = (varyings.flags & Rectangle_Instance_Flag_GRADIENT) != 0;
            if (has_texture) background_color = texture(arguments.texture, texture_position);
            else if (is_gradient) {
                V4 top = mix(varyings.background_top_left, varyings.background_top_right, blend.x);
                V4 bottom = mix(varyings.background_bottom_left, varyings.background_bottom_right, blend.x);
                V4 oklch = mix(top, bottom, blend.y);
                V3 oklab = (V3){ oklch.x, oklch.y * cos(oklch.z), oklch.y * sin(oklch.z) };
                background_color = (V4){ srgb_from_oklab(oklab) + dither, oklch.w };
            }

            f32 clip_coverage = 1.0;
            if (varyings.rounded_clip_radius > 0.0) {
                f32 rounded_clip_square_corners = (f32)((varyings.flags >> RECTANGLE_INSTANCE_SQUARE_CORNERS_SHIFT) & RECTANGLE_INSTANCE_SQUARE_CORNERS_MASK);
                clip_coverage = rounded_clip_coverage(screen_pixel, varyings.rounded_clip, varyings.rounded_clip_radius, rounded_clip_square_corners);
            }

            V4 color = (V4)0.0;
            f32 shadow_inverse_levien_deviation = varyings.shadow_inverse_levien_deviation;
            if (shadow_inverse_levien_deviation > 0.0) {
                f32 shadow_exponent = varyings.shadow_exponent;
                f32 x0 = abs(position.x) - (0.5 * varyings.shadow_size.x - varyings.shadow_corner_radius);
                f32 y0 = abs(position.y) - (0.5 * varyings.shadow_size.y - varyings.shadow_corner_radius);
                f32 distance_outside = pow(pow(max(x0, 0.0), shadow_exponent) + pow(max(y0, 0.0), shadow_exponent), varyings.shadow_inverse_exponent);
                f32 distance_inside = min(max(x0, y0), 0.0);
                f32 distance = distance_outside + distance_inside - varyings.shadow_corner_radius;
                f32 shadow_coverage = varyings.shadow_scale * (erf7(shadow_inverse_levien_deviation * (varyings.shadow_min_edge + distance)) - erf7(shadow_inverse_levien_deviation * distance));
                f32 alpha = background_color.a * shadow_coverage * clip_coverage;
                f32 dithered_alpha = max(alpha + dither * clamp(alpha * 255.0, 0.0, 1.0), 0.0);
                color = (V4){ background_color.rgb * dithered_alpha, dithered_alpha };
            } else {
                f32 outer_coverage = clamp(0.5 - outer_distance, 0.0, 1.0);
                f32 inner_coverage = drawn_border_width > 0.0 ? clamp(0.5 - inner_distance, 0.0, 1.0) : 1.0;
                V4 premultiplied_background = (V4){ background_color.rgb * background_color.a, background_color.a };
                V4 border_color = varyings.border_color;
                V4 premultiplied_border = (V4){ border_color.rgb * border_color.a, border_color.a };
                color = mix(premultiplied_border, premultiplied_background, inner_coverage) * outer_coverage * clip_coverage;
            }
            return color;
        }
    )
    META(vertex_shader = rectangle_vertex, fragment_shader = rectangle_fragment)
    extern const GPU_Shader shader_rectangle;

    enum { ANTIALIASING_MARGIN = 1 };
    bool circular_corners = false; // Always use superellipses
    u32 flags = (rectangle->clip.rounded_square_corners & RECTANGLE_INSTANCE_SQUARE_CORNERS_MASK) << RECTANGLE_INSTANCE_SQUARE_CORNERS_SHIFT;
    if (circular_corners) flags |= Rectangle_Instance_Flag_CIRCULAR_CORNERS;
    if (rectangle->texture != 0) flags |= Rectangle_Instance_Flag_TEXTURE;
    if (rectangle->texture_filter == GPU_Texture_Filter_NEAREST) flags |= Rectangle_Instance_Flag_TEXTURE_NEAREST;
    M4 transform = rectangle->transform;
    bool is_transformed = memcmp(&transform, &(M4){0}, sizeof transform) != 0;
    if (is_transformed) flags |= Rectangle_Instance_Flag_TRANSFORMED;
    bool is_one_color = true;
    for (Corner corner = 0; corner < Corner_COUNT; corner += 1) is_one_color = is_one_color && rectangle->background_colors[corner] == rectangle->background_colors[0];
    if (!is_one_color) flags |= Rectangle_Instance_Flag_GRADIENT;
    bool transform_is_affine = fabsf(transform.c[0][3]) + fabsf(transform.c[1][3]) < 0.000001f;
    assert(!is_transformed || transform_is_affine || rectangle->shadow_standard_deviation <= 0);
    bool texture_rectangle_is_unset = memcmp(&rectangle->texture_rectangle, &(V4){0}, sizeof rectangle->texture_rectangle) == 0;
    V4 whole_texture = { .x = 0, .y = 0, .z = 1.f, .w = 1.f };

    Rectangle_Instance instance = {
        .corner_radii = {
            .x = rectangle->corner_radii[Corner_TOP_LEFT],
            .y = rectangle->corner_radii[Corner_TOP_RIGHT],
            .z = rectangle->corner_radii[Corner_BOTTOM_LEFT],
            .w = rectangle->corner_radii[Corner_BOTTOM_RIGHT],
        },
        .rounded_clip = rectangle->clip.rounded_rectangle,
        .texture_rectangle = texture_rectangle_is_unset ? whole_texture : rectangle->texture_rectangle,
        .background_colors = {
            .x = rectangle->background_colors[Corner_TOP_LEFT],
            .y = rectangle->background_colors[Corner_TOP_RIGHT],
            .z = rectangle->background_colors[Corner_BOTTOM_LEFT],
            .w = rectangle->background_colors[Corner_BOTTOM_RIGHT],
        },
        .border_width = rectangle->border_width,
        .flags = flags,
        .antialiasing_margin = ANTIALIASING_MARGIN,
        .rounded_clip_radius = rectangle->clip.rounded_radius,
        .border_color = rectangle->border_color,
        .shadow_standard_deviation = MAX(rectangle->shadow_standard_deviation, 0),
        .screen_x_from_rectangle = { .x = 1.f },
        .screen_y_from_rectangle = { .y = 1.f },
        .screen_w_from_rectangle = { .z = 1.f },
    };

    if (is_transformed) {
        instance.screen_x_from_rectangle = (V3){ .x = transform.c[0][0], .y = transform.c[1][0], .z = transform.c[3][0] };
        instance.screen_y_from_rectangle = (V3){ .x = transform.c[0][1], .y = transform.c[1][1], .z = transform.c[3][1] };
        instance.screen_w_from_rectangle = (V3){ .x = transform.c[0][3], .y = transform.c[1][3], .z = transform.c[3][3] };

        V2 rectangle_corners[4] = {
            { .x = rectangle->rectangle.x, .y = rectangle->rectangle.y },
            { .x = rectangle->rectangle.z, .y = rectangle->rectangle.y },
            { .x = rectangle->rectangle.z, .y = rectangle->rectangle.w },
            { .x = rectangle->rectangle.x, .y = rectangle->rectangle.w },
        };
        V2 screen_corners[4] = {0};
        for (int i = 0; i < 4; i += 1) {
            V4 point = calc_m4_mul_v4_column_major(transform, (V4){ .x = rectangle_corners[i].x, .y = rectangle_corners[i].y, .w = 1.f });
            screen_corners[i] = (V2){ .x = point.x / point.w, .y = point.y / point.w };
        }
        f32 fewest_pixels_per_unit = 1e30f;
        for (int i = 0; i < 4; i += 1) {
            int next = (i + 1) % 4;
            f32 rectangle_length = calc_v2_len(calc_v2_sub(rectangle_corners[next], rectangle_corners[i]));
            f32 screen_length = calc_v2_len(calc_v2_sub(screen_corners[next], screen_corners[i]));
            fewest_pixels_per_unit = MIN(fewest_pixels_per_unit, screen_length / MAX(rectangle_length, 0.000001f));
        }
        enum { TRANSFORMED_MARGIN_SAFETY = 2 };
        instance.antialiasing_margin = (f32)(ANTIALIASING_MARGIN * TRANSFORMED_MARGIN_SAFETY) / MAX(fewest_pixels_per_unit, 0.000001f);
    }

    f32 standard_deviation = rectangle->shadow_standard_deviation;
    if (standard_deviation > 0) instance.antialiasing_margin += ceilf(3.f * standard_deviation);
    f32 margin = instance.antialiasing_margin;

    instance.rectangle = (V4){
        .x = rectangle->rectangle.x - margin,
        .y = rectangle->rectangle.y - margin,
        .z = rectangle->rectangle.z + margin,
        .w = rectangle->rectangle.w + margin,
    };
    V4 bounds = instance.rectangle;
    if (is_transformed) {
        bounds = (V4){ .x = CALC_FLT_MAX, .y = CALC_FLT_MAX, .z = -CALC_FLT_MAX, .w = -CALC_FLT_MAX };
        bool corners_are_in_front = true;
        V2 drawn_corners[4] = {
            { .x = instance.rectangle.x, .y = instance.rectangle.y },
            { .x = instance.rectangle.z, .y = instance.rectangle.y },
            { .x = instance.rectangle.z, .y = instance.rectangle.w },
            { .x = instance.rectangle.x, .y = instance.rectangle.w },
        };
        for (int i = 0; i < 4; i += 1) {
            V3 point = { .x = drawn_corners[i].x, .y = drawn_corners[i].y, .z = 1.f };
            f32 screen_w = calc_v3_dot(instance.screen_w_from_rectangle, point);
            corners_are_in_front = corners_are_in_front && screen_w > 0;
            f32 inverse_w = screen_w > 0 ? 1.f / screen_w : 0;
            f32 screen_x = calc_v3_dot(instance.screen_x_from_rectangle, point);
            f32 screen_y = calc_v3_dot(instance.screen_y_from_rectangle, point);
            bounds = (V4){ .x = MIN(bounds.x, screen_x * inverse_w), .y = MIN(bounds.y, screen_y * inverse_w), .z = MAX(bounds.z, screen_x * inverse_w), .w = MAX(bounds.w, screen_y * inverse_w) };
        }
        if (!corners_are_in_front) bounds = (V4){0};
    }

    bool is_solid_quad = is_one_color && rectangle->texture == 0 && !is_transformed && rectangle->border_width <= 0 && standard_deviation <= 0 && rectangle->clip.rounded_radius <= 0;
    for (Corner corner = 0; corner < Corner_COUNT; corner += 1) is_solid_quad = is_solid_quad && rectangle->corner_radii[corner] <= 0;
    const f32 *edges = &rectangle->rectangle.x;
    for (int edge = 0; edge < 4; edge += 1) {
        static const f32 pixel_edge_tolerance = 0.001f;
        bool edge_is_on_pixel_boundary = fabsf(edges[edge] - roundf(edges[edge])) < pixel_edge_tolerance;
        is_solid_quad = is_solid_quad && edge_is_on_pixel_boundary;
    }

    typedef struct {
        V4 rectangle;
        V4 premultiplied_color;
    } Solid_Instance;

    META(shader_code
        typedef struct {
            V4 position;
            META(flat)
            V4 premultiplied_color;
        } Solid_Varyings;

        Solid_Varyings solid_vertex(GPU_Shader_Input gpu, Solid_Instance instance) {
            V2 corner = mix(instance.rectangle.xy, instance.rectangle.zw, gpu.uv);
            return (Solid_Varyings){ gpu.transform * (V4){ corner, 0.0, 1.0 }, instance.premultiplied_color };
        }

        V4 solid_fragment(Solid_Varyings varyings) {
            return varyings.premultiplied_color;
        }
    )
    META(vertex_shader = solid_vertex, fragment_shader = solid_fragment)
    extern const GPU_Shader shader_solid;

    Solid_Instance solid_instance = { .rectangle = rectangle->rectangle };
    Rectangle_Arguments arguments = { .texture = rectangle->texture };
    GPU_Draw draw = {
        .clip = rectangle->clip.rectangle,
        .shader = &shader_rectangle,
        .bounds = bounds,
        .arguments = gpu_arguments(arguments),
        .instances = { .data = &instance, .size = sizeof instance },
        .instance_count = 1,
        .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
        .target = platform->gpu_draw_target,
    };
    if (is_solid_quad) {
        V4 *color = &solid_instance.premultiplied_color;
        colour_float_from_packed(rectangle->background_colors[0], (f32 *)color);
        color->x *= color->w;
        color->y *= color->w;
        color->z *= color->w;

        draw.shader = &shader_solid;
        draw.bounds = rectangle->rectangle;
        draw.arguments = (GPU_Bytes){0};
        draw.instances = (GPU_Bytes){ .data = &solid_instance, .size = sizeof solid_instance };
        bool is_opaque = color->w >= 1.f;
        draw.blend_mode = is_opaque ? GPU_Blend_Mode_NONE : GPU_Blend_Mode_PREMULTIPLIED_ALPHA;
    }
    gpu_draw(platform, &draw);
}


#endif // BASE_GPU_IMPLEMENTATION
