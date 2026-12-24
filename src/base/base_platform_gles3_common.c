// https://registry.khronos.org/OpenGL/api/GL/glcorearb.h
// https://registry.khronos.org/OpenGL/api/GLES2/gl2ext.h

// GL_VERSION_1_0
typedef unsigned int GLenum;
typedef float GLfloat;
typedef int GLint;
typedef int GLsizei;
typedef unsigned int GLbitfield;
typedef unsigned int GLuint;
typedef unsigned char GLboolean;
#define GL_DEPTH_BUFFER_BIT    0x00000100
#define GL_STENCIL_BUFFER_BIT  0x00000400
#define GL_COLOR_BUFFER_BIT    0x00004000
#define GL_FALSE               0
#define GL_TRUE                1
#define GL_POINTS              0x0000
#define GL_LINES               0x0001
#define GL_TRIANGLES           0x0004
#define GL_TRIANGLE_STRIP      0x0005
#define GL_LESS                0x0201
#define GL_LEQUAL              0x0203
#define GL_GREATER             0x0204
#define GL_GEQUAL              0x0206
#define GL_ONE                 1
#define GL_SRC_ALPHA           0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_FRONT               0x0404
#define GL_BACK                0x0405
#define GL_INVALID_ENUM        0x0500
#define GL_INVALID_OPERATION   0x0502
#define GL_CULL_FACE           0x0B44
#define GL_DEPTH_TEST          0x0B71
#define GL_BLEND               0x0BE2
#define GL_SCISSOR_TEST        0x0C11
#define GL_UNPACK_ROW_LENGTH   0x0CF2
#define GL_UNPACK_ALIGNMENT    0x0CF5
#define GL_TEXTURE_2D          0x0DE1
#define GL_UNSIGNED_BYTE       0x1401
#define GL_UNSIGNED_SHORT      0x1403
#define GL_UNSIGNED_INT        0x1405
#define GL_FLOAT               0x1406
#define GL_RED                 0x1903
#define GL_RGBA                0x1908
#define GL_NEAREST             0x2600
#define GL_LINEAR              0x2601
#define GL_LINEAR_MIPMAP_LINEAR 0x2703
#define GL_TEXTURE_MAG_FILTER  0x2800
#define GL_TEXTURE_MIN_FILTER  0x2801
#define GL_TEXTURE_WRAP_S      0x2802
#define GL_TEXTURE_WRAP_T      0x2803
#define GL_REPEAT              0x2901
typedef void (*PFNGLBLENDFUNCPROC)(GLenum sfactor, GLenum dfactor);
typedef void (*PFNGLCLEARPROC) (GLbitfield mask);
typedef void (*PFNGLCLEARCOLORPROC) (GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
typedef void (*PFNGLCULLFACEPROC)(GLenum mode);
typedef void (*PFNGLDEPTHFUNCPROC)(GLenum func);
typedef void (*PFNGLDEPTHMASKPROC)(GLboolean flag);
typedef void (*PFNGLDISABLEPROC)(GLenum cap);
typedef void (*PFNGLENABLEPROC)(GLenum cap);
typedef void (*PFNGLGETINTEGERVPROC)(GLenum pname, GLint *data);
typedef void (*PFNGLPIXELSTOREIPROC)(GLenum pname, GLint param);
typedef void (*PFNGLREADPIXELSPROC)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels);
typedef void (*PFNGLSCISSORPROC)(GLint x, GLint y, GLsizei width, GLsizei height);
typedef void (*PFNGLTEXIMAGE2DPROC)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels);
typedef void (*PFNGLTEXPARAMETERIPROC)(GLenum target, GLenum pname, GLint param);
typedef void (*PFNGLVIEWPORTPROC)(GLint x, GLint y, GLsizei width, GLsizei height);

// GL_VERSION_1_1
#define GL_RGBA8 0x8058
typedef void (*PFNGLBINDTEXTUREPROC)(GLenum target, GLuint texture);
typedef void (*PFNGLDELETETEXTURESPROC)(GLsizei n, const GLuint *textures);
typedef void (*PFNGLGENTEXTURESPROC)(GLsizei n, GLuint *textures);
typedef void (*PFNGLTEXSUBIMAGE2DPROC)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels);

// GL_VERSION_1_2
#define GL_CLAMP_TO_EDGE 0x812F

// GL_VERSION_1_3
#define GL_TEXTURE0 0x84C0
typedef void (*PFNGLACTIVETEXTUREPROC)(GLenum texture);

// GL_VERSION_1_4
#define GL_MIRRORED_REPEAT 0x8370

// GL_VERSION_1_5
#if BASE_OS == BASE_OS_WASM
    typedef i32 GLsizeiptr;
    typedef i32 GLintptr;
#else
    typedef i64 GLsizeiptr;
    typedef i64 GLintptr;
#endif
_Static_assert(sizeof(GLsizeiptr) == sizeof(size_t) && sizeof(GLintptr) == sizeof(size_t), "GL pointer-sized integers match the target");
#define GL_ARRAY_BUFFER         0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STREAM_DRAW          0x88E0
#define GL_STATIC_DRAW          0x88E4
#define GL_DYNAMIC_DRAW         0x88E8
typedef void (*PFNGLBINDBUFFERPROC)(GLenum target, GLuint buffer);
typedef void (*PFNGLBUFFERDATAPROC)(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
typedef void (*PFNGLDELETEBUFFERSPROC)(GLsizei n, const GLuint *buffers);
typedef void (*PFNGLGENBUFFERSPROC)(GLsizei n, GLuint *buffers);

// GL_VERSION_2_0
typedef char GLchar;
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER   0x8B31
#define GL_COMPILE_STATUS  0x8B81
#define GL_LINK_STATUS     0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84
typedef void   (*PFNGLATTACHSHADERPROC)(GLuint program, GLuint shader);
typedef void   (*PFNGLCOMPILESHADERPROC)(GLuint shader);
typedef GLuint (*PFNGLCREATEPROGRAMPROC)(void);
typedef GLuint (*PFNGLCREATESHADERPROC)(GLenum type);
typedef void   (*PFNGLDELETEPROGRAMPROC)(GLuint program);
typedef void   (*PFNGLDELETESHADERPROC)(GLuint shader);
typedef void   (*PFNGLDISABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void   (*PFNGLENABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void   (*PFNGLGETPROGRAMINFOLOGPROC)(GLuint program, GLsizei buffer_size, GLsizei *length, GLchar *info_log);
typedef void   (*PFNGLGETPROGRAMIVPROC)(GLuint program, GLenum pname, GLint *params);
typedef void   (*PFNGLGETSHADERINFOLOGPROC)(GLuint shader, GLsizei buffer_size, GLsizei *length, GLchar *info_log);
typedef void   (*PFNGLGETSHADERIVPROC)(GLuint shader, GLenum pname, GLint *params);
typedef GLint  (*PFNGLGETUNIFORMLOCATIONPROC)(GLuint program, const GLchar *name);
typedef void   (*PFNGLLINKPROGRAMPROC)(GLuint program);
typedef void   (*PFNGLSHADERSOURCEPROC)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length);
typedef void   (*PFNGLUNIFORM1IPROC)(GLint location, GLint v0);
typedef void   (*PFNGLUNIFORM2FPROC)(GLint location, GLfloat v0, GLfloat v1);
typedef void   (*PFNGLUSEPROGRAMPROC)(GLuint program);
typedef void   (*PFNGLVERTEXATTRIBPOINTERPROC)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer);

// GLES2/gl2ext.h
#define GL_FRAMEBUFFER_SRGB_EXT         0x8DB9
#define GL_DEBUG_OUTPUT_SYNCHRONOUS_KHR 0x8242
#define GL_DEBUG_OUTPUT_KHR             0x92E0
typedef void (*GLDEBUGPROCKHR)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *user_parameter);
typedef void (*PFNGLDEBUGMESSAGECALLBACKKHRPROC)(GLDEBUGPROCKHR callback, const void *user_parameter);

// GL_VERSION_3_0
#define GL_HALF_FLOAT               0x140B
#define GL_DEPTH_STENCIL_ATTACHMENT 0x821A
#define GL_R8                       0x8229
#define GL_RGBA16F                  0x881A
#define GL_RG16UI                   0x823A
#define GL_RG_INTEGER               0x8228
#define GL_DEPTH24_STENCIL8         0x88F0
#define GL_FRAMEBUFFER_COMPLETE     0x8CD5
#define GL_COLOR_ATTACHMENT0        0x8CE0
#define GL_FRAMEBUFFER              0x8D40
#define GL_RENDERBUFFER             0x8D41
typedef void   (*PFNGLBINDBUFFERRANGEPROC)(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size);
typedef void   (*PFNGLBINDFRAMEBUFFERPROC)(GLenum target, GLuint framebuffer);
typedef void   (*PFNGLBINDRENDERBUFFERPROC)(GLenum target, GLuint renderbuffer);
typedef void   (*PFNGLBINDVERTEXARRAYPROC)(GLuint array);
typedef GLenum (*PFNGLCHECKFRAMEBUFFERSTATUSPROC)(GLenum target);
typedef void   (*PFNGLDELETEFRAMEBUFFERSPROC)(GLsizei n, const GLuint *framebuffers);
typedef void   (*PFNGLDELETERENDERBUFFERSPROC)(GLsizei n, const GLuint *renderbuffers);
typedef void   (*PFNGLFRAMEBUFFERRENDERBUFFERPROC)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
typedef void   (*PFNGLFRAMEBUFFERTEXTURE2DPROC)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
typedef void   (*PFNGLGENERATEMIPMAPPROC)(GLenum target);
typedef void   (*PFNGLGENFRAMEBUFFERSPROC)(GLsizei n, GLuint *framebuffers);
typedef void   (*PFNGLGENRENDERBUFFERSPROC)(GLsizei n, GLuint *renderbuffers);
typedef void   (*PFNGLGENVERTEXARRAYSPROC)(GLsizei n, GLuint *arrays);
typedef void   (*PFNGLRENDERBUFFERSTORAGEPROC)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height);
typedef void   (*PFNGLVERTEXATTRIBIPOINTERPROC)(GLuint index, GLint size, GLenum type, GLsizei stride, const void *pointer);
typedef void   (*PFNGLBLITFRAMEBUFFERPROC)(GLint source_x0, GLint source_y0, GLint source_x1, GLint source_y1, GLint destination_x0, GLint destination_y0, GLint destination_x1, GLint destination_y1, GLbitfield mask, GLenum filter);
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9

// GL_VERSION_3_1
#define GL_UNIFORM_BUFFER                  0x8A11
#define GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT 0x8A34
#define GL_UNIFORM_BLOCK_DATA_SIZE         0x8A40
#define GL_INVALID_INDEX                   0xFFFFFFFFu
typedef void   (*PFNGLDRAWARRAYSINSTANCEDPROC)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount);
typedef void   (*PFNGLDRAWELEMENTSINSTANCEDPROC)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount);
typedef void   (*PFNGLGETACTIVEUNIFORMBLOCKIVPROC)(GLuint program, GLuint uniform_block_index, GLenum pname, GLint *params);
typedef GLuint (*PFNGLGETUNIFORMBLOCKINDEXPROC)(GLuint program, const GLchar *uniform_block_name);
typedef void   (*PFNGLUNIFORMBLOCKBINDINGPROC)(GLuint program, GLuint uniform_block_index, GLuint uniform_block_binding);

