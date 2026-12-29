// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(TTF_H)
#define TTF_H


#if !defined(TTF_FUNCTION)
    #define TTF_FUNCTION
#endif

typedef struct {
    const unsigned char *data;
    unsigned glyf_offset;
    unsigned loca_offset;
    unsigned gvar_offset;
    int glyph_count;
    int axis_count;
    _Bool loca_is_long;
    int underline_position;
    int underline_thickness;
    int strikeout_position;
    int strikeout_thickness;
    int outline_point_capacity;
    int outline_contour_capacity;
    unsigned long long outline_memory_size;
} ttf_Font;

typedef enum {
    ttf_Vertex_Kind_MOVE = 0,
    ttf_Vertex_Kind_LINE,
    ttf_Vertex_Kind_QUADRATIC,
} ttf_Vertex_Kind;

typedef struct {
    float x;
    float y;
    float control_x;
    float control_y;
    ttf_Vertex_Kind kind;
} ttf_Vertex;

typedef struct {
    ttf_Vertex *vertices;
    int vertex_count;
} ttf_Outline;

TTF_FUNCTION ttf_Font    ttf_font(const unsigned char *data, _Bool *ok);
TTF_FUNCTION ttf_Outline ttf_glyph_outline(const ttf_Font *font, int glyph, const short *normalized_coordinates, void *memory, unsigned long long memory_size, _Bool *ok);


#endif // TTF_H


#if defined(TTF_IMPLEMENTATION)


enum {
    TTF__MAX_COMPONENT_DEPTH = 16,
    TTF__PHANTOM_POINT_COUNT = 4,
};

typedef struct {
    unsigned char *base;
    unsigned long long size;
    unsigned long long used;
    _Bool ok;
} ttf__Memory;

typedef struct {
    float *x;
    float *y;
    unsigned char *on_curve;
    int point_count;
    int point_capacity;
    int *contour_ends;
    int contour_count;
    int contour_capacity;
} ttf__Points;

static float ttf__f2dot14(const unsigned char *p) {
    int value = (short)(p[0] << 8 | p[1]);
    return (float)value / 16384.f;
}
static int ttf__i16(const unsigned char *p) { return (short)(p[0] << 8 | p[1]); }
static unsigned ttf__u16(const unsigned char *p) { return (unsigned)(p[0] << 8 | p[1]); }
static unsigned ttf__u32(const unsigned char *p) { return (unsigned)p[0] << 24 | (unsigned)p[1] << 16 | (unsigned)p[2] << 8 | (unsigned)p[3]; }

static void *ttf__memory_take(ttf__Memory *memory, unsigned long long size) {
    unsigned long long aligned_used = (memory->used + 7) & ~7ull;
    _Bool fits = memory->ok && aligned_used + size <= memory->size;
    void *result = 0;
    if (fits) {
        result = memory->base + aligned_used;
        for (unsigned long long i = 0; i < size; i += 1) memory->base[aligned_used + i] = 0;
        memory->used = aligned_used + size;
    }
    memory->ok = fits;
    return result;
}

static const unsigned char *ttf__packed_points(const unsigned char *p, ttf__Memory *memory, int point_limit, unsigned short **points, int *count) {
    int total = p[0];
    p += 1;
    if (total & 0x80) {
        total = (total & 0x7f) << 8 | p[0];
        p += 1;
    }
    unsigned short *list = total > 0 ? ttf__memory_take(memory, (unsigned long long)total * sizeof *list) : 0;
    int read = 0;
    unsigned point = 0;
    for (int run_number = 0; run_number < total && list != 0 && read < total; run_number += 1) {
        int control = p[0];
        p += 1;
        int run = (control & 0x7f) + 1;
        _Bool are_words = !!(control & 0x80);
        for (int i = 0; i < run && read < total; i += 1) {
            point += are_words ? ttf__u16(p) : p[0];
            p += are_words ? 2 : 1;
            list[read] = (unsigned short)(point < (unsigned)point_limit ? point : (unsigned)point_limit);
            read += 1;
        }
    }
    *points = list;
    *count = total;
    return p;
}

static const unsigned char *ttf__packed_deltas(const unsigned char *p, int count, int *deltas) {
    int read = 0;
    for (int run_number = 0; run_number < count && read < count; run_number += 1) {
        int control = p[0];
        p += 1;
        int run = (control & 0x3f) + 1;
        _Bool are_zero = (control & 0xc0) == 0x80;
        _Bool are_words = (control & 0xc0) == 0x40;
        _Bool are_longs = (control & 0xc0) == 0xc0;
        for (int i = 0; i < run && read < count; i += 1) {
            int delta = 0;
            if (are_longs) delta = (int)ttf__u32(p);
            else if (are_words) delta = ttf__i16(p);
            else if (!are_zero) delta = (signed char)p[0];
            p += are_longs ? 4 : are_words ? 2 : are_zero ? 0 : 1;
            deltas[read] = delta;
            read += 1;
        }
    }
    return p;
}

static void ttf__deltas_interpolate(const int *original, const int *delta, const unsigned char *touched, float *result, int contour_start, int contour_end) {
    int first_touched = -1;
    for (int i = contour_start; i <= contour_end && first_touched < 0; i += 1) {
        if (touched[i]) first_touched = i;
    }
    if (first_touched >= 0) {
        int count = contour_end - contour_start + 1;
        int reference = first_touched;
        for (int step = 1; step <= count; step += 1) {
            int i = contour_start + (first_touched - contour_start + step) % count;
            if (touched[i]) {
                int low = original[reference] <= original[i] ? reference : i;
                int high = low == reference ? i : reference;
                _Bool references_coincide = original[low] == original[high];
                float coincident_delta = delta[low] == delta[high] ? (float)delta[low] : 0;
                int gap_point = contour_start + (reference - contour_start + 1) % count;
                for (int gap_step = 0; gap_step < count && gap_point != i; gap_step += 1) {
                    int c = original[gap_point];
                    float value = 0;
                    if (references_coincide) value = coincident_delta;
                    else if (c <= original[low]) value = (float)delta[low];
                    else if (c >= original[high]) value = (float)delta[high];
                    else {
                        float t = (float)(c - original[low]) / (float)(original[high] - original[low]);
                        value = (float)delta[low] + t * (float)(delta[high] - delta[low]);
                    }
                    result[gap_point] = value;
                    gap_point = contour_start + (gap_point - contour_start + 1) % count;
                }
                reference = i;
            }
        }
    }
}