// GL_VERSION_3_3
typedef void (*PFNGLVERTEXATTRIBDIVISORPROC)(GLuint index, GLuint divisor);

// X(type, name)
#define GLES3_FUNCTIONS \
    /* GL_VERSION_1_0 */ \
    X(PFNGLBLENDFUNCPROC, glBlendFunc) \
    X(PFNGLCLEARPROC, glClear) \
    X(PFNGLCLEARCOLORPROC, glClearColor) \
    X(PFNGLCULLFACEPROC, glCullFace) \
    X(PFNGLDEPTHFUNCPROC, glDepthFunc) \
    X(PFNGLDEPTHMASKPROC, glDepthMask) \
    X(PFNGLDISABLEPROC, glDisable) \
    X(PFNGLENABLEPROC, glEnable) \
    X(PFNGLGETINTEGERVPROC, glGetIntegerv) \
    X(PFNGLPIXELSTOREIPROC, glPixelStorei) \
    X(PFNGLREADPIXELSPROC, glReadPixels) \
    X(PFNGLSCISSORPROC, glScissor) \
    X(PFNGLTEXIMAGE2DPROC, glTexImage2D) \
    X(PFNGLTEXPARAMETERIPROC, glTexParameteri) \
    X(PFNGLVIEWPORTPROC, glViewport) \
    /* GL_VERSION_1_1 */ \
    X(PFNGLBINDTEXTUREPROC, glBindTexture) \
    X(PFNGLDELETETEXTURESPROC, glDeleteTextures) \
    X(PFNGLGENTEXTURESPROC, glGenTextures) \
    X(PFNGLTEXSUBIMAGE2DPROC, glTexSubImage2D) \
    /* GL_VERSION_1_3 */ \
    X(PFNGLACTIVETEXTUREPROC, glActiveTexture) \
    /* GL_VERSION_1_5 */ \
    X(PFNGLBINDBUFFERPROC, glBindBuffer) \
    X(PFNGLBUFFERDATAPROC, glBufferData) \
    X(PFNGLDELETEBUFFERSPROC, glDeleteBuffers) \
    X(PFNGLGENBUFFERSPROC, glGenBuffers) \
    /* GL_VERSION_2_0 */ \
    X(PFNGLATTACHSHADERPROC, glAttachShader) \
    X(PFNGLCOMPILESHADERPROC, glCompileShader) \
    X(PFNGLCREATEPROGRAMPROC, glCreateProgram) \
    X(PFNGLCREATESHADERPROC, glCreateShader) \
    X(PFNGLDELETEPROGRAMPROC, glDeleteProgram) \
    X(PFNGLDELETESHADERPROC, glDeleteShader) \
    X(PFNGLDISABLEVERTEXATTRIBARRAYPROC, glDisableVertexAttribArray) \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray) \
    X(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog) \
    X(PFNGLGETPROGRAMIVPROC, glGetProgramiv) \
    X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog) \
    X(PFNGLGETSHADERIVPROC, glGetShaderiv) \
    X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation) \
    X(PFNGLLINKPROGRAMPROC, glLinkProgram) \
    X(PFNGLSHADERSOURCEPROC, glShaderSource) \
    X(PFNGLUNIFORM1IPROC, glUniform1i) \
    X(PFNGLUNIFORM2FPROC, glUniform2f) \
    X(PFNGLUSEPROGRAMPROC, glUseProgram) \
    X(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer) \
    /* GLES2/gl2ext.h */ \
    X(PFNGLDEBUGMESSAGECALLBACKKHRPROC, glDebugMessageCallbackKHR) \
    /* GL_VERSION_3_0 */ \
    X(PFNGLBINDBUFFERRANGEPROC, glBindBufferRange) \
    X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer) \
    X(PFNGLBLITFRAMEBUFFERPROC, glBlitFramebuffer) \
    X(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer) \
    X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray) \
    X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus) \
    X(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers) \
    X(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers) \
    X(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer) \
    X(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D) \
    X(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap) \
    X(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers) \
    X(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers) \
    X(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays) \
    X(PFNGLRENDERBUFFERSTORAGEPROC, glRenderbufferStorage) \
    X(PFNGLVERTEXATTRIBIPOINTERPROC, glVertexAttribIPointer) \
    /* GL_VERSION_3_1 */ \
    X(PFNGLDRAWARRAYSINSTANCEDPROC, glDrawArraysInstanced) \
    X(PFNGLDRAWELEMENTSINSTANCEDPROC, glDrawElementsInstanced) \
    X(PFNGLGETACTIVEUNIFORMBLOCKIVPROC, glGetActiveUniformBlockiv) \
    X(PFNGLGETUNIFORMBLOCKINDEXPROC, glGetUniformBlockIndex) \
    X(PFNGLUNIFORMBLOCKBINDINGPROC, glUniformBlockBinding) \
    /* GL_VERSION_3_3 */ \
    X(PFNGLVERTEXATTRIBDIVISORPROC, glVertexAttribDivisor) \

#if defined(BASE_PLATFORM_WASM)
    #define X(type, name) __typeof__(*(type)0) name;
#else
    #define X(type, name) static type name;
#endif
GLES3_FUNCTIONS
#undef X

typedef struct {
    u32 slot;
    bool was_found;
} GPU_Cache_Lookup;

typedef struct {
    GLuint program;
    GLuint arguments_block_index;
    bool uses_default_vertex_shader;
    GLint arguments_block_size;
    u8 unsigned_integer_texture_slots;
} GLES3_Shader;

typedef struct {
    u64 content_hash;
    bool is_streamed;
    u64 stream_frame;
    u64 stream_vertices_offset;
    u64 stream_indices_offset;
    u64 byte_size;
    GLuint vertex_buffer;
    GLuint index_buffer;
    u32 vertex_count;
    u32 index_count;
    u32 vertex_stride;
    GPU_Index_Format index_format;
    GPU_Vertex_Format vertex_attributes[GPU_MAX_VERTEX_ATTRIBUTES];
} GLES3_Mesh;

typedef struct {
    GLuint texture;
    GLuint framebuffer;
    GLuint depth_buffer;
    u32 width;
    u32 height;
    GPU_Texture_Format format;
    GPU_Texture_Flags flags;
    u64 byte_size;
    u64 pixels_version;
    u64 last_requested_frame;
} GLES3_Texture;

typedef struct {
    u8 *data;
    u64 size;
    u64 capacity;
    GLuint buffer;
    GLenum target;
} GLES3_Stream;

typedef enum {
    GLES3_Stream_Kind_VERTEX,
    GLES3_Stream_Kind_INDEX,
    GLES3_Stream_Kind_UNIFORM,

    GLES3_Stream_Kind_COUNT,
} GLES3_Stream_Kind;

typedef enum {
    GLES3_Command_Kind_CLEAR,
    GLES3_Command_Kind_DRAW,
    GLES3_Command_Kind_COPY,
    GLES3_Command_Kind_READ,
} GLES3_Command_Kind;

typedef struct {
    GLES3_Command_Kind kind;
    bool has_target;
    u32 target_slot;
    u32 clear_color;
    u32 copy_destination_slot;
    void *read_destination;

    GPU_Draw draw;
    u32 shader_slot;
    bool has_mesh;
    u32 mesh_slot;
    u32 texture_slots[GPU_MAX_TEXTURES_PER_DRAW];
    u64 uniforms_offset;
    u64 arguments_offset;
    u64 instances_offset;
    u32 instance_stride;
} GLES3_Command;

typedef struct {
    calc_M4 transform;
    calc_V4 rectangle;
    calc_V2 target_size;
    f32 target_y_direction;
    u32 padding;
} GLES3_Draw_Uniforms;
_Static_assert(sizeof(GLES3_Draw_Uniforms) == 96, "matches the std140 layout of gpu_draw_uniforms");

typedef enum {
    GLES3_Uniform_Binding_DRAW = 0,
    GLES3_Uniform_Binding_ARGUMENTS = 1,
} GLES3_Uniform_Binding;

typedef struct {
    bool is_ready;
    u64 frame_index;
    u64 uniform_offset_alignment;
    GLuint vertex_array;
    u32 enabled_vertex_attributes;
    u64 memory_limit_in_bytes;
    u64 cached_bytes;

    GPU_Cache shader_cache;
    GLES3_Shader *shaders;
    GPU_Cache mesh_cache;
    GLES3_Mesh *meshes;
    GPU_Cache texture_cache;
    GLES3_Texture *textures;

    GLES3_Command *commands;
    u64 command_count;
    u64 command_capacity;

    GLES3_Stream streams[GLES3_Stream_Kind_COUNT];
    GLuint placeholder_textures[2];

    GPU_Frame_Stats stats;
    u64 presented_frame_hash;
    u32 presented_frame_count;
    bool has_read_this_frame;
} GLES3_GPU;

static bool gles3__context_is_lost(void);
static GLES3_GPU *gles3__gpu_from_platform(Platform *platform);

static void gles3__command_push(Platform *platform, const GLES3_Command *command) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    gpu->commands = arena_array_reserve(platform->frame_arena, gpu->commands, gpu->command_count, &gpu->command_capacity, gpu->command_count + 1);
    gpu->commands[gpu->command_count] = *command;
    gpu->command_count += 1;
}

static void gpu_clear(Platform *platform, GPU_Texture_Id target, u32 color) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    bool target_ok = true;
    u32 target_slot = 0;
    bool has_target = target != 0;
    if (has_target) {
        target_slot = gpu__slot_from_id(&gpu->texture_cache, target, &target_ok);
        target_ok = target_ok && !!(gpu->textures[target_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    }

    if (target_ok) {
        if (has_target) gpu__cache_mark_used(&gpu->texture_cache, target_slot, gpu->frame_index);

        GLES3_Command command = {
            .kind = GLES3_Command_Kind_CLEAR,
            .has_target = has_target,
            .target_slot = target_slot,
            .clear_color = color,
        };
        gles3__command_push(platform, &command);
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static void gpu_copy(Platform *platform, GPU_Texture_Id source, GPU_Texture_Id destination, calc_V4 rectangle) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    bool copy_ok = true;
    u32 source_slot = 0;
    bool has_source = source != 0;
    if (has_source) {
        source_slot = gpu__slot_from_id(&gpu->texture_cache, source, &copy_ok);
        copy_ok = copy_ok && !!(gpu->textures[source_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    }
    bool destination_ok = false;
    u32 destination_slot = gpu__slot_from_id(&gpu->texture_cache, destination, &destination_ok);
    copy_ok = copy_ok && destination_ok && !!(gpu->textures[destination_slot].flags & GPU_Texture_Flag_RENDER_TARGET);

    if (copy_ok) {
        if (has_source) gpu__cache_mark_used(&gpu->texture_cache, source_slot, gpu->frame_index);
        gpu__cache_mark_used(&gpu->texture_cache, destination_slot, gpu->frame_index);
        GLES3_Command command = {
            .kind = GLES3_Command_Kind_COPY,
            .has_target = has_source,
            .target_slot = source_slot,
            .copy_destination_slot = destination_slot,
            .draw = { .rectangle = rectangle },
        };
        gles3__command_push(platform, &command);
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static void gpu_read_pixels_rgba8_at_frame_end(Platform *platform, GPU_Texture_Id source, calc_V4 rectangle, void *rows_top_first) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    bool source_ok = false;
    u32 source_slot = gpu__slot_from_id(&gpu->texture_cache, source, &source_ok);
    source_ok = source_ok && !!(gpu->textures[source_slot].flags & GPU_Texture_Flag_RENDER_TARGET);
    source_ok = source_ok && gpu->textures[source_slot].format == GPU_Texture_Format_RGBA8;

    if (source_ok) {
        gpu__cache_mark_used(&gpu->texture_cache, source_slot, gpu->frame_index);
        GLES3_Command command = {
            .kind = GLES3_Command_Kind_READ,
            .has_target = true,
            .target_slot = source_slot,
            .read_destination = rows_top_first,
            .draw = { .rectangle = rectangle },
        };
        gles3__command_push(platform, &command);
        gpu->has_read_this_frame = true;
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static u64 gles3__stream_push(Arena *frame_arena, GLES3_Stream *stream, const void *data, u64 size, u64 alignment) {
    u64 offset = (stream->size + alignment - 1) / alignment * alignment;
    u64 new_size = offset + size;
    stream->data = arena_array_reserve(frame_arena, stream->data, stream->size, &stream->capacity, new_size);
    memset(&stream->data[stream->size], 0, size_t_from_u64(offset - stream->size));
    memcpy(&stream->data[offset], data, size_t_from_u64(size));
    stream->size = new_size;
    return offset;
}

static void gpu_draw(Platform *platform, const GPU_Draw *draw) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    bool shader_ok = true;
    u32 shader_slot = gpu__slot_from_id(&gpu->shader_cache, draw->shader, &shader_ok);

    bool mesh_ok = true;
    u32 mesh_slot = 0;
    bool has_mesh = draw->mesh != 0;
    if (has_mesh) {
        mesh_slot = gpu__slot_from_id(&gpu->mesh_cache, draw->mesh, &mesh_ok);
        const GLES3_Mesh *mesh = &gpu->meshes[mesh_slot];
        bool stream_is_current = !mesh->is_streamed || mesh->stream_frame == gpu->frame_index;
        mesh_ok = mesh_ok && stream_is_current;
    }

    bool textures_ok = true;
    u32 texture_slots[GPU_MAX_TEXTURES_PER_DRAW] = {0};
    for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) {
        if (draw->textures[i] != 0) {
            bool texture_ok = true;
            texture_slots[i] = gpu__slot_from_id(&gpu->texture_cache, draw->textures[i], &texture_ok);
            textures_ok = textures_ok && texture_ok;
        }
    }

    bool target_ok = true;
    u32 target_slot = 0;
    bool has_target = draw->target != 0;
    calc_V2 target_size = platform->frame.window_size;
    if (has_target) {
        target_slot = gpu__slot_from_id(&gpu->texture_cache, draw->target, &target_ok);
        const GLES3_Texture *target = &gpu->textures[target_slot];
        target_ok = target_ok && !!(target->flags & GPU_Texture_Flag_RENDER_TARGET);
        target_size = (calc_V2){ .x = (f32)target->width, .y = (f32)target->height };
    }

    u32 instance_stride = 0;
    for (u32 i = 0; i < GPU_MAX_INSTANCE_ATTRIBUTES; i += 1) instance_stride += gpu_vertex_format_size[draw->instance_attributes[i]];
    bool instances_ok = draw->instances.size == 0 || instance_stride > 0;

    bool shader_was_linked = gpu->shaders[shader_slot].program != 0;
    bool draw_ok = shader_ok && shader_was_linked && mesh_ok && textures_ok && target_ok && instances_ok;
    if (draw_ok) {
        const GLES3_Shader *shader = &gpu->shaders[shader_slot];
        bool shader_has_arguments = shader->arguments_block_index != GL_INVALID_INDEX;
        
        // NOTE(felix): GL_UNIFORM_BLOCK_DATA_SIZE may or may not include the padding after a trailing scalar depending on the driver. gpu_arguments always sends whole vec4s.
        enum { STD140_VEC4_SIZE = 16 };
        u64 arguments_block_size = shader_has_arguments ? (u64)shader->arguments_block_size : 0;
        u64 expected_arguments_size = (arguments_block_size + STD140_VEC4_SIZE - 1) / STD140_VEC4_SIZE * STD140_VEC4_SIZE;
        assert(draw->arguments.size == expected_arguments_size);

        for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) assert(draw->textures[i] == 0 || draw->textures[i] != draw->target);

        assert(!draw->depth_write || draw->depth_test != GPU_Depth_Test_NONE);
        bool target_has_depth_buffer = !has_target || !!(gpu->textures[target_slot].flags & GPU_Texture_Flag_DEPTH_BUFFER);
        assert(draw->depth_test == GPU_Depth_Test_NONE || target_has_depth_buffer);

        assert(has_mesh || draw->topology == GPU_Topology_TRIANGLES);
        assert(!has_mesh || !shader->uses_default_vertex_shader);

        bool has_instances = draw->instances.size > 0;
        assert(has_instances || instance_stride == 0);
        assert(!has_instances || draw->instances.size % instance_stride == 0);
        assert(!has_instances || draw->instance_count <= draw->instances.size / instance_stride);

        f32 y_direction = has_target ? 1.f : -1.f;
        calc_M4 clip_from_pixels = {0};
        clip_from_pixels.columns[0] = (calc_V4){ .x = 2.f / target_size.x, .y = 0, .z = 0, .w = 0 };
        clip_from_pixels.columns[1] = (calc_V4){ .x = 0, .y = y_direction * 2.f / target_size.y, .z = 0, .w = 0 };
        clip_from_pixels.columns[2] = (calc_V4){ .x = 0, .y = 0, .z = 1, .w = 0 };
        clip_from_pixels.columns[3] = (calc_V4){ .x = -1, .y = -y_direction, .z = 0, .w = 1 };
        bool transform_is_zero = memcmp(&draw->transform, &(calc_M4){0}, sizeof draw->transform) == 0;
        calc_M4 transform = transform_is_zero ? clip_from_pixels : calc_m4_mul_m4_column_major(clip_from_pixels, draw->transform);

        GLES3_Draw_Uniforms uniforms = {
            .transform = transform,
            .rectangle = draw->rectangle,
            .target_size = target_size,
            .target_y_direction = y_direction,
        };

        GLES3_Command command = {
            .kind = GLES3_Command_Kind_DRAW,
            .has_target = has_target,
            .target_slot = target_slot,
            .draw = *draw,
            .shader_slot = shader_slot,
            .has_mesh = has_mesh,
            .mesh_slot = mesh_slot,
            .instance_stride = instance_stride,
        };
        memcpy(command.texture_slots, texture_slots, sizeof texture_slots);
        bool derives_bounds = memcmp(&draw->bounds, &(calc_V4){0}, sizeof draw->bounds) == 0 && shader->uses_default_vertex_shader && transform_is_zero;
        if (derives_bounds) command.draw.bounds = draw->rectangle;
        command.draw.arguments.data = 0;
        command.draw.instances.data = 0;

        command.uniforms_offset = gles3__stream_push(platform->frame_arena, &gpu->streams[GLES3_Stream_Kind_UNIFORM], &uniforms, sizeof uniforms, gpu->uniform_offset_alignment);
        if (draw->arguments.size > 0) {
            command.arguments_offset = gles3__stream_push(platform->frame_arena, &gpu->streams[GLES3_Stream_Kind_UNIFORM], draw->arguments.data, draw->arguments.size, gpu->uniform_offset_alignment);
        }
        if (draw->instances.size > 0) {
            command.instances_offset = gles3__stream_push(platform->frame_arena, &gpu->streams[GLES3_Stream_Kind_VERTEX], draw->instances.data, draw->instances.size, 16);
        }
        gles3__command_push(platform, &command);

        gpu__cache_mark_used(&gpu->shader_cache, shader_slot, gpu->frame_index);
        if (has_mesh) gpu__cache_mark_used(&gpu->mesh_cache, mesh_slot, gpu->frame_index);
        if (has_target) gpu__cache_mark_used(&gpu->texture_cache, target_slot, gpu->frame_index);
        for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) {
            if (draw->textures[i] != 0) gpu__cache_mark_used(&gpu->texture_cache, texture_slots[i], gpu->frame_index);
        }
    } else {
        gpu->stats.failed_draws += 1;
    }
}

static void gles3__texture_delete(GLES3_GPU *gpu, GLES3_Texture *texture) {
    if (texture->framebuffer != 0) glDeleteFramebuffers(1, &texture->framebuffer);
    if (texture->depth_buffer != 0) glDeleteRenderbuffers(1, &texture->depth_buffer);
    if (texture->texture != 0) glDeleteTextures(1, &texture->texture);
    gpu->cached_bytes -= texture->byte_size;
    *texture = (GLES3_Texture){0};
}

static void gles3__evict_oldest(GLES3_GPU *gpu, GPU_Cache *cache) {
    u32 slot = gpu__cache_oldest_evictable_slot(cache);
    bool can_evict = slot != 0 && cache->entries[slot].last_used_frame != gpu->frame_index;
    if (!can_evict) panic("every cached GPU resource is a render target or was used this frame, so none can be evicted; raise GPU_MAX_*_EXPONENT or gpu.memory_limit_in_bytes");

    if (cache == &gpu->shader_cache) {
        glDeleteProgram(gpu->shaders[slot].program);
        gpu->shaders[slot] = (GLES3_Shader){0};
    } else if (cache == &gpu->mesh_cache) {
        GLES3_Mesh *mesh = &gpu->meshes[slot];
        if (mesh->vertex_buffer != 0) glDeleteBuffers(1, &mesh->vertex_buffer);
        if (mesh->index_buffer != 0) glDeleteBuffers(1, &mesh->index_buffer);
        gpu->cached_bytes -= mesh->byte_size;
        *mesh = (GLES3_Mesh){0};
    } else {
        gles3__texture_delete(gpu, &gpu->textures[slot]);
    }

    gpu__cache_remove(cache, slot);
    gpu->stats.evictions += 1;
}

static void gles3__make_bytes_available(GLES3_GPU *gpu, u64 byte_count) {
    while (gpu->cached_bytes + byte_count > gpu->memory_limit_in_bytes) {
        u32 oldest_mesh = gpu__cache_oldest_evictable_slot(&gpu->mesh_cache);
        u32 oldest_texture = gpu__cache_oldest_evictable_slot(&gpu->texture_cache);
        u64 mesh_frame = oldest_mesh != 0 ? gpu->mesh_cache.entries[oldest_mesh].last_used_frame : ~0ull;
        u64 texture_frame = oldest_texture != 0 ? gpu->texture_cache.entries[oldest_texture].last_used_frame : ~0ull;
        gles3__evict_oldest(gpu, mesh_frame <= texture_frame ? &gpu->mesh_cache : &gpu->texture_cache);
    }
}

static GPU_Cache_Lookup gles3__cache_find_or_insert(GLES3_GPU *gpu, GPU_Cache *cache, u64 key, bool is_keyed_by_content, bool may_insert, bool *ok) {
    GPU_Cache_Lookup lookup = { .slot = gpu__cache_find(cache, key, is_keyed_by_content) };
    lookup.was_found = lookup.slot != 0;

    if (lookup.was_found) gpu__cache_mark_used(cache, lookup.slot, gpu->frame_index);
    else if (may_insert) {
        if (cache->entries[cache->oldest_slot].is_used) gles3__evict_oldest(gpu, cache);
        lookup.slot = gpu__cache_insert(cache, key, is_keyed_by_content, gpu->frame_index);
    }

    *ok = lookup.slot != 0;
    return lookup;
}

static GPU_Mesh_Id gpu_mesh_id(Platform *platform, const GPU_Mesh *mesh) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    u32 vertex_stride = 0;
    for (u32 i = 0; i < GPU_MAX_VERTEX_ATTRIBUTES; i += 1) vertex_stride += gpu_vertex_format_size[mesh->vertex_attributes[i]];
    u32 index_size = gpu_index_format_size[mesh->index_format];

    bool lookup_ok = mesh->vertices.size > 0 && vertex_stride > 0 && (mesh->indices.size == 0 || index_size > 0);

    GPU_Cache_Lookup lookup = {0};
    u64 content_hash = 0;
    if (lookup_ok) {
        content_hash = ds_hash_fnv1a_64(mesh->vertices.data, mesh->vertices.size);
        content_hash = ds_hash_fnv1a_64_update(content_hash, mesh->indices.data, mesh->indices.size);
        content_hash = ds_hash_fnv1a_64_update(content_hash, mesh->vertex_attributes, sizeof mesh->vertex_attributes);
        content_hash = ds_hash_fnv1a_64_update(content_hash, &mesh->index_format, sizeof mesh->index_format);
        lookup = gles3__cache_find_or_insert(gpu, &gpu->mesh_cache, content_hash, true, true, &lookup_ok);
    }

    GPU_Mesh_Id id = 0;
    if (lookup_ok) {
        GLES3_Mesh *gles3_mesh = &gpu->meshes[lookup.slot];
        if (!lookup.was_found) *gles3_mesh = (GLES3_Mesh){0};

        if (lookup.was_found) gpu->stats.cache_hits += 1;
        else gpu->stats.cache_misses += 1;

        bool should_promote = lookup.was_found && gles3_mesh->is_streamed && gles3_mesh->stream_frame != gpu->frame_index;

        if (should_promote) {
            u64 byte_size = mesh->vertices.size + mesh->indices.size;
            gles3__make_bytes_available(gpu, byte_size);
            gles3_mesh->byte_size = byte_size;
            gpu->cached_bytes += byte_size;

            glGenBuffers(1, &gles3_mesh->vertex_buffer);
            glBindBuffer(GL_ARRAY_BUFFER, gles3_mesh->vertex_buffer);
            glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)mesh->vertices.size, mesh->vertices.data, GL_STATIC_DRAW);

            if (mesh->indices.size > 0) {
                glGenBuffers(1, &gles3_mesh->index_buffer);
                glBindVertexArray(gpu->vertex_array);
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gles3_mesh->index_buffer);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)mesh->indices.size, mesh->indices.data, GL_STATIC_DRAW);
            }

            gles3_mesh->is_streamed = false;
            gpu->stats.bytes_uploaded += byte_size;
            gpu->stats.promotions += 1;
        }

        if (!lookup.was_found) {
            gles3_mesh->content_hash = content_hash;
            gles3_mesh->vertex_count = (u32)(mesh->vertices.size / vertex_stride);
            gles3_mesh->index_count = index_size > 0 ? (u32)(mesh->indices.size / index_size) : 0;
            gles3_mesh->vertex_stride = vertex_stride;
            gles3_mesh->index_format = mesh->index_format;
            memcpy(gles3_mesh->vertex_attributes, mesh->vertex_attributes, sizeof mesh->vertex_attributes);
            gles3_mesh->is_streamed = true;
            gles3_mesh->stream_frame = gpu->frame_index;
            gles3_mesh->stream_vertices_offset = gles3__stream_push(platform->frame_arena, &gpu->streams[GLES3_Stream_Kind_VERTEX], mesh->vertices.data, mesh->vertices.size, 16);
            if (mesh->indices.size > 0) {
                gles3_mesh->stream_indices_offset = gles3__stream_push(platform->frame_arena, &gpu->streams[GLES3_Stream_Kind_INDEX], mesh->indices.data, mesh->indices.size, 4);
            }
        }

        id = gpu__id_from_slot(&gpu->mesh_cache, lookup.slot);
    }

    return id;
}