static void ttf__deltas(const ttf_Font *font, int glyph, const short *coordinates, ttf__Memory *memory, int point_count, const int *original_x, const int *original_y, const int *contour_ends, int contour_count, float *delta_x, float *delta_y) {
    const unsigned char *gvar = font->data + font->gvar_offset;
    _Bool has_variations = font->gvar_offset != 0 && coordinates != 0 && glyph < font->glyph_count;
    unsigned data_start = 0;
    unsigned data_end = 0;
    if (has_variations) {
        _Bool offsets_are_long = !!(ttf__u16(gvar + 14) & 1);
        data_start = offsets_are_long ? ttf__u32(gvar + 20 + glyph * 4) : ttf__u16(gvar + 20 + glyph * 2) * 2;
        data_end = offsets_are_long ? ttf__u32(gvar + 20 + glyph * 4 + 4) : ttf__u16(gvar + 20 + glyph * 2 + 2) * 2;
        unsigned array_offset = ttf__u32(gvar + 16);
        data_start += array_offset;
        data_end += array_offset;
    }
    has_variations = has_variations && data_end > data_start;

    unsigned long long memory_used_before = memory->used;
    if (has_variations) {
        unsigned short *shared_points = 0;
        int shared_point_count = 0;
        int axis_count = font->axis_count;
        const unsigned char *variation_data = gvar + data_start;
        unsigned tuple_count_and_flags = ttf__u16(variation_data);
        _Bool has_shared_points = !!(tuple_count_and_flags & 0x8000);
        const unsigned char *serialized = variation_data + ttf__u16(variation_data + 2);
        if (has_shared_points) serialized = ttf__packed_points(serialized, memory, point_count - 1, &shared_points, &shared_point_count);

        int *tuple_x = ttf__memory_take(memory, (unsigned long long)point_count * sizeof *tuple_x);
        int *tuple_y = ttf__memory_take(memory, (unsigned long long)point_count * sizeof *tuple_y);
        float *tuple_result_x = ttf__memory_take(memory, (unsigned long long)point_count * sizeof *tuple_result_x);
        float *tuple_result_y = ttf__memory_take(memory, (unsigned long long)point_count * sizeof *tuple_result_y);
        unsigned char *touched = ttf__memory_take(memory, (unsigned long long)point_count);
        int *read_deltas = ttf__memory_take(memory, (unsigned long long)point_count * 2 * sizeof *read_deltas);

        const unsigned char *shared_tuples = gvar + ttf__u32(gvar + 8);
        int tuple_count = (int)(tuple_count_and_flags & 0x0fff);
        const unsigned char *header = variation_data + 4;
        for (int tuple = 0; tuple < tuple_count && memory->ok; tuple += 1) {
            unsigned data_size = ttf__u16(header);
            unsigned tuple_index = ttf__u16(header + 2);
            header += 4;
            const unsigned char *peak = shared_tuples + (tuple_index & 0x0fff) * (unsigned)axis_count * 2;
            if (tuple_index & 0x8000) {
                peak = header;
                header += axis_count * 2;
            }
            const unsigned char *intermediate_start = 0;
            const unsigned char *intermediate_end = 0;
            if (tuple_index & 0x4000) {
                intermediate_start = header;
                intermediate_end = header + axis_count * 2;
                header += axis_count * 4;
            }

            float scalar = 1.f;
            for (int axis = 0; axis < axis_count; axis += 1) {
                int peak_value = ttf__i16(peak + axis * 2);
                float axis_scalar = 1.f;
                if (peak_value != 0) {
                    int coordinate = coordinates[axis];
                    if (intermediate_start != 0) {
                        int start = ttf__i16(intermediate_start + axis * 2);
                        int end = ttf__i16(intermediate_end + axis * 2);
                        _Bool is_outside = coordinate < start || coordinate > end;
                        if (is_outside) axis_scalar = 0;
                        else if (coordinate < peak_value && peak_value != start) axis_scalar = (float)(coordinate - start) / (float)(peak_value - start);
                        else if (coordinate > peak_value && end != peak_value) axis_scalar = (float)(end - coordinate) / (float)(end - peak_value);
                    } else {
                        _Bool is_outside = coordinate == 0 || coordinate < (peak_value < 0 ? peak_value : 0) || coordinate > (peak_value > 0 ? peak_value : 0);
                        axis_scalar = is_outside ? 0 : (float)coordinate / (float)peak_value;
                    }
                }
                scalar *= axis_scalar;
            }

            const unsigned char *tuple_data = serialized;
            serialized += data_size;
            _Bool applies = scalar > 0;
            if (applies) {
                unsigned short *points = shared_points;
                int listed_count = shared_point_count;
                if (tuple_index & 0x2000) tuple_data = ttf__packed_points(tuple_data, memory, point_count - 1, &points, &listed_count);
                _Bool is_all_points = listed_count == 0;
                int delta_count = is_all_points ? point_count : listed_count;
                _Bool deltas_fit = delta_count <= point_count;
                if (deltas_fit && memory->ok) {
                    tuple_data = ttf__packed_deltas(tuple_data, delta_count, read_deltas);
                    (void)ttf__packed_deltas(tuple_data, delta_count, read_deltas + delta_count);
                    for (int i = 0; i < point_count; i += 1) {
                        tuple_x[i] = 0;
                        tuple_y[i] = 0;
                        touched[i] = is_all_points;
                    }
                    for (int i = 0; i < delta_count; i += 1) {
                        int point = is_all_points ? i : points[i];
                        tuple_x[point] = read_deltas[i];
                        tuple_y[point] = read_deltas[delta_count + i];
                        touched[point] = 1;
                    }
                    for (int i = 0; i < point_count; i += 1) {
                        tuple_result_x[i] = (float)tuple_x[i];
                        tuple_result_y[i] = (float)tuple_y[i];
                    }
                    _Bool needs_interpolation = !is_all_points && contour_count > 0;
                    int contour_start = 0;
                    for (int contour = 0; contour < contour_count && needs_interpolation; contour += 1) {
                        ttf__deltas_interpolate(original_x, tuple_x, touched, tuple_result_x, contour_start, contour_ends[contour]);
                        ttf__deltas_interpolate(original_y, tuple_y, touched, tuple_result_y, contour_start, contour_ends[contour]);
                        contour_start = contour_ends[contour] + 1;
                    }
                    for (int i = 0; i < point_count; i += 1) {
                        delta_x[i] += scalar * tuple_result_x[i];
                        delta_y[i] += scalar * tuple_result_y[i];
                    }
                }
                memory->ok = memory->ok && deltas_fit;
            }
        }
    }
    memory->used = memory_used_before;
}