enum { GLES3_MAX_SHADER_STAGE_STRINGS = 5 + GPU_MAX_TEXTURES_PER_DRAW };

typedef struct {
    const GLchar *strings[GLES3_MAX_SHADER_STAGE_STRINGS];
    GLint lengths[GLES3_MAX_SHADER_STAGE_STRINGS];
    GLsizei count;
} GLES3_Shader_Stage_Source;

static void gles3__shader_stage_source_add(GLES3_Shader_Stage_Source *source, String text) {
    assert(source->count < GLES3_MAX_SHADER_STAGE_STRINGS);
    source->strings[source->count] = text.data;
    source->lengths[source->count] = (GLint)text.count;
    source->count += 1;
}

static GPU_Shader_Id gpu_shader_id(Platform *platform, const GPU_Shader *shader, bool *ok) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    bool shader_ok = shader->fragment_source.count > 0;

    GPU_Cache_Lookup lookup = {0};
    if (shader_ok) {
        u64 content_hash = ds_hash_fx_64(&shader->vertex_source.count, sizeof shader->vertex_source.count);
        content_hash = ds_hash_fx_64_update(content_hash, shader->vertex_source.data, shader->vertex_source.count);
        content_hash = ds_hash_fx_64_update(content_hash, shader->fragment_source.data, shader->fragment_source.count);
        content_hash = ds_hash_fx_64_update(content_hash, &shader->unsigned_integer_texture_slots, sizeof shader->unsigned_integer_texture_slots);
        lookup = gles3__cache_find_or_insert(gpu, &gpu->shader_cache, content_hash, true, true, &shader_ok);
    }

    bool should_compile = shader_ok && !lookup.was_found;
    if (shader_ok && !should_compile) gpu->stats.cache_hits += 1;

    if (should_compile) {
        gpu->stats.cache_misses += 1;
        gpu->stats.shader_compiles += 1;

        // TODO(felix): Cache linked programs on disk with glGetProgramBinary and glProgramBinary? (GLES 3.0 core, not in WebGL2). Could speed up time-to-first-frame.

        String prelude = S("#version 300 es\n" STRINGIFY(
            precision highp float;
            precision highp int;
            layout(std140) uniform gpu_draw_uniforms {
                mat4 gpu_transform;
                vec4 gpu_rectangle;
                vec2 gpu_target_size;
                float gpu_target_y_direction;
            };
        ) "\n");
        String float_sampler_declarations[GPU_MAX_TEXTURES_PER_DRAW] = {
            S("uniform sampler2D gpu_texture_0;\n"),
            S("uniform sampler2D gpu_texture_1;\n"),
            S("uniform sampler2D gpu_texture_2;\n"),
            S("uniform sampler2D gpu_texture_3;\n"),
        };
        String unsigned_integer_sampler_declarations[GPU_MAX_TEXTURES_PER_DRAW] = {
            S("uniform highp usampler2D gpu_texture_0;\n"),
            S("uniform highp usampler2D gpu_texture_1;\n"),
            S("uniform highp usampler2D gpu_texture_2;\n"),
            S("uniform highp usampler2D gpu_texture_3;\n"),
        };
        String default_vertex_source = S(STRINGIFY(
            out vec2 gpu_uv;
            void main() {
                vec2 corner = vec2(gl_VertexID & 1, gl_VertexID >> 1);
                gpu_uv = corner;
                gl_Position = gpu_transform * vec4(mix(gpu_rectangle.xy, gpu_rectangle.zw, corner), 0.0, 1.0);
            }
        ) "\n");
        String fragment_output = S("out vec4 gpu_color_out;\n");
        String default_vertex_fragment_input = S("in vec2 gpu_uv;\n");
        String line_reset = S("#line 1\n");
        _Static_assert(GPU_MAX_TEXTURES_PER_DRAW == 4, "the prelude declares gpu_texture_0 to gpu_texture_3");

        bool uses_default_vertex_shader = shader->vertex_source.count == 0;

        enum { STAGE_VERTEX = 0, STAGE_FRAGMENT = 1, STAGE_COUNT = 2 };
        GLES3_Shader_Stage_Source stage_sources[STAGE_COUNT] = {0};

        for (u32 stage = 0; stage < STAGE_COUNT; stage += 1) {
            gles3__shader_stage_source_add(&stage_sources[stage], prelude);
            for (u32 slot = 0; slot < GPU_MAX_TEXTURES_PER_DRAW; slot += 1) {
                bool is_unsigned_integer = !!((shader->unsigned_integer_texture_slots >> slot) & 1);
                gles3__shader_stage_source_add(&stage_sources[stage], is_unsigned_integer ? unsigned_integer_sampler_declarations[slot] : float_sampler_declarations[slot]);
            }
        }
        if (uses_default_vertex_shader) {
            gles3__shader_stage_source_add(&stage_sources[STAGE_VERTEX], default_vertex_source);
        } else {
            gles3__shader_stage_source_add(&stage_sources[STAGE_VERTEX], line_reset);
            gles3__shader_stage_source_add(&stage_sources[STAGE_VERTEX], shader->vertex_source);
        }
        gles3__shader_stage_source_add(&stage_sources[STAGE_FRAGMENT], fragment_output);
        if (uses_default_vertex_shader) gles3__shader_stage_source_add(&stage_sources[STAGE_FRAGMENT], default_vertex_fragment_input);
        gles3__shader_stage_source_add(&stage_sources[STAGE_FRAGMENT], line_reset);
        gles3__shader_stage_source_add(&stage_sources[STAGE_FRAGMENT], shader->fragment_source);

        static const GLenum gl_stage_kind[STAGE_COUNT] = { [STAGE_VERTEX] = GL_VERTEX_SHADER, [STAGE_FRAGMENT] = GL_FRAGMENT_SHADER };
        static const char *stage_name[STAGE_COUNT] = { [STAGE_VERTEX] = "vertex", [STAGE_FRAGMENT] = "fragment" };

        GLuint program = glCreateProgram();
        ensure(program != 0);

        bool compile_ok = true;
        GLuint stage_shaders[STAGE_COUNT] = {0};
        for (u32 stage = 0; stage < STAGE_COUNT; stage += 1) {
            GLuint stage_shader = glCreateShader(gl_stage_kind[stage]);
            ensure(stage_shader != 0);
            glShaderSource(stage_shader, stage_sources[stage].count, stage_sources[stage].strings, stage_sources[stage].lengths);
            glCompileShader(stage_shader);

            GLint status = 0;
            glGetShaderiv(stage_shader, GL_COMPILE_STATUS, &status);
            if (!status) {
                GLint log_length = 0;
                glGetShaderiv(stage_shader, GL_INFO_LOG_LENGTH, &log_length);
                char *log = arena_make(platform->frame_arena, (size_t)MAX(log_length, 1), char);
                glGetShaderInfoLog(stage_shader, MAX(log_length, 1), 0, log);
                log_error("%s shader failed to compile:\n%s", stage_name[stage], log);
                compile_ok = false;
            }

            glAttachShader(program, stage_shader);
            stage_shaders[stage] = stage_shader;
        }

        bool link_ok = false;
        if (compile_ok) {
            glLinkProgram(program);
            GLint status = 0;
            glGetProgramiv(program, GL_LINK_STATUS, &status);
            link_ok = !!status;
            if (!link_ok) {
                GLint log_length = 0;
                glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_length);
                char *log = arena_make(platform->frame_arena, (size_t)MAX(log_length, 1), char);
                glGetProgramInfoLog(program, MAX(log_length, 1), 0, log);
                log_error("shader failed to link:\n%s", log);
            }
        }
        for (u32 stage = 0; stage < STAGE_COUNT; stage += 1) glDeleteShader(stage_shaders[stage]);

        GLES3_Shader *gles3_shader = &gpu->shaders[lookup.slot];
        bool context_is_lost = gles3__context_is_lost();
        if (link_ok && !context_is_lost) {
            *gles3_shader = (GLES3_Shader){ .program = program, .uses_default_vertex_shader = uses_default_vertex_shader, .unsigned_integer_texture_slots = shader->unsigned_integer_texture_slots };

            GLuint draw_block_index = glGetUniformBlockIndex(program, "gpu_draw_uniforms");
            if (draw_block_index != GL_INVALID_INDEX) glUniformBlockBinding(program, draw_block_index, GLES3_Uniform_Binding_DRAW);

            gles3_shader->arguments_block_index = glGetUniformBlockIndex(program, "gpu_arguments");
            if (gles3_shader->arguments_block_index != GL_INVALID_INDEX) {
                glUniformBlockBinding(program, gles3_shader->arguments_block_index, GLES3_Uniform_Binding_ARGUMENTS);
                glGetActiveUniformBlockiv(program, gles3_shader->arguments_block_index, GL_UNIFORM_BLOCK_DATA_SIZE, &gles3_shader->arguments_block_size);
            }

            static const char *sampler_names[GPU_MAX_TEXTURES_PER_DRAW] = { "gpu_texture_0", "gpu_texture_1", "gpu_texture_2", "gpu_texture_3" };
            glUseProgram(program);
            for (GLint unit = 0; unit < GPU_MAX_TEXTURES_PER_DRAW; unit += 1) glUniform1i(glGetUniformLocation(program, sampler_names[unit]), unit);
            context_is_lost = gles3__context_is_lost();
        }
        if (context_is_lost) *gles3_shader = (GLES3_Shader){0};
        else if (!link_ok) {
            glDeleteProgram(program);
            gpu__cache_remove(&gpu->shader_cache, lookup.slot);
            shader_ok = false;
        }
    }

    GPU_Shader_Id id = 0;
    if (shader_ok) {
        id = gpu__id_from_slot(&gpu->shader_cache, lookup.slot);
    }

    *ok = shader_ok;
    return id;
}

static GPU_Texture_Id gpu_texture_id(Platform *platform, const GPU_Texture *texture) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    assert(gpu->is_ready);

    assert(texture->key != 0);
    bool has_pixels = texture->pixels.size > 0;
    bool has_description = texture->width > 0 && texture->height > 0;

    u32 pixels_per_row = texture->pixels_per_row != 0 ? texture->pixels_per_row : texture->width;
    u64 bytes_per_pixel = gpu_texture_bytes_per_pixel[texture->format];
    u64 expected_pixels_size = has_description ? ((u64)(texture->height - 1) * pixels_per_row + texture->width) * bytes_per_pixel : 0;
    bool pixels_ok = !has_pixels || (has_description && texture->pixels.size >= expected_pixels_size);

    bool lookup_ok = pixels_ok;
    bool may_insert = has_description;
    GPU_Cache_Lookup lookup = {0};
    if (lookup_ok) lookup = gles3__cache_find_or_insert(gpu, &gpu->texture_cache, texture->key, false, may_insert, &lookup_ok);

    GPU_Texture_Id id = 0;
    if (lookup_ok) {
        GLES3_Texture *gles3_texture = &gpu->textures[lookup.slot];
        if (!lookup.was_found) *gles3_texture = (GLES3_Texture){0};

        bool description_changed = has_description && (
            gles3_texture->texture == 0 ||
            gles3_texture->width != texture->width ||
            gles3_texture->height != texture->height ||
            gles3_texture->format != texture->format ||
            gles3_texture->flags != texture->flags
        );

        if (lookup.was_found && !description_changed) gpu->stats.cache_hits += 1;
        else gpu->stats.cache_misses += 1;

        static const GLint gl_internal_format[GPU_Texture_Format_COUNT] = {
            [GPU_Texture_Format_RGBA8] = GL_RGBA8,
            [GPU_Texture_Format_R8] = GL_R8,
            [GPU_Texture_Format_RGBA16F] = GL_RGBA16F,
            [GPU_Texture_Format_RG16UI] = GL_RG16UI,
        };
        static const GLenum gl_format[GPU_Texture_Format_COUNT] = {
            [GPU_Texture_Format_RGBA8] = GL_RGBA,
            [GPU_Texture_Format_R8] = GL_RED,
            [GPU_Texture_Format_RGBA16F] = GL_RGBA,
            [GPU_Texture_Format_RG16UI] = GL_RG_INTEGER,
        };
        static const GLenum gl_type[GPU_Texture_Format_COUNT] = {
            [GPU_Texture_Format_RGBA8] = GL_UNSIGNED_BYTE,
            [GPU_Texture_Format_R8] = GL_UNSIGNED_BYTE,
            [GPU_Texture_Format_RGBA16F] = GL_HALF_FLOAT,
            [GPU_Texture_Format_RG16UI] = GL_UNSIGNED_SHORT,
        };
        bool format_is_integer = texture->format == GPU_Texture_Format_RG16UI;
        assert(!format_is_integer || (texture->filter == GPU_Texture_Filter_NEAREST && !(texture->flags & GPU_Texture_Flag_MIPMAPS)));

        if (description_changed) {
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)pixels_per_row);

            gles3__texture_delete(gpu, gles3_texture);

            u64 color_byte_size = (u64)texture->width * texture->height * bytes_per_pixel;
            bool will_have_mipmaps = !!(texture->flags & GPU_Texture_Flag_MIPMAPS);
            bool will_have_depth_buffer = !!(texture->flags & GPU_Texture_Flag_DEPTH_BUFFER);
            u64 byte_size = color_byte_size + (will_have_mipmaps ? color_byte_size / 3 : 0) + (will_have_depth_buffer ? (u64)texture->width * texture->height * 4 : 0);
            gles3__make_bytes_available(gpu, byte_size);
            gles3_texture->byte_size = byte_size;
            gpu->cached_bytes += byte_size;

            gles3_texture->width = texture->width;
            gles3_texture->height = texture->height;
            gles3_texture->format = texture->format;
            gles3_texture->flags = texture->flags;

            glGenTextures(1, &gles3_texture->texture);
            glBindTexture(GL_TEXTURE_2D, gles3_texture->texture);
            const void *initial_pixels = has_pixels ? texture->pixels.data : 0;
            glTexImage2D(GL_TEXTURE_2D, 0, gl_internal_format[texture->format], (GLsizei)texture->width, (GLsizei)texture->height, 0, gl_format[texture->format], gl_type[texture->format], initial_pixels);

            bool is_render_target = !!(texture->flags & GPU_Texture_Flag_RENDER_TARGET);
            gpu->texture_cache.entries[lookup.slot].must_not_be_evicted = is_render_target;
            if (is_render_target) {
                glGenFramebuffers(1, &gles3_texture->framebuffer);
                glBindFramebuffer(GL_FRAMEBUFFER, gles3_texture->framebuffer);
                glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gles3_texture->texture, 0);

                bool has_depth_buffer = !!(texture->flags & GPU_Texture_Flag_DEPTH_BUFFER);
                if (has_depth_buffer) {
                    glGenRenderbuffers(1, &gles3_texture->depth_buffer);
                    glBindRenderbuffer(GL_RENDERBUFFER, gles3_texture->depth_buffer);
                    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, (GLsizei)texture->width, (GLsizei)texture->height);
                    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, gles3_texture->depth_buffer);
                }

                ensure(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE || gles3__context_is_lost());
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
            }

            static const GLint gl_filter[GPU_Texture_Filter_COUNT] = {
                [GPU_Texture_Filter_LINEAR] = GL_LINEAR,
                [GPU_Texture_Filter_NEAREST] = GL_NEAREST,
            };
            static const GLint gl_wrap[GPU_Texture_Wrap_COUNT] = {
                [GPU_Texture_Wrap_CLAMP_TO_EDGE] = GL_CLAMP_TO_EDGE,
                [GPU_Texture_Wrap_REPEAT] = GL_REPEAT,
                [GPU_Texture_Wrap_MIRRORED_REPEAT] = GL_MIRRORED_REPEAT,
            };

            bool has_mipmaps = !!(texture->flags & GPU_Texture_Flag_MIPMAPS);
            GLint minification_filter = has_mipmaps ? GL_LINEAR_MIPMAP_LINEAR : gl_filter[texture->filter];
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minification_filter);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, gl_filter[texture->filter]);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, gl_wrap[texture->wrap]);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, gl_wrap[texture->wrap]);
            if (has_mipmaps) glGenerateMipmap(GL_TEXTURE_2D);

            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
            if (has_pixels) gpu->stats.bytes_uploaded += (u64)texture->width * texture->height * bytes_per_pixel;
        }

        bool pixels_changed = has_pixels && !description_changed && gles3_texture->pixels_version != texture->pixels_version;
        if (pixels_changed) {
            bool was_requested_this_frame = gles3_texture->last_requested_frame == gpu->frame_index;
            assert(!was_requested_this_frame && "draws run at the end of the frame, so earlier draws would show the new pixels");

            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)pixels_per_row);
            glBindTexture(GL_TEXTURE_2D, gles3_texture->texture);
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)texture->width, (GLsizei)texture->height, gl_format[texture->format], gl_type[texture->format], texture->pixels.data);
            bool has_mipmaps = !!(texture->flags & GPU_Texture_Flag_MIPMAPS);
            if (has_mipmaps) glGenerateMipmap(GL_TEXTURE_2D);
            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
            gpu->stats.bytes_uploaded += (u64)texture->width * texture->height * bytes_per_pixel;
        }
        if (has_pixels) gles3_texture->pixels_version = texture->pixels_version;
        gles3_texture->last_requested_frame = gpu->frame_index;

        id = gpu__id_from_slot(&gpu->texture_cache, lookup.slot);
    }

    return id;
}