typedef struct {
    float xx, xy, yx, yy, dx, dy;
} ttf__Transform;

TTF_FUNCTION ttf_Font ttf_font(const unsigned char *data, _Bool *ok) {
    ttf_Font font = { .data = data };
    unsigned table_count = ttf__u16(data + 4);
    unsigned head_offset = 0;
    unsigned maxp_offset = 0;
    unsigned post_offset = 0;
    unsigned os2_offset = 0;
    for (unsigned table = 0; table < table_count; table += 1) {
        const unsigned char *record = data + 12 + table * 16;
        unsigned tag = ttf__u32(record);
        unsigned offset = ttf__u32(record + 8);
        if (tag == 0x676c7966u) font.glyf_offset = offset;
        if (tag == 0x6c6f6361u) font.loca_offset = offset;
        if (tag == 0x67766172u) font.gvar_offset = offset;
        if (tag == 0x68656164u) head_offset = offset;
        if (tag == 0x6d617870u) maxp_offset = offset;
        if (tag == 0x706f7374u) post_offset = offset;
        if (tag == 0x4f532f32u) os2_offset = offset;
    }
    if (post_offset != 0) {
        font.underline_position = ttf__i16(data + post_offset + 8);
        font.underline_thickness = ttf__i16(data + post_offset + 10);
    }
    if (os2_offset != 0) {
        font.strikeout_thickness = ttf__i16(data + os2_offset + 26);
        font.strikeout_position = ttf__i16(data + os2_offset + 28);
    }
    _Bool font_ok = font.glyf_offset != 0 && font.loca_offset != 0 && head_offset != 0 && maxp_offset != 0;
    if (font_ok) {
        font.loca_is_long = ttf__i16(data + head_offset + 50) != 0;
        const unsigned char *maxp = data + maxp_offset;
        font.glyph_count = (int)ttf__u16(maxp + 4);
        font.axis_count = font.gvar_offset != 0 ? (int)ttf__u16(data + font.gvar_offset + 4) : 0;
        _Bool has_limits = ttf__u32(maxp) >= 0x00010000u;
        unsigned long long points = has_limits ? ttf__u16(maxp + 6) : 0xffff;
        unsigned long long composite_points = has_limits ? ttf__u16(maxp + 10) : 0xffff;
        unsigned long long point_capacity = (points > composite_points ? points : composite_points) + TTF__PHANTOM_POINT_COUNT;
        font.outline_point_capacity = (int)point_capacity;
        unsigned long long contours = has_limits ? ttf__u16(maxp + 8) : 0xffff;
        unsigned long long composite_contours = has_limits ? ttf__u16(maxp + 12) : 0xffff;
        unsigned long long contour_capacity = (contours > composite_contours ? contours : composite_contours) + 1;
        font.outline_contour_capacity = (int)contour_capacity;
        unsigned long long outline_size = point_capacity * (sizeof(float) * 2 + 1) + contour_capacity * sizeof(int) + (point_capacity + contour_capacity * 2) * sizeof(ttf_Vertex);
        unsigned long long component_elements = has_limits ? ttf__u16(maxp + 28) : 0xffff;
        unsigned long long level_size = (point_capacity + component_elements) * 64 + 256;
        font.outline_memory_size = outline_size + level_size * TTF__MAX_COMPONENT_DEPTH + 1024;
    }
    *ok = font_ok;
    return font;
}