static void gles3__begin_frame(Platform *platform) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);

    gpu->frame_index += 1;
    gpu->commands = 0;
    gpu->command_count = 0;
    gpu->has_read_this_frame = false;
    gpu->command_capacity = 0;
    for (u32 kind = 0; kind < GLES3_Stream_Kind_COUNT; kind += 1) {
        gpu->streams[kind].data = 0;
        gpu->streams[kind].size = 0;
        gpu->streams[kind].capacity = 0;
    }
    gpu->stats = (GPU_Frame_Stats){0};
}

static void gles3__set_vertex_attribute(GLuint location, GPU_Vertex_Format format, u32 stride, u64 offset, GLuint divisor) {
    static const GLint component_count[GPU_Vertex_Format_COUNT] = {
        [GPU_Vertex_Format_F32X1] = 1,
        [GPU_Vertex_Format_F32X2] = 2,
        [GPU_Vertex_Format_F32X3] = 3,
        [GPU_Vertex_Format_F32X4] = 4,
        [GPU_Vertex_Format_U8X4_NORMALISED] = 4,
        [GPU_Vertex_Format_U32X1] = 1,
        [GPU_Vertex_Format_U32X2] = 2,
        [GPU_Vertex_Format_U32X4] = 4,
    };
    const void *pointer = (const void *)size_t_from_u64(offset);
    switch (format) {
        case GPU_Vertex_Format_F32X1: case GPU_Vertex_Format_F32X2: case GPU_Vertex_Format_F32X3: case GPU_Vertex_Format_F32X4: {
            glVertexAttribPointer(location, component_count[format], GL_FLOAT, GL_FALSE, (GLsizei)stride, pointer);
        } break;
        case GPU_Vertex_Format_U8X4_NORMALISED: {
            glVertexAttribPointer(location, component_count[format], GL_UNSIGNED_BYTE, GL_TRUE, (GLsizei)stride, pointer);
        } break;
        case GPU_Vertex_Format_U32X1: case GPU_Vertex_Format_U32X2: case GPU_Vertex_Format_U32X4: {
            glVertexAttribIPointer(location, component_count[format], GL_UNSIGNED_INT, (GLsizei)stride, pointer);
        } break;
        default: unreachable;
    }
    glVertexAttribDivisor(location, divisor);
}

static bool gles3__end_frame(Platform *platform) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    App_Frame_Info *frame = &platform->frame;

    u64 frame_hash = ds_hash_fx_64(&frame->window_size, sizeof frame->window_size);
    frame_hash = ds_hash_fx_64_update(frame_hash, &platform->clear_color, sizeof platform->clear_color);
    typedef struct {
        u32 kind;
        u32 has_target;
        u32 target_slot;
        u32 clear_color;
        u32 copy_destination_slot;
        u32 shader_slot;
        u32 has_mesh;
        u32 mesh_slot;
        u32 texture_slots[GPU_MAX_TEXTURES_PER_DRAW];
        u32 instance_stride;
        u32 instance_count;
        u32 fixed_state;
        u32 cull_mode;
        calc_V4 clip;
        calc_V4 rectangle;
        calc_V4 bounds;
        u64 uniforms_offset;
        u64 arguments_offset;
        u64 arguments_size;
        u64 mesh_content_hash;
        u64 instances_size;
        u64 texture_pixels_versions[GPU_MAX_TEXTURES_PER_DRAW];
        GPU_Vertex_Format instance_attributes[GPU_MAX_INSTANCE_ATTRIBUTES];
        u8 padding[4];
    } Hashed_Command;
    _Static_assert(sizeof(Hashed_Command) == 200, "no padding, so equal commands hash equally");
    for (u64 command_index = 0; command_index < gpu->command_count; command_index += 1) {
        const GLES3_Command *command = &gpu->commands[command_index];
        const GPU_Draw *draw = &command->draw;
        Hashed_Command hashed = {
            .kind = (u32)command->kind,
            .has_target = command->has_target,
            .target_slot = command->target_slot,
            .clear_color = command->clear_color,
            .copy_destination_slot = command->copy_destination_slot,
            .shader_slot = command->shader_slot,
            .has_mesh = command->has_mesh,
            .mesh_slot = command->mesh_slot,
            .instance_stride = command->instance_stride,
            .instance_count = draw->instance_count,
            .fixed_state = (u32)draw->topology | ((u32)draw->blend_mode << 8) | ((u32)draw->depth_test << 16) | ((u32)draw->depth_write << 24),
            .cull_mode = draw->cull_mode,
            .clip = draw->clip,
            .rectangle = draw->rectangle,
            .bounds = draw->bounds,
            .uniforms_offset = command->uniforms_offset,
            .arguments_offset = command->arguments_offset,
            .arguments_size = draw->arguments.size,
            .mesh_content_hash = command->has_mesh ? gpu->meshes[command->mesh_slot].content_hash : 0,
            .instances_size = draw->instances.size,
        };
        memcpy(hashed.texture_slots, command->texture_slots, sizeof hashed.texture_slots);
        for (u32 i = 0; i < GPU_MAX_TEXTURES_PER_DRAW; i += 1) hashed.texture_pixels_versions[i] = gpu->textures[command->texture_slots[i]].pixels_version;
        memcpy(hashed.instance_attributes, draw->instance_attributes, sizeof hashed.instance_attributes);
        frame_hash = ds_hash_fx_64_update(frame_hash, &hashed, sizeof hashed);
        u8 *instance_bytes = gpu->streams[GLES3_Stream_Kind_VERTEX].data + command->instances_offset;
        if (draw->instances.size > 0) frame_hash = ds_hash_fx_64_update(frame_hash, instance_bytes, draw->instances.size);
    }
    GLES3_Stream *uniform_stream = &gpu->streams[GLES3_Stream_Kind_UNIFORM];
    frame_hash = ds_hash_fx_64_update(frame_hash, uniform_stream->data, uniform_stream->size);
    bool frame_is_unchanged = frame_hash == gpu->presented_frame_hash;

    bool should_render = frame->window_size.x > 0 && frame->window_size.y > 0 && (!frame_is_unchanged || gpu->has_read_this_frame);
    if (should_render) {
        gpu->presented_frame_hash = frame_hash;
        gpu->presented_frame_count += 1;
        {
            typedef struct {
                u32 first_command;
                u32 last_command;
                u32 command_count;
                u32 instance_count;
                calc_V4 bounds;
                bool has_bounds;
                bool is_barrier;
            } Batch;

            u64 command_count = gpu->command_count;
            Batch *batches = arena_make(platform->frame_arena, size_t_from_u64(MAX(command_count, 1)), Batch);
            u32 *next_command_in_batch = arena_make(platform->frame_arena, size_t_from_u64(MAX(command_count, 1)), u32);
            u32 batch_count = 0;
            u32 segment_first_batch = 0;
            const u8 *uniform_data = gpu->streams[GLES3_Stream_Kind_UNIFORM].data;
            for (u32 command_index = 0; command_index < (u32)command_count; command_index += 1) {
                const GLES3_Command *command = &gpu->commands[command_index];
                const GPU_Draw *draw = &command->draw;
                next_command_in_batch[command_index] = UINT32_MAX;

                bool is_draw = command->kind == GLES3_Command_Kind_DRAW;
                bool has_instances = is_draw && draw->instances.size > 0;
                u32 instance_count = draw->instance_count;
                if (instance_count == 0) instance_count = has_instances ? (u32)(draw->instances.size / command->instance_stride) : 1;

                calc_V4 bounds = draw->bounds;
                bool has_bounds = is_draw && memcmp(&bounds, &(calc_V4){0}, sizeof bounds) != 0;
                bool has_clip = memcmp(&draw->clip, &(calc_V4){0}, sizeof draw->clip) != 0;
                if (has_bounds && has_clip) {
                    bounds = (calc_V4){ .x = MAX(bounds.x, draw->clip.x), .y = MAX(bounds.y, draw->clip.y), .z = MIN(bounds.z, draw->clip.z), .w = MIN(bounds.w, draw->clip.w) };
                }

                bool is_barrier = !is_draw || !has_bounds || draw->depth_test != GPU_Depth_Test_NONE;
                bool can_join = !is_barrier && has_instances;
                u32 joined_batch = UINT32_MAX;
                bool is_blocked = is_barrier;
                for (u32 candidate = batch_count; candidate > segment_first_batch && joined_batch == UINT32_MAX && !is_blocked; candidate -= 1) {
                    Batch *batch = &batches[candidate - 1];
                    const GLES3_Command *first = &gpu->commands[batch->first_command];
                    bool same_target = first->has_target == command->has_target && first->target_slot == command->target_slot;
                    bool matches = can_join && !batch->is_barrier && first->kind == GLES3_Command_Kind_DRAW && same_target;
                    matches = matches && first->shader_slot == command->shader_slot && first->has_mesh == command->has_mesh && first->mesh_slot == command->mesh_slot;
                    matches = matches && memcmp(first->texture_slots, command->texture_slots, sizeof command->texture_slots) == 0;
                    matches = matches && memcmp(&first->draw.clip, &draw->clip, sizeof draw->clip) == 0 && memcmp(&first->draw.transform, &draw->transform, sizeof draw->transform) == 0;
                    matches = matches && first->draw.topology == draw->topology && first->draw.blend_mode == draw->blend_mode && first->draw.cull_mode == draw->cull_mode && first->draw.depth_write == draw->depth_write;
                    matches = matches && memcmp(first->draw.instance_attributes, draw->instance_attributes, sizeof draw->instance_attributes) == 0 && first->instance_stride == command->instance_stride;
                    matches = matches && (first->draw.instances.size > 0) == has_instances;
                    matches = matches && memcmp(&first->draw.rectangle, &draw->rectangle, sizeof draw->rectangle) == 0;
                    matches = matches && first->draw.arguments.size == draw->arguments.size;
                    matches = matches && (draw->arguments.size == 0 || memcmp(uniform_data + first->arguments_offset, uniform_data + command->arguments_offset, size_t_from_u64(draw->arguments.size)) == 0);
                    bool overlaps = !batch->has_bounds || (bounds.x < batch->bounds.z && batch->bounds.x < bounds.z && bounds.y < batch->bounds.w && batch->bounds.y < bounds.w);
                    if (matches) joined_batch = candidate - 1;
                    is_blocked = !matches && overlaps;
                }

                if (joined_batch != UINT32_MAX) {
                    Batch *batch = &batches[joined_batch];
                    next_command_in_batch[batch->last_command] = command_index;
                    batch->last_command = command_index;
                    batch->command_count += 1;
                    batch->instance_count += instance_count;
                    batch->bounds = (calc_V4){ .x = MIN(batch->bounds.x, bounds.x), .y = MIN(batch->bounds.y, bounds.y), .z = MAX(batch->bounds.z, bounds.z), .w = MAX(batch->bounds.w, bounds.w) };
                } else {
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
                    if (is_barrier) segment_first_batch = batch_count;
                }
            }

            GLES3_Command *batched_commands = arena_make(platform->frame_arena, size_t_from_u64(MAX(batch_count, 1)), GLES3_Command);
            for (u32 batch_index = 0; batch_index < batch_count; batch_index += 1) {
                const Batch *batch = &batches[batch_index];
                GLES3_Command merged = gpu->commands[batch->first_command];
                if (batch->command_count > 1) {
                    u64 instance_bytes = (u64)batch->instance_count * merged.instance_stride;
                    u8 *instance_data = arena_make(platform->frame_arena, size_t_from_u64(instance_bytes), u8);
                    u64 instance_used = 0;
                    for (u32 member = batch->first_command; member != UINT32_MAX; member = next_command_in_batch[member]) {
                        const GLES3_Command *member_command = &gpu->commands[member];
                        u64 size = member_command->draw.instances.size;
                        if (member_command->draw.instance_count > 0) size = (u64)member_command->draw.instance_count * member_command->instance_stride;
                        memcpy(instance_data + instance_used, gpu->streams[GLES3_Stream_Kind_VERTEX].data + member_command->instances_offset, size_t_from_u64(size));
                        instance_used += size;
                    }
                    merged.instances_offset = gles3__stream_push(platform->frame_arena, &gpu->streams[GLES3_Stream_Kind_VERTEX], instance_data, instance_bytes, 16);
                    merged.draw.instances.size = instance_bytes;
                    merged.draw.instance_count = batch->instance_count;
                }
                batched_commands[batch_index] = merged;
            }
            gpu->commands = batched_commands;
            gpu->command_count = batch_count;
            gpu->command_capacity = batch_count;
        }

        glBindVertexArray(gpu->vertex_array);
        for (u32 kind = 0; kind < GLES3_Stream_Kind_COUNT; kind += 1) {
            GLES3_Stream *stream = &gpu->streams[kind];
            if (stream->size > 0) {
                glBindBuffer(stream->target, stream->buffer);
                glBufferData(stream->target, (GLsizeiptr)stream->size, stream->data, GL_STREAM_DRAW);
                gpu->stats.bytes_uploaded += stream->size;
            }
        }

        static const GLenum gl_topology[GPU_Topology_COUNT] = {
            [GPU_Topology_TRIANGLES] = GL_TRIANGLES,
            [GPU_Topology_TRIANGLE_STRIP] = GL_TRIANGLE_STRIP,
            [GPU_Topology_LINES] = GL_LINES,
            [GPU_Topology_POINTS] = GL_POINTS,
        };
        static const GLenum gl_depth_function[GPU_Depth_Test_COUNT] = {
            [GPU_Depth_Test_LESS] = GL_LESS,
            [GPU_Depth_Test_LESS_OR_EQUAL] = GL_LEQUAL,
        };
        static const GLenum gl_index_type[GPU_Index_Format_COUNT] = {
            [GPU_Index_Format_U16] = GL_UNSIGNED_SHORT,
            [GPU_Index_Format_U32] = GL_UNSIGNED_INT,
        };

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, (GLsizei)roundf(frame->window_size.x), (GLsizei)roundf(frame->window_size.y));
        glDisable(GL_SCISSOR_TEST);
        glDepthMask(GL_TRUE);
        calc_V4 window_clear_color = {0};
        colour_float_from_packed(platform->clear_color, &window_clear_color.x);
        glClearColor(window_clear_color.x, window_clear_color.y, window_clear_color.z, window_clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        // TODO(felix): Measure performance impact on a mobile browser.
        enum { STATE_UNKNOWN = 0xff, ATTRIBUTE_LOCATION_COUNT = GPU_MAX_VERTEX_ATTRIBUTES + GPU_MAX_INSTANCE_ATTRIBUTES, UNIFORM_BINDING_COUNT = 2 };
        typedef struct {
            GLuint buffer;
            u32 stride;
            u64 offset;
            GLuint divisor;
            GPU_Vertex_Format format;
            bool is_known;
        } Bound_Attribute;
        typedef struct {
            u64 offset;
            u64 size;
            bool is_known;
        } Bound_Uniform_Range;

        bool framebuffer_is_bound = true;
        GLuint bound_framebuffer = 0;
        GLuint bound_program = 0;
        GLuint bound_textures[GPU_MAX_TEXTURES_PER_DRAW] = {0};
        u8 bound_active_texture_unit = STATE_UNKNOWN;
        u8 bound_blend_mode = STATE_UNKNOWN;
        u8 bound_depth_test = STATE_UNKNOWN;
        u8 bound_depth_write = 1;
        u8 bound_cull_mode = STATE_UNKNOWN;
        u8 bound_scissor_is_enabled = 0;
        GLint bound_scissor_box[4] = { -1, -1, -1, -1 };
        GLuint bound_array_buffer = 0;
        bool array_buffer_is_known = false;
        GLuint bound_index_buffer = 0;
        bool index_buffer_is_known = false;
        Bound_Attribute bound_attributes[ATTRIBUTE_LOCATION_COUNT] = {0};
        Bound_Uniform_Range bound_uniform_ranges[UNIFORM_BINDING_COUNT] = {0};
        GLuint uniform_buffer = gpu->streams[GLES3_Stream_Kind_UNIFORM].buffer;
        for (u64 command_index = 0; command_index < gpu->command_count; command_index += 1) {
            const GLES3_Command *command = &gpu->commands[command_index];

            GLuint framebuffer = 0;
            calc_V2 target_size = frame->window_size;
            if (command->has_target) {
                const GLES3_Texture *target = &gpu->textures[command->target_slot];
                framebuffer = target->framebuffer;
                target_size = (calc_V2){ .x = (f32)target->width, .y = (f32)target->height };
            }
            if (!framebuffer_is_bound || framebuffer != bound_framebuffer) {
                glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
                glViewport(0, 0, (GLsizei)roundf(target_size.x), (GLsizei)roundf(target_size.y));
                framebuffer_is_bound = true;
                bound_framebuffer = framebuffer;
            }

            switch (command->kind) {
                case GLES3_Command_Kind_CLEAR: {
                    if (bound_scissor_is_enabled != 0) glDisable(GL_SCISSOR_TEST);
                    bound_scissor_is_enabled = 0;
                    if (bound_depth_write != 1) glDepthMask(GL_TRUE);
                    bound_depth_write = 1;
                    calc_V4 color = {0};
                    colour_float_from_packed(command->clear_color, &color.x);
                    glClearColor(color.x, color.y, color.z, color.w);
                    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
                } break;
                case GLES3_Command_Kind_DRAW: {
                    const GPU_Draw *draw = &command->draw;
                    const GLES3_Shader *shader = &gpu->shaders[command->shader_slot];

                    if (shader->program != bound_program) {
                        glUseProgram(shader->program);
                        bound_program = shader->program;
                        gpu->stats.program_changes += 1;
                    }

                    if (draw->blend_mode != bound_blend_mode) {
                        switch (draw->blend_mode) {
                            case GPU_Blend_Mode_ALPHA: glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); break;
                            case GPU_Blend_Mode_PREMULTIPLIED_ALPHA: glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); break;
                            case GPU_Blend_Mode_ADDITIVE: glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE); break;
                            case GPU_Blend_Mode_NONE: glDisable(GL_BLEND); break;
                            default: unreachable;
                        }
                        bound_blend_mode = draw->blend_mode;
                    }

                    if (draw->depth_test != bound_depth_test) {
                        bool has_depth_test = draw->depth_test != GPU_Depth_Test_NONE;
                        if (has_depth_test) {
                            glEnable(GL_DEPTH_TEST);
                            glDepthFunc(gl_depth_function[draw->depth_test]);
                        } else {
                            glDisable(GL_DEPTH_TEST);
                        }
                        bound_depth_test = draw->depth_test;
                    }
                    u8 depth_write = draw->depth_write ? 1 : 0;
                    if (depth_write != bound_depth_write) {
                        glDepthMask(draw->depth_write ? GL_TRUE : GL_FALSE);
                        bound_depth_write = depth_write;
                    }

                    if (draw->cull_mode != bound_cull_mode) {
                        switch (draw->cull_mode) {
                            case GPU_Cull_Mode_NONE: glDisable(GL_CULL_FACE); break;
                            case GPU_Cull_Mode_BACK: glEnable(GL_CULL_FACE); glCullFace(GL_BACK); break;
                            case GPU_Cull_Mode_FRONT: glEnable(GL_CULL_FACE); glCullFace(GL_FRONT); break;
                            default: unreachable;
                        }
                        bound_cull_mode = draw->cull_mode;
                    }

                    bool has_clip = !!memcmp(&draw->clip, &(calc_V4){0}, sizeof draw->clip);
                    u8 scissor_is_enabled = has_clip ? 1 : 0;
                    if (scissor_is_enabled != bound_scissor_is_enabled) {
                        if (has_clip) glEnable(GL_SCISSOR_TEST);
                        else glDisable(GL_SCISSOR_TEST);
                        bound_scissor_is_enabled = scissor_is_enabled;
                    }
                    if (has_clip) {
                        GLint clip_width = (GLint)roundf(calc_v4_right(draw->clip) - calc_v4_left(draw->clip));
                        GLint clip_height = (GLint)roundf(calc_v4_bottom(draw->clip) - calc_v4_top(draw->clip));
                        GLint clip_y_from_bottom = (GLint)roundf(target_size.y - calc_v4_bottom(draw->clip));
                        GLint clip_y_from_top = (GLint)target_size.y - clip_y_from_bottom - clip_height;
                        GLint scissor_box[4] = { (GLint)roundf(calc_v4_left(draw->clip)), command->has_target ? clip_y_from_top : clip_y_from_bottom, MAX(clip_width, 0), MAX(clip_height, 0) };
                        if (memcmp(scissor_box, bound_scissor_box, sizeof scissor_box) != 0) {
                            glScissor(scissor_box[0], scissor_box[1], scissor_box[2], scissor_box[3]);
                            memcpy(bound_scissor_box, scissor_box, sizeof scissor_box);
                        }
                    }

                    for (u32 unit = 0; unit < GPU_MAX_TEXTURES_PER_DRAW; unit += 1) {
                        u32 is_unsigned_integer = (shader->unsigned_integer_texture_slots >> unit) & 1;
                        GLuint texture = draw->textures[unit] != 0 ? gpu->textures[command->texture_slots[unit]].texture : gpu->placeholder_textures[is_unsigned_integer];
                        if (texture != bound_textures[unit]) {
                            if (bound_active_texture_unit != unit) glActiveTexture(GL_TEXTURE0 + unit);
                            bound_active_texture_unit = (u8)unit;
                            glBindTexture(GL_TEXTURE_2D, texture);
                            bound_textures[unit] = texture;
                        }
                    }

                    Bound_Uniform_Range wanted_ranges[UNIFORM_BINDING_COUNT] = {
                        [GLES3_Uniform_Binding_DRAW] = { .offset = command->uniforms_offset, .size = sizeof(GLES3_Draw_Uniforms), .is_known = true },
                        [GLES3_Uniform_Binding_ARGUMENTS] = { .offset = command->arguments_offset, .size = draw->arguments.size, .is_known = draw->arguments.size > 0 },
                    };
                    for (u32 binding = 0; binding < UNIFORM_BINDING_COUNT; binding += 1) {
                        Bound_Uniform_Range wanted = wanted_ranges[binding];
                        Bound_Uniform_Range *bound = &bound_uniform_ranges[binding];
                        bool differs = !bound->is_known || bound->offset != wanted.offset || bound->size != wanted.size;
                        if (wanted.is_known && differs) {
                            glBindBufferRange(GL_UNIFORM_BUFFER, binding, uniform_buffer, (GLintptr)wanted.offset, (GLsizeiptr)wanted.size);
                            *bound = wanted;
                        }
                    }

                    u32 wanted_vertex_attributes = 0;
                    const GLES3_Mesh *mesh = &gpu->meshes[command->mesh_slot];
                    bool has_instances = draw->instances.size > 0;
                    for (u32 location = 0; location < ATTRIBUTE_LOCATION_COUNT; location += 1) {
                        bool is_instance_location = location >= GPU_MAX_VERTEX_ATTRIBUTES;
                        u32 index = is_instance_location ? location - GPU_MAX_VERTEX_ATTRIBUTES : location;
                        bool uses_location = is_instance_location ? has_instances : command->has_mesh;
                        GPU_Vertex_Format format = !uses_location ? GPU_Vertex_Format_NONE : is_instance_location ? draw->instance_attributes[index] : mesh->vertex_attributes[index];
                        if (format != GPU_Vertex_Format_NONE) {
                            u64 offset = is_instance_location ? command->instances_offset : (mesh->is_streamed ? mesh->stream_vertices_offset : 0);
                            for (u32 earlier = 0; earlier < index; earlier += 1) offset += gpu_vertex_format_size[is_instance_location ? draw->instance_attributes[earlier] : mesh->vertex_attributes[earlier]];
                            Bound_Attribute wanted = {
                                .buffer = is_instance_location || mesh->is_streamed ? gpu->streams[GLES3_Stream_Kind_VERTEX].buffer : mesh->vertex_buffer,
                                .stride = is_instance_location ? command->instance_stride : mesh->vertex_stride,
                                .offset = offset,
                                .divisor = is_instance_location ? 1 : 0,
                                .format = format,
                                .is_known = true,
                            };
                            Bound_Attribute *bound = &bound_attributes[location];
                            bool differs = !bound->is_known || bound->buffer != wanted.buffer || bound->stride != wanted.stride || bound->offset != wanted.offset || bound->divisor != wanted.divisor || bound->format != wanted.format;
                            if (differs) {
                                if (!array_buffer_is_known || bound_array_buffer != wanted.buffer) glBindBuffer(GL_ARRAY_BUFFER, wanted.buffer);
                                bound_array_buffer = wanted.buffer;
                                array_buffer_is_known = true;
                                gles3__set_vertex_attribute(location, wanted.format, wanted.stride, wanted.offset, wanted.divisor);
                                *bound = wanted;
                            }
                            wanted_vertex_attributes |= 1u << location;
                        }
                    }

                    u32 changed_vertex_attributes = wanted_vertex_attributes ^ gpu->enabled_vertex_attributes;
                    for (GLuint location = 0; location < ATTRIBUTE_LOCATION_COUNT; location += 1) {
                        bool has_changed = !!(changed_vertex_attributes & (1u << location));
                        bool is_wanted = !!(wanted_vertex_attributes & (1u << location));
                        if (has_changed && is_wanted) glEnableVertexAttribArray(location);
                        if (has_changed && !is_wanted) glDisableVertexAttribArray(location);
                    }
                    gpu->enabled_vertex_attributes = wanted_vertex_attributes;

                    u32 instance_count = draw->instance_count;
                    if (instance_count == 0) instance_count = has_instances ? (u32)(draw->instances.size / command->instance_stride) : 1;

                    bool is_indexed = command->has_mesh && mesh->index_count > 0;
                    if (is_indexed) {
                        GLuint index_buffer = mesh->is_streamed ? gpu->streams[GLES3_Stream_Kind_INDEX].buffer : mesh->index_buffer;
                        u64 index_offset = mesh->is_streamed ? mesh->stream_indices_offset : 0;
                        if (!index_buffer_is_known || bound_index_buffer != index_buffer) glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
                        bound_index_buffer = index_buffer;
                        index_buffer_is_known = true;
                        glDrawElementsInstanced(gl_topology[draw->topology], (GLsizei)mesh->index_count, gl_index_type[mesh->index_format], (const void *)size_t_from_u64(index_offset), (GLsizei)instance_count);
                    } else {
                        GLenum mode = command->has_mesh ? gl_topology[draw->topology] : GL_TRIANGLE_STRIP;
                        u32 vertex_count = command->has_mesh ? mesh->vertex_count : 4;
                        glDrawArraysInstanced(mode, 0, (GLsizei)vertex_count, (GLsizei)instance_count);
                    }
                    gpu->stats.draw_calls += 1;
                } break;
                case GLES3_Command_Kind_COPY: {
                    const GLES3_Texture *destination = &gpu->textures[command->copy_destination_slot];
                    calc_V2 destination_size = { .x = (f32)destination->width, .y = (f32)destination->height };
                    calc_V4 area = command->draw.rectangle;
                    GLint left = (GLint)CLAMP(floorf(area.x), 0, MIN(target_size.x, destination_size.x));
                    GLint right = (GLint)CLAMP(ceilf(area.z), 0, MIN(target_size.x, destination_size.x));
                    GLint top = (GLint)CLAMP(floorf(area.y), 0, MIN(target_size.y, destination_size.y));
                    GLint bottom = (GLint)CLAMP(ceilf(area.w), 0, MIN(target_size.y, destination_size.y));
                    bool has_area = right > left && bottom > top;
                    if (has_area) {
                        GLint target_height = (GLint)roundf(target_size.y);
                        GLint source_top = command->has_target ? top : target_height - bottom;
                        GLint source_bottom = command->has_target ? bottom : target_height - top;
                        GLint destination_top = command->has_target ? top : bottom;
                        GLint destination_bottom = command->has_target ? bottom : top;
                        if (bound_scissor_is_enabled != 0) glDisable(GL_SCISSOR_TEST);
                        bound_scissor_is_enabled = 0;
                        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, destination->framebuffer);
                        glBlitFramebuffer(left, source_top, right, source_bottom, left, destination_top, right, destination_bottom, GL_COLOR_BUFFER_BIT, GL_NEAREST);
                    }
                    framebuffer_is_bound = false;
                } break;
                case GLES3_Command_Kind_READ: {
                    calc_V4 area = command->draw.rectangle;
                    GLint left = (GLint)CLAMP(floorf(area.x), 0, target_size.x);
                    GLint right = (GLint)CLAMP(ceilf(area.z), 0, target_size.x);
                    GLint top = (GLint)CLAMP(floorf(area.y), 0, target_size.y);
                    GLint bottom = (GLint)CLAMP(ceilf(area.w), 0, target_size.y);
                    bool has_area = right > left && bottom > top;
                    if (has_area) glReadPixels(left, top, right - left, bottom - top, GL_RGBA, GL_UNSIGNED_BYTE, command->read_destination);
                } break;
                default: unreachable;
            }
        }
        if (bound_active_texture_unit != 0) glActiveTexture(GL_TEXTURE0);
    }

    gpu->stats.commands = (u32)gpu->command_count;
    gpu->stats.cached_bytes = gpu->cached_bytes;
    if (should_render) platform->gpu_stats_of_last_frame = gpu->stats;
    return should_render;
}