TTF_FUNCTION ttf_Outline ttf_glyph_outline(const ttf_Font *font, int glyph, const short *normalized_coordinates, void *memory_base, unsigned long long memory_size, _Bool *ok) {
    ttf__Memory memory = { .base = memory_base, .size = memory_size, .ok = 1 };
    ttf__Points points = { .point_capacity = font->outline_point_capacity, .contour_capacity = font->outline_contour_capacity };
    points.x = ttf__memory_take(&memory, (unsigned long long)points.point_capacity * sizeof *points.x);
    points.y = ttf__memory_take(&memory, (unsigned long long)points.point_capacity * sizeof *points.y);
    points.on_curve = ttf__memory_take(&memory, (unsigned long long)points.point_capacity);
    points.contour_ends = ttf__memory_take(&memory, (unsigned long long)points.contour_capacity * sizeof *points.contour_ends);

    enum { GLYPH_HEADER_SIZE = 10 };
    typedef struct {
        int glyph;
        unsigned flags;
        int argument_1;
        int argument_2;
        ttf__Transform matrix;
    } Component;

    typedef struct {
        Component *components;
        int *original_x;
        int *original_y;
        float *delta_x;
        float *delta_y;
        int component_index;
        int component_count;
        unsigned long long memory_used_before;
        ttf__Transform transform;
    } Level;

    enum { GLYPH_VISIT_COUNT_MAX = 1 << 16 };
    Level levels[TTF__MAX_COMPONENT_DEPTH] = {0};
    int level_count = 0;
    ttf__Transform transform = { .xx = 1.f, .yy = 1.f };
    _Bool has_glyph = memory.ok;
    for (int visit_number = 0; has_glyph && visit_number < GLYPH_VISIT_COUNT_MAX; visit_number += 1) {
        const unsigned char *loca = font->data + font->loca_offset;
        unsigned data_end = font->loca_is_long ? ttf__u32(loca + glyph * 4 + 4) : ttf__u16(loca + glyph * 2 + 2) * 2;
        unsigned data_start = font->loca_is_long ? ttf__u32(loca + glyph * 4) : ttf__u16(loca + glyph * 2) * 2;
        _Bool has_outline = data_end > data_start && data_end - data_start >= GLYPH_HEADER_SIZE && glyph < font->glyph_count;
        const unsigned char *data = font->data + font->glyf_offset + data_start;
        memory.ok = memory.ok && level_count < TTF__MAX_COMPONENT_DEPTH;
        int contour_count = has_outline ? ttf__i16(data) : 0;
        unsigned long long memory_used_before = memory.used;

        if (has_outline && memory.ok && contour_count >= 0) {
            const unsigned char *contour_end_data = data + 10;
            int point_count = contour_count > 0 ? (int)ttf__u16(contour_end_data + (contour_count - 1) * 2) + 1 : 0;
            int variation_point_count = point_count + TTF__PHANTOM_POINT_COUNT;
            int *original_x = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *original_x);
            int *original_y = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *original_y);
            float *delta_x = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *delta_x);
            float *delta_y = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *delta_y);
            int *contour_ends = ttf__memory_take(&memory, (unsigned long long)(contour_count + 1) * sizeof *contour_ends);
            int first_point = points.point_count;
            _Bool fits = first_point + point_count <= points.point_capacity && points.contour_count + contour_count <= points.contour_capacity && memory.ok;

            if (fits) {
                for (int contour = 0; contour < contour_count; contour += 1) contour_ends[contour] = (int)ttf__u16(contour_end_data + contour * 2);
                const unsigned char *p = contour_end_data + contour_count * 2;
                p += 2 + ttf__u16(p);

                unsigned char *flags = points.on_curve + first_point;
                for (int run_number = 0, i = 0; run_number < point_count && i < point_count; run_number += 1) {
                    unsigned char flag = p[0];
                    p += 1;
                    int repeat = flag & 0x08 ? p[0] : 0;
                    p += flag & 0x08 ? 1 : 0;
                    for (int r = 0; r <= repeat && i < point_count; r += 1) {
                        flags[i] = flag;
                        i += 1;
                    }
                }
                for (int axis = 0; axis < 2; axis += 1) {
                    int *original = axis == 0 ? original_x : original_y;
                    unsigned char is_short = axis == 0 ? 0x02 : 0x04;
                    unsigned char same_or_positive = axis == 0 ? 0x10 : 0x20;
                    int value = 0;
                    for (int i = 0; i < point_count; i += 1) {
                        unsigned char flag = flags[i];
                        if (flag & is_short) {
                            value += flag & same_or_positive ? p[0] : -p[0];
                            p += 1;
                        } else if (!(flag & same_or_positive)) {
                            value += ttf__i16(p);
                            p += 2;
                        }
                        original[i] = value;
                    }
                }

                ttf__deltas(font, glyph, normalized_coordinates, &memory, variation_point_count, original_x, original_y, contour_ends, contour_count, delta_x, delta_y);

                for (int i = 0; i < point_count; i += 1) {
                    float x = (float)original_x[i] + delta_x[i];
                    float y = (float)original_y[i] + delta_y[i];
                    points.x[first_point + i] = transform.xx * x + transform.yx * y + transform.dx;
                    points.y[first_point + i] = transform.xy * x + transform.yy * y + transform.dy;
                    flags[i] = flags[i] & 0x01;
                }
                for (int contour = 0; contour < contour_count; contour += 1) {
                    points.contour_ends[points.contour_count] = first_point + contour_ends[contour];
                    points.contour_count += 1;
                }
                points.point_count += point_count;
            }
            memory.ok = memory.ok && fits;
        }

        if (has_outline && memory.ok && contour_count < 0) {
            enum {
                ARG_1_AND_2_ARE_WORDS = 0x0001,
                ARGS_ARE_XY_VALUES = 0x0002,
                WE_HAVE_A_SCALE = 0x0008,
                MORE_COMPONENTS = 0x0020,
                WE_HAVE_AN_X_AND_Y_SCALE = 0x0040,
                WE_HAVE_A_TWO_BY_TWO = 0x0080,
            };

            enum { COMPONENT_SIZE_MIN = 6 };
            int component_count_max = (int)((data_end - data_start) / COMPONENT_SIZE_MIN);
            int component_count = 0;
            _Bool more = 1;
            for (const unsigned char *p = data + 10; more && component_count < component_count_max;) {
                unsigned flags = ttf__u16(p);
                _Bool words = !!(flags & ARG_1_AND_2_ARE_WORDS);
                p += 4 + (words ? 4 : 2);
                p += flags & WE_HAVE_A_SCALE ? 2 : flags & WE_HAVE_AN_X_AND_Y_SCALE ? 4 : flags & WE_HAVE_A_TWO_BY_TWO ? 8 : 0;
                component_count += 1;
                more = !!(flags & MORE_COMPONENTS);
            }

            int variation_point_count = component_count + TTF__PHANTOM_POINT_COUNT;
            Component *components = ttf__memory_take(&memory, (unsigned long long)component_count * sizeof *components);
            int *original_x = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *original_x);
            int *original_y = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *original_y);
            float *delta_x = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *delta_x);
            float *delta_y = ttf__memory_take(&memory, (unsigned long long)variation_point_count * sizeof *delta_y);

            if (memory.ok) {
                const unsigned char *p = data + 10;
                for (int c = 0; c < component_count; c += 1) {
                    Component *component = &components[c];
                    component->flags = ttf__u16(p);
                    component->glyph = (int)ttf__u16(p + 2);
                    p += 4;
                    _Bool words = !!(component->flags & ARG_1_AND_2_ARE_WORDS);
                    component->argument_1 = words ? ttf__i16(p) : (signed char)p[0];
                    component->argument_2 = words ? ttf__i16(p + 2) : (signed char)p[1];
                    p += words ? 4 : 2;
                    component->matrix = (ttf__Transform){ .xx = 1.f, .yy = 1.f };
                    if (component->flags & WE_HAVE_A_SCALE) {
                        component->matrix.xx = component->matrix.yy = ttf__f2dot14(p);
                        p += 2;
                    } else if (component->flags & WE_HAVE_AN_X_AND_Y_SCALE) {
                        component->matrix.xx = ttf__f2dot14(p);
                        component->matrix.yy = ttf__f2dot14(p + 2);
                        p += 4;
                    } else if (component->flags & WE_HAVE_A_TWO_BY_TWO) {
                        component->matrix.xx = ttf__f2dot14(p);
                        component->matrix.xy = ttf__f2dot14(p + 2);
                        component->matrix.yx = ttf__f2dot14(p + 4);
                        component->matrix.yy = ttf__f2dot14(p + 6);
                        p += 8;
                    }
                    _Bool offset_is_xy = !!(component->flags & ARGS_ARE_XY_VALUES);
                    original_x[c] = offset_is_xy ? component->argument_1 : 0;
                    original_y[c] = offset_is_xy ? component->argument_2 : 0;
                }

                ttf__deltas(font, glyph, normalized_coordinates, &memory, variation_point_count, original_x, original_y, 0, 0, delta_x, delta_y);

                levels[level_count] = (Level){
                    .components = components,
                    .original_x = original_x,
                    .original_y = original_y,
                    .delta_x = delta_x,
                    .delta_y = delta_y,
                    .component_count = component_count,
                    .memory_used_before = memory_used_before,
                    .transform = transform,
                };
                level_count += 1;
            }
        }

        if (contour_count >= 0) memory.used = memory_used_before;
        while (level_count > 0 && levels[level_count - 1].component_index == levels[level_count - 1].component_count) {
            level_count -= 1;
            memory.used = levels[level_count].memory_used_before;
        }

        has_glyph = level_count > 0 && memory.ok;
        if (has_glyph) {
            Level *level = &levels[level_count - 1];
            int c = level->component_index;
            level->component_index += 1;
            glyph = level->components[c].glyph;

            float offset_x = (float)level->original_x[c] + level->delta_x[c];
            float offset_y = (float)level->original_y[c] + level->delta_y[c];
            ttf__Transform local = level->components[c].matrix;
            ttf__Transform outer = level->transform;
            transform = (ttf__Transform){
                .xx = outer.xx * local.xx + outer.yx * local.xy,
                .xy = outer.xy * local.xx + outer.yy * local.xy,
                .yx = outer.xx * local.yx + outer.yx * local.yy,
                .yy = outer.xy * local.yx + outer.yy * local.yy,
                .dx = outer.xx * offset_x + outer.yx * offset_y + outer.dx,
                .dy = outer.xy * offset_x + outer.yy * offset_y + outer.dy,
            };
        }
    }
    memory.ok = memory.ok && !has_glyph;

    ttf_Outline outline = {0};
    if (memory.ok) {
        unsigned long long vertex_capacity = (unsigned long long)points.point_count + (unsigned long long)points.contour_count * 2;
        outline.vertices = ttf__memory_take(&memory, vertex_capacity * sizeof *outline.vertices);
    }
    int contour_start = 0;
    for (int contour = 0; contour < points.contour_count && memory.ok; contour += 1) {
        ttf_Vertex *vertices = outline.vertices;
        _Bool first_is_on = points.on_curve[contour_start];
        int contour_end = points.contour_ends[contour];
        _Bool last_is_on = points.on_curve[contour_end];
        float start_x = first_is_on ? points.x[contour_start] : last_is_on ? points.x[contour_end] : (points.x[contour_start] + points.x[contour_end]) * 0.5f;
        float start_y = first_is_on ? points.y[contour_start] : last_is_on ? points.y[contour_end] : (points.y[contour_start] + points.y[contour_end]) * 0.5f;
        vertices[outline.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_MOVE, .x = start_x, .y = start_y };
        outline.vertex_count += 1;
        _Bool has_control = 0;
        float control_x = 0;
        float control_y = 0;
        int walk_start = first_is_on ? contour_start + 1 : contour_start;
        int count = contour_end - contour_start + 1;
        int walk_count = first_is_on || last_is_on ? count - 1 : count;
        for (int k = 0; k < walk_count; k += 1) {
            int i = walk_start + k;
            float x = points.x[i];
            float y = points.y[i];
            if (points.on_curve[i]) {
                vertices[outline.vertex_count] = (ttf_Vertex){ .kind = has_control ? ttf_Vertex_Kind_QUADRATIC : ttf_Vertex_Kind_LINE, .x = x, .y = y, .control_x = has_control ? control_x : x, .control_y = has_control ? control_y : y };
                outline.vertex_count += 1;
                has_control = 0;
            } else {
                if (has_control) {
                    float middle_x = (control_x + x) * 0.5f;
                    float middle_y = (control_y + y) * 0.5f;
                    vertices[outline.vertex_count] = (ttf_Vertex){ .kind = ttf_Vertex_Kind_QUADRATIC, .x = middle_x, .y = middle_y, .control_x = control_x, .control_y = control_y };
                    outline.vertex_count += 1;
                }
                control_x = x;
                control_y = y;
                has_control = 1;
            }
        }
        vertices[outline.vertex_count] = (ttf_Vertex){ .kind = has_control ? ttf_Vertex_Kind_QUADRATIC : ttf_Vertex_Kind_LINE, .x = start_x, .y = start_y, .control_x = has_control ? control_x : start_x, .control_y = has_control ? control_y : start_y };
        outline.vertex_count += 1;
        contour_start = contour_end + 1;
    }

    *ok = memory.ok;
    if (!memory.ok) outline = (ttf_Outline){0};
    return outline;
}


#endif // TTF_IMPLEMENTATION