#define GLES3_DEFAULT_MEMORY_LIMIT_IN_BYTES (1ull << 30)

static void gles3__objects_make(Platform *platform) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);

    glGenVertexArrays(1, &gpu->vertex_array);
    glBindVertexArray(gpu->vertex_array);

    {
        static const u8 float_pixel[4] = {0};
        static const u16 unsigned_integer_pixel[2] = {0};
        glGenTextures(2, gpu->placeholder_textures);
        for (u32 is_unsigned_integer = 0; is_unsigned_integer < 2; is_unsigned_integer += 1) {
            glBindTexture(GL_TEXTURE_2D, gpu->placeholder_textures[is_unsigned_integer]);
            if (is_unsigned_integer) glTexImage2D(GL_TEXTURE_2D, 0, GL_RG16UI, 1, 1, 0, GL_RG_INTEGER, GL_UNSIGNED_SHORT, unsigned_integer_pixel);
            else glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, float_pixel);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    static const GLenum stream_targets[GLES3_Stream_Kind_COUNT] = {
        [GLES3_Stream_Kind_VERTEX] = GL_ARRAY_BUFFER,
        [GLES3_Stream_Kind_INDEX] = GL_ELEMENT_ARRAY_BUFFER,
        [GLES3_Stream_Kind_UNIFORM] = GL_UNIFORM_BUFFER,
    };
    for (u32 kind = 0; kind < GLES3_Stream_Kind_COUNT; kind += 1) {
        glGenBuffers(1, &gpu->streams[kind].buffer);
        gpu->streams[kind].target = stream_targets[kind];
    }

    GLint uniform_offset_alignment = 0;
    glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &uniform_offset_alignment);
    ensure(uniform_offset_alignment > 0 || gles3__context_is_lost());
    gpu->uniform_offset_alignment = (u64)uniform_offset_alignment;
}

static void gles3__init(Platform *platform) {
    GLES3_GPU *gpu = gles3__gpu_from_platform(platform);
    Arena *persistent_arena = platform->persistent_arena;

    META(embed "src/base/third_party/Inter/InterVariable.ttf")
    platform->font_file = base_embedded_files_get(S("src/base/third_party/Inter/InterVariable.ttf"));
    ensure(platform->font_file.count > 0);
    META(embed "src/base/third_party/Inter/InterVariable-Italic.ttf")
    platform->font_file_italic = base_embedded_files_get(S("src/base/third_party/Inter/InterVariable-Italic.ttf"));
    ensure(platform->font_file_italic.count > 0);

    gles3__objects_make(platform);

    if (gpu->memory_limit_in_bytes == 0) gpu->memory_limit_in_bytes = GLES3_DEFAULT_MEMORY_LIMIT_IN_BYTES;

    gpu->shader_cache = gpu__cache_make(persistent_arena, GPU_MAX_SHADERS_EXPONENT);
    gpu->shaders = arena_make(persistent_arena, (1u << GPU_MAX_SHADERS_EXPONENT) + 1, GLES3_Shader);

    gpu->mesh_cache = gpu__cache_make(persistent_arena, GPU_MAX_MESHES_EXPONENT);
    gpu->meshes = arena_make(persistent_arena, (1u << GPU_MAX_MESHES_EXPONENT) + 1, GLES3_Mesh);

    gpu->texture_cache = gpu__cache_make(persistent_arena, GPU_MAX_TEXTURES_EXPONENT);
    gpu->textures = arena_make(persistent_arena, (1u << GPU_MAX_TEXTURES_EXPONENT) + 1, GLES3_Texture);

    gpu->is_ready = true;
}
