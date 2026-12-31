// https://registry.khronos.org/OpenGL/api/GL/glcorearb.h
// https://registry.khronos.org/OpenGL/api/GLES2/gl2ext.h

META(shader_language = glsl)

// GL_VERSION_1_0
META(indistinct) typedef unsigned int GLenum;
META(indistinct) typedef float GLfloat;
META(indistinct) typedef int GLint;
META(indistinct) typedef int GLsizei;
META(indistinct) typedef unsigned int GLbitfield;
META(indistinct) typedef unsigned int GLuint;
META(indistinct) typedef unsigned char GLboolean;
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
    META(indistinct) typedef i32 GLsizeiptr;
    META(indistinct) typedef i32 GLintptr;
#else
    META(indistinct) typedef i64 GLsizeiptr;
    META(indistinct) typedef i64 GLintptr;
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
META(indistinct) typedef char GLchar;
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
#define GL_DEBUG_SEVERITY_NOTIFICATION_KHR 0x826B
META(called_by_os)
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

META(indistinct) typedef u8 GLES3_Shader_Stage;
enum {
    GLES3_Shader_Stage_VERTEX = 0,
    GLES3_Shader_Stage_FRAGMENT,

    GLES3_Shader_Stage_COUNT,
};

typedef struct {
    GLuint program;
    GLuint stage_shaders[GLES3_Shader_Stage_COUNT];
    bool is_ready;
} GLES3_Shader;

typedef struct {
    GLuint vertex_buffer;
    GLuint index_buffer;
} GLES3_Mesh;

typedef struct {
    GLuint texture;
    GLuint framebuffer;
    GLuint depth_buffer;
} GLES3_Texture;

typedef enum {
    GLES3_Uniform_Binding_INPUT = 0,
    GLES3_Uniform_Binding_ARGUMENTS = 1,

    GLES3_Uniform_Binding_COUNT,
} GLES3_Uniform_Binding;

typedef struct {
    GLES3_Shader *shaders;
    GLES3_Mesh *meshes;
    GLES3_Texture *textures;
    GLuint placeholder_textures[2];
    GLuint stream_buffers[GPU_Stream_Kind_COUNT];
    GLuint vertex_array;
    u32 enabled_vertex_attributes;
    GLuint window_framebuffer;
} GLES3_GPU;

#if BASE_OS != BASE_OS_WASM
    static void gles3_debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *user_parameter) {
        (void)source;
        (void)type;
        (void)id;
        (void)user_parameter;

        String string = {0};
        if (length == -1) string = string_from_cstring(message);
        else string = (String){ .data = message, .count = (u64)length };

        bool is_notification = severity == GL_DEBUG_SEVERITY_NOTIFICATION_KHR;
        if (!is_notification && string.count > 0) print("%S%s", string, string.data[string.count - 1] == '\n' ? "" : "\n");
    }
#endif

static bool gles3__context_is_lost(void);
static GLES3_GPU *gles3__gpu_from_platform(Platform *platform);

static void gles3__shader_finish(Platform *platform, GLES3_Shader *shader) {
    GLES3_GPU *gles3 = gles3__gpu_from_platform(platform);
    GLuint program = shader->program;

    GLint link_status = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &link_status);
    bool link_ok = !!link_status;
    bool context_is_lost = gles3__context_is_lost();

    if (!link_ok && !context_is_lost) {
        bool compile_ok = true;
        for (GLES3_Shader_Stage stage = 0; stage < GLES3_Shader_Stage_COUNT; stage += 1) {
            GLuint stage_shader = shader->stage_shaders[stage];
            GLint compile_status = 0;
            glGetShaderiv(stage_shader, GL_COMPILE_STATUS, &compile_status);
            if (!compile_status) {
                GLint log_length = 0;
                glGetShaderiv(stage_shader, GL_INFO_LOG_LENGTH, &log_length);
                char *log = arena_make(platform->frame_arena, (size_t)MAX(log_length, 1), char);
                glGetShaderInfoLog(stage_shader, MAX(log_length, 1), 0, log);
                static const char *stage_name[GLES3_Shader_Stage_COUNT] = { [GLES3_Shader_Stage_VERTEX] = "vertex", [GLES3_Shader_Stage_FRAGMENT] = "fragment" };
                log_error("%s shader failed to compile:\n%s", stage_name[stage], log);
                compile_ok = false;
            }
        }
        if (compile_ok) {
            GLint log_length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_length);
            char *log = arena_make(platform->frame_arena, (size_t)MAX(log_length, 1), char);
            glGetProgramInfoLog(program, MAX(log_length, 1), 0, log);
            log_error("shader failed to link:\n%s", log);
        }
    }
    for (GLES3_Shader_Stage stage = 0; stage < GLES3_Shader_Stage_COUNT; stage += 1) glDeleteShader(shader->stage_shaders[stage]);

    if (link_ok && !context_is_lost) {
        GLuint input_block_index = glGetUniformBlockIndex(program, GPU_SHADER_BLOCK_NAME_INPUT);
        glUniformBlockBinding(program, input_block_index, (GLuint)GLES3_Uniform_Binding_INPUT);

        const GPU_Shader *built = &gpu_shaders[shader - gles3->shaders];
        if (built->has_arguments_block) {
            GLuint arguments_block_index = glGetUniformBlockIndex(program, GPU_SHADER_BLOCK_NAME_ARGUMENTS);
            glUniformBlockBinding(program, arguments_block_index, (GLuint)GLES3_Uniform_Binding_ARGUMENTS);
            GLint block_size = 0;
            glGetActiveUniformBlockiv(program, arguments_block_index, GL_UNIFORM_BLOCK_DATA_SIZE, &block_size);

            // NOTE(felix): GL_UNIFORM_BLOCK_DATA_SIZE may or may not include the padding after a trailing scalar depending on the driver. gpu_arguments always sends whole vec4s.
            enum { STD140_VEC4_SIZE = 16 };
            u64 block_size_in_whole_vec4s = ((u64)block_size + STD140_VEC4_SIZE - 1) / STD140_VEC4_SIZE * STD140_VEC4_SIZE;
            assert(gles3__context_is_lost() || block_size_in_whole_vec4s == built->arguments_size);
        }

        glUseProgram(program);
        u32 texture_count = built->texture_count;
        for (u32 unit = 0; unit < texture_count; unit += 1) {
            const char *name = cstring_print(platform->frame_arena, GPU_SHADER_TEXTURE_NAME_FORMAT, unit);
            glUniform1i(glGetUniformLocation(program, name), (GLint)unit);
        }
        context_is_lost = gles3__context_is_lost();
    }

    shader->is_ready = link_ok && !context_is_lost;
    if (!shader->is_ready) {
        if (!context_is_lost) glDeleteProgram(program);
        *shader = (GLES3_Shader){0};
    }
}

static void gpu_backend_commands_draw(Platform *platform) {
    GLES3_GPU *gles3 = gles3__gpu_from_platform(platform);

    glBindVertexArray(gles3->vertex_array);
    GPU_State *gpu = &platform->gpu;
    for (GPU_Stream_Kind kind = 0; kind < GPU_Stream_Kind_COUNT; kind += 1) {
        GPU_Stream *stream = &gpu->streams[kind];
        if (stream->size > 0) {
            static const GLenum stream_targets[GPU_Stream_Kind_COUNT] = {
                [GPU_Stream_Kind_VERTEX] = GL_ARRAY_BUFFER,
                [GPU_Stream_Kind_INDEX] = GL_ELEMENT_ARRAY_BUFFER,
                [GPU_Stream_Kind_UNIFORM] = GL_UNIFORM_BUFFER,
            };

            glBindBuffer(stream_targets[kind], gles3->stream_buffers[kind]);
            glBufferData(stream_targets[kind], (GLsizeiptr)stream->size, stream->data, GL_STREAM_DRAW);
            gpu->stats.bytes_uploaded += stream->size;
        }
    }

    glBindFramebuffer(GL_FRAMEBUFFER, gles3->window_framebuffer);
    App_Frame_Info *frame = &platform->frame;
    glViewport(0, 0, (GLsizei)roundf(frame->window_size.x), (GLsizei)roundf(frame->window_size.y));
    glDisable(GL_SCISSOR_TEST);
    glDepthMask(GL_TRUE);

    // TODO(felix): Measure performance impact on a mobile browser.
    enum { STATE_UNKNOWN = 0xff, ATTRIBUTE_LOCATION_COUNT = GPU_MAX_VERTEX_ATTRIBUTES + GPU_MAX_INSTANCE_ATTRIBUTES };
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
    GLuint bound_framebuffer = gles3->window_framebuffer;
    GLuint bound_program = 0;
    GLuint bound_textures[GPU_MAX_TEXTURES_PER_DRAW] = {0};
    u8 bound_active_texture_unit = STATE_UNKNOWN;
    GPU_Blend_Mode bound_blend_mode = (GPU_Blend_Mode)STATE_UNKNOWN;
    GPU_Depth_Test bound_depth_test = (GPU_Depth_Test)STATE_UNKNOWN;
    u8 bound_depth_write = 1;
    GPU_Cull_Mode bound_cull_mode = (GPU_Cull_Mode)STATE_UNKNOWN;
    u8 bound_scissor_is_enabled = 0;
    GLint bound_scissor_box[4] = { -1, -1, -1, -1 };
    GLuint bound_array_buffer = 0;
    bool array_buffer_is_known = false;
    GLuint bound_index_buffer = 0;
    bool index_buffer_is_known = false;
    Bound_Attribute bound_attributes[ATTRIBUTE_LOCATION_COUNT] = {0};
    Bound_Uniform_Range bound_uniform_ranges[GLES3_Uniform_Binding_COUNT] = {0};
    GLuint uniform_buffer = gles3->stream_buffers[GPU_Stream_Kind_UNIFORM];
    u64 command_count = gpu->command_count;
    for (u64 command_index = 0; command_index < command_count; command_index += 1) {
        const GPU_Command *command = &gpu->commands[command_index];

        GLuint framebuffer = gles3->window_framebuffer;
        V2 target_size = frame->window_size;
        if (command->has_target) {
            framebuffer = gles3->textures[command->target_slot].framebuffer;
            const GPU_Cached_Texture *target = &gpu->textures[command->target_slot];
            target_size = (V2){ .x = (f32)target->width, .y = (f32)target->height };
        }
        if (!framebuffer_is_bound || framebuffer != bound_framebuffer) {
            glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
            glViewport(0, 0, (GLsizei)roundf(target_size.x), (GLsizei)roundf(target_size.y));
            framebuffer_is_bound = true;
            bound_framebuffer = framebuffer;
        }

        bool uses_clip = command->kind == GPU_Command_Kind_CLEAR || command->kind == GPU_Command_Kind_DRAW;
        if (uses_clip) {
            V4 clip = command->draw.clip;
            bool has_clip = !!memcmp(&clip, &(V4){0}, sizeof clip);
            u8 scissor_is_enabled = has_clip ? 1 : 0;
            if (scissor_is_enabled != bound_scissor_is_enabled) {
                if (has_clip) glEnable(GL_SCISSOR_TEST);
                else glDisable(GL_SCISSOR_TEST);
                bound_scissor_is_enabled = scissor_is_enabled;
            }
            if (has_clip) {
                GLint clip_width = (GLint)roundf(calc_v4_right(clip) - calc_v4_left(clip));
                GLint clip_height = (GLint)roundf(calc_v4_bottom(clip) - calc_v4_top(clip));
                GLint clip_y_from_bottom = (GLint)roundf(target_size.y - calc_v4_bottom(clip));
                GLint clip_y_from_top = (GLint)target_size.y - clip_y_from_bottom - clip_height;
                GLint scissor_box[4] = { (GLint)roundf(calc_v4_left(clip)), command->has_target ? clip_y_from_top : clip_y_from_bottom, MAX(clip_width, 0), MAX(clip_height, 0) };
                if (memcmp(scissor_box, bound_scissor_box, sizeof scissor_box) != 0) {
                    glScissor(scissor_box[0], scissor_box[1], scissor_box[2], scissor_box[3]);
                    memcpy(bound_scissor_box, scissor_box, sizeof scissor_box);
                }
            }
        }

        switch (command->kind) {
            case GPU_Command_Kind_CLEAR: {
                if (bound_depth_write != 1) glDepthMask(GL_TRUE);
                bound_depth_write = 1;
                V4 color = {0};
                colour_float_from_packed(command->clear_color, (f32 *)&color);
                glClearColor(color.x, color.y, color.z, color.w);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
            } break;
            case GPU_Command_Kind_DRAW: {
                const GPU_Draw *draw = &command->draw;
                GLES3_Shader *shader = &gles3->shaders[draw->shader - gpu_shaders];

                bool shader_is_started = shader->program != 0;
                if (shader_is_started && !shader->is_ready) {
                    gles3__shader_finish(platform, shader);
                    ensure(shader->is_ready || gles3__context_is_lost());
                    bound_program = 0;
                }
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
                        case GPU_Blend_Mode_COUNT: default: unreachable;
                    }
                    bound_blend_mode = draw->blend_mode;
                }

                if (draw->depth_test != bound_depth_test) {
                    bool has_depth_test = draw->depth_test != GPU_Depth_Test_NONE;
                    if (has_depth_test) {
                        glEnable(GL_DEPTH_TEST);
                        static const GLenum gl_depth_function[GPU_Depth_Test_COUNT] = {
                            [GPU_Depth_Test_NONE] = 0,
                            [GPU_Depth_Test_LESS] = GL_LESS,
                            [GPU_Depth_Test_LESS_OR_EQUAL] = GL_LEQUAL,
                        };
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
                        case GPU_Cull_Mode_COUNT: default: unreachable;
                    }
                    bound_cull_mode = draw->cull_mode;
                }

                for (u32 unit = 0; unit < draw->shader->texture_count; unit += 1) {
                    u32 is_unsigned_integer = (draw->shader->unsigned_integer_texture_slots >> unit) & 1;
                    GLuint texture = command->texture_slots[unit] != 0 ? gles3->textures[command->texture_slots[unit]].texture : gles3->placeholder_textures[is_unsigned_integer];
                    if (texture != bound_textures[unit]) {
                        if (bound_active_texture_unit != unit) glActiveTexture(GL_TEXTURE0 + unit);
                        bound_active_texture_unit = (u8)unit;
                        glBindTexture(GL_TEXTURE_2D, texture);
                        bound_textures[unit] = texture;
                    }
                }

                Bound_Uniform_Range wanted_ranges[GLES3_Uniform_Binding_COUNT] = {
                    [GLES3_Uniform_Binding_INPUT] = { .offset = command->input_offset, .size = GPU_SHADER_INPUT_BLOCK_SIZE, .is_known = true },
                    [GLES3_Uniform_Binding_ARGUMENTS] = { .offset = command->arguments_offset, .size = draw->arguments.size, .is_known = draw->arguments.size > 0 },
                };
                for (GLES3_Uniform_Binding binding = 0; binding < GLES3_Uniform_Binding_COUNT; binding += 1) {
                    Bound_Uniform_Range wanted = wanted_ranges[binding];
                    Bound_Uniform_Range *bound = &bound_uniform_ranges[binding];
                    bool differs = !bound->is_known || bound->offset != wanted.offset || bound->size != wanted.size;
                    if (wanted.is_known && differs) {
                        glBindBufferRange(GL_UNIFORM_BUFFER, (GLuint)binding, uniform_buffer, (GLintptr)wanted.offset, (GLsizeiptr)wanted.size);
                        *bound = wanted;
                    }
                }

                u32 wanted_vertex_attributes = 0;
                const GPU_Cached_Mesh *mesh = &gpu->meshes[command->mesh_slot];
                const GLES3_Mesh *gles3_mesh = &gles3->meshes[command->mesh_slot];
                bool has_instances = draw->instances.size > 0;
                for (u32 location = 0; location < ATTRIBUTE_LOCATION_COUNT; location += 1) {
                    bool is_instance_location = location >= GPU_MAX_VERTEX_ATTRIBUTES;
                    bool uses_location = is_instance_location ? has_instances : command->has_mesh;
                    GPU_Shader_Attribute attribute = draw->shader->attributes[location];
                    if (uses_location && attribute.format != GPU_Vertex_Format_NONE) {
                        u64 offset = is_instance_location ? command->instances_offset : (mesh->is_streamed ? mesh->stream_vertices_offset : 0);
                        Bound_Attribute wanted = {
                            .buffer = is_instance_location || mesh->is_streamed ? gles3->stream_buffers[GPU_Stream_Kind_VERTEX] : gles3_mesh->vertex_buffer,
                            .stride = is_instance_location ? draw->shader->instance_stride : draw->shader->vertex_stride,
                            .offset = offset + attribute.offset,
                            .divisor = is_instance_location ? 1 : 0,
                            .format = attribute.format,
                            .is_known = true,
                        };
                        Bound_Attribute *bound = &bound_attributes[location];
                        bool differs = !bound->is_known || bound->buffer != wanted.buffer || bound->stride != wanted.stride || bound->offset != wanted.offset || bound->divisor != wanted.divisor || bound->format != wanted.format;
                        if (differs) {
                            if (!array_buffer_is_known || bound_array_buffer != wanted.buffer) glBindBuffer(GL_ARRAY_BUFFER, wanted.buffer);
                            bound_array_buffer = wanted.buffer;
                            array_buffer_is_known = true;

                            static const GLint component_count[GPU_Vertex_Format_COUNT] = {
                                [GPU_Vertex_Format_NONE] = 0,
                                [GPU_Vertex_Format_F32X1] = 1,
                                [GPU_Vertex_Format_F32X2] = 2,
                                [GPU_Vertex_Format_F32X3] = 3,
                                [GPU_Vertex_Format_F32X4] = 4,
                                [GPU_Vertex_Format_U32X1] = 1,
                                [GPU_Vertex_Format_U32X2] = 2,
                                [GPU_Vertex_Format_U32X3] = 3,
                                [GPU_Vertex_Format_U32X4] = 4,
                            };
                            const void *pointer = (const void *)size_t_from_u64(wanted.offset);
                            switch (wanted.format) {
                                case GPU_Vertex_Format_F32X1: case GPU_Vertex_Format_F32X2: case GPU_Vertex_Format_F32X3: case GPU_Vertex_Format_F32X4: {
                                    glVertexAttribPointer(location, component_count[wanted.format], GL_FLOAT, GL_FALSE, (GLsizei)wanted.stride, pointer);
                                } break;
                                case GPU_Vertex_Format_U32X1: case GPU_Vertex_Format_U32X2: case GPU_Vertex_Format_U32X3: case GPU_Vertex_Format_U32X4: {
                                    glVertexAttribIPointer(location, component_count[wanted.format], GL_UNSIGNED_INT, (GLsizei)wanted.stride, pointer);
                                } break;
                                case GPU_Vertex_Format_NONE: case GPU_Vertex_Format_COUNT: default: unreachable;
                            }
                            glVertexAttribDivisor(location, wanted.divisor);

                            *bound = wanted;
                        }
                        wanted_vertex_attributes |= 1u << location;
                    }
                }

                u32 changed_vertex_attributes = wanted_vertex_attributes ^ gles3->enabled_vertex_attributes;
                for (GLuint location = 0; location < ATTRIBUTE_LOCATION_COUNT; location += 1) {
                    bool has_changed = !!(changed_vertex_attributes & (1u << location));
                    bool is_wanted = !!(wanted_vertex_attributes & (1u << location));
                    if (has_changed && is_wanted) glEnableVertexAttribArray(location);
                    if (has_changed && !is_wanted) glDisableVertexAttribArray(location);
                }
                gles3->enabled_vertex_attributes = wanted_vertex_attributes;

                u32 instance_count = draw->instance_count;
                if (instance_count == 0) instance_count = has_instances ? (u32)(draw->instances.size / draw->shader->instance_stride) : 1;

                bool is_indexed = command->has_mesh && mesh->index_count > 0;
                static const GLenum gl_topology[GPU_Topology_COUNT] = {
                    [GPU_Topology_TRIANGLES] = GL_TRIANGLES,
                    [GPU_Topology_TRIANGLE_STRIP] = GL_TRIANGLE_STRIP,
                    [GPU_Topology_LINES] = GL_LINES,
                    [GPU_Topology_POINTS] = GL_POINTS,
                };
                if (is_indexed) {
                    GLuint index_buffer = mesh->is_streamed ? gles3->stream_buffers[GPU_Stream_Kind_INDEX] : gles3_mesh->index_buffer;
                    if (!index_buffer_is_known || bound_index_buffer != index_buffer) glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
                    bound_index_buffer = index_buffer;
                    index_buffer_is_known = true;
                    static const GLenum gl_index_type[GPU_Index_Format_COUNT] = {
                        [GPU_Index_Format_NONE] = 0,
                        [GPU_Index_Format_U16] = GL_UNSIGNED_SHORT,
                        [GPU_Index_Format_U32] = GL_UNSIGNED_INT,
                    };
                    u64 index_offset = mesh->is_streamed ? mesh->stream_indices_offset : 0;
                    glDrawElementsInstanced(gl_topology[draw->topology], (GLsizei)mesh->index_count, gl_index_type[mesh->index_format], (const void *)size_t_from_u64(index_offset), (GLsizei)instance_count);
                } else {
                    GLenum mode = command->has_mesh ? gl_topology[draw->topology] : GL_TRIANGLE_STRIP;
                    u32 vertex_count = command->has_mesh ? (u32)(mesh->vertices_size / draw->shader->vertex_stride) : 4;
                    glDrawArraysInstanced(mode, 0, (GLsizei)vertex_count, (GLsizei)instance_count);
                }
                gpu->stats.draw_calls += 1;
            } break;
            case GPU_Command_Kind_COPY: {
                const GPU_Cached_Texture *destination = &gpu->textures[command->copy_destination_slot];
                V2 offset = command->copy_offset;
                V2 size = { .x = MIN(target_size.x, (f32)destination->width - offset.x), .y = MIN(target_size.y, (f32)destination->height - offset.y) };
                V4 area = command->draw.rectangle;
                V4 area_rounded = { .x = floorf(area.x), .y = floorf(area.y), .z = ceilf(area.z), .w = ceilf(area.w) };
                GLint left = (GLint)CLAMP(area_rounded.x, MAX(-offset.x, 0), size.x);
                GLint right = (GLint)CLAMP(area_rounded.z, MAX(-offset.x, 0), size.x);
                GLint top = (GLint)CLAMP(area_rounded.y, MAX(-offset.y, 0), size.y);
                GLint bottom = (GLint)CLAMP(area_rounded.w, MAX(-offset.y, 0), size.y);
                bool has_area = right > left && bottom > top;
                if (has_area) {
                    if (bound_scissor_is_enabled != 0) glDisable(GL_SCISSOR_TEST);
                    bound_scissor_is_enabled = 0;
                    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, gles3->textures[command->copy_destination_slot].framebuffer);
                    GLint offset_x = (GLint)offset.x;
                    GLint offset_y = (GLint)offset.y;
                    GLint target_height = (GLint)roundf(target_size.y);
                    GLint source_top = command->has_target ? top : target_height - bottom;
                    GLint source_bottom = command->has_target ? bottom : target_height - top;
                    GLint destination_top = command->has_target ? top : bottom;
                    GLint destination_bottom = command->has_target ? bottom : top;
                    glBlitFramebuffer(left, source_top, right, source_bottom, left + offset_x, destination_top + offset_y, right + offset_x, destination_bottom + offset_y, GL_COLOR_BUFFER_BIT, GL_NEAREST);
                }
                framebuffer_is_bound = false;
            } break;
            case GPU_Command_Kind_READ: {
                V4 area = command->draw.rectangle;
                V4 area_rounded = { .x = floorf(area.x), .y = floorf(area.y), .z = ceilf(area.z), .w = ceilf(area.w) };
                GLint left = (GLint)CLAMP(area_rounded.x, 0, target_size.x);
                GLint right = (GLint)CLAMP(area_rounded.z, 0, target_size.x);
                GLint top = (GLint)CLAMP(area_rounded.y, 0, target_size.y);
                GLint bottom = (GLint)CLAMP(area_rounded.w, 0, target_size.y);
                bool has_area = right > left && bottom > top;
                if (has_area) glReadPixels(left, top, right - left, bottom - top, GL_RGBA, GL_UNSIGNED_BYTE, command->read_destination);
            } break;
            default: unreachable;
        }
    }
    if (bound_active_texture_unit != 0) glActiveTexture(GL_TEXTURE0);
}

static void gpu_backend_mesh_delete(Platform *platform, u32 slot) {
    GLES3_Mesh *mesh = &gles3__gpu_from_platform(platform)->meshes[slot];
    if (mesh->vertex_buffer != 0) glDeleteBuffers(1, &mesh->vertex_buffer);
    if (mesh->index_buffer != 0) glDeleteBuffers(1, &mesh->index_buffer);
    *mesh = (GLES3_Mesh){0};
}

static void gpu_backend_mesh_write(Platform *platform, u32 slot, const GPU_Mesh *mesh) {
    GLES3_GPU *gles3 = gles3__gpu_from_platform(platform);
    GLES3_Mesh *gles3_mesh = &gles3->meshes[slot];
    glGenBuffers(1, &gles3_mesh->vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, gles3_mesh->vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)mesh->vertices.size, mesh->vertices.data, GL_STATIC_DRAW);

    if (mesh->indices.size > 0) {
        glGenBuffers(1, &gles3_mesh->index_buffer);
        glBindVertexArray(gles3->vertex_array);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gles3_mesh->index_buffer);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)mesh->indices.size, mesh->indices.data, GL_STATIC_DRAW);
    }
}

static void gpu_backend_texture_delete(Platform *platform, u32 slot) {
    GLES3_Texture *texture = &gles3__gpu_from_platform(platform)->textures[slot];
    if (texture->framebuffer != 0) glDeleteFramebuffers(1, &texture->framebuffer);
    if (texture->depth_buffer != 0) glDeleteRenderbuffers(1, &texture->depth_buffer);
    if (texture->texture != 0) glDeleteTextures(1, &texture->texture);
    *texture = (GLES3_Texture){0};
}

static void gpu_backend_texture_write(Platform *platform, u32 slot, const GPU_Texture *texture) {
    GLES3_Texture *gles3_texture = &gles3__gpu_from_platform(platform)->textures[slot];

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    u32 pixels_per_row = texture->pixels_per_row != 0 ? texture->pixels_per_row : texture->width;
    glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)pixels_per_row);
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
    bool is_new = gles3_texture->texture == 0;
    bool has_mipmaps = !!(texture->flags & GPU_Texture_Flag_MIPMAPS);
    if (is_new) {
        glGenTextures(1, &gles3_texture->texture);
        glBindTexture(GL_TEXTURE_2D, gles3_texture->texture);
        const void *initial_pixels = texture->pixels.size > 0 ? texture->pixels.data : 0;
        static const GLint gl_internal_format[GPU_Texture_Format_COUNT] = {
            [GPU_Texture_Format_RGBA8] = GL_RGBA8,
            [GPU_Texture_Format_R8] = GL_R8,
            [GPU_Texture_Format_RGBA16F] = GL_RGBA16F,
            [GPU_Texture_Format_RG16UI] = GL_RG16UI,
        };
        glTexImage2D(GL_TEXTURE_2D, 0, gl_internal_format[texture->format], (GLsizei)texture->width, (GLsizei)texture->height, 0, gl_format[texture->format], gl_type[texture->format], initial_pixels);

        bool is_render_target = !!(texture->flags & GPU_Texture_Flag_RENDER_TARGET);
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
        GLint minification_filter = has_mipmaps ? GL_LINEAR_MIPMAP_LINEAR : gl_filter[texture->filter];
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minification_filter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, gl_filter[texture->filter]);
        static const GLint gl_wrap[GPU_Texture_Wrap_COUNT] = {
            [GPU_Texture_Wrap_CLAMP_TO_EDGE] = GL_CLAMP_TO_EDGE,
            [GPU_Texture_Wrap_REPEAT] = GL_REPEAT,
            [GPU_Texture_Wrap_MIRRORED_REPEAT] = GL_MIRRORED_REPEAT,
        };
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, gl_wrap[texture->wrap]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, gl_wrap[texture->wrap]);
    } else {
        glBindTexture(GL_TEXTURE_2D, gles3_texture->texture);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)texture->width, (GLsizei)texture->height, gl_format[texture->format], gl_type[texture->format], texture->pixels.data);
    }
    if (has_mipmaps) glGenerateMipmap(GL_TEXTURE_2D);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
}

static void gles3__objects_make(Platform *platform) {
    GLES3_GPU *gles3 = gles3__gpu_from_platform(platform);

    glGenVertexArrays(1, &gles3->vertex_array);
    glBindVertexArray(gles3->vertex_array);

    {
        glGenTextures(2, gles3->placeholder_textures);
        for (u32 is_unsigned_integer = 0; is_unsigned_integer < 2; is_unsigned_integer += 1) {
            glBindTexture(GL_TEXTURE_2D, gles3->placeholder_textures[is_unsigned_integer]);
            if (is_unsigned_integer) {
                static const u16 unsigned_integer_pixel[2] = {0};
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RG16UI, 1, 1, 0, GL_RG_INTEGER, GL_UNSIGNED_SHORT, unsigned_integer_pixel);
            } else {
                static const u8 float_pixel[4] = {0};
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, float_pixel);
            }
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    glGenBuffers((GLsizei)GPU_Stream_Kind_COUNT, gles3->stream_buffers);

    GLint uniform_offset_alignment = 0;
    glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &uniform_offset_alignment);
    ensure(uniform_offset_alignment > 0 || gles3__context_is_lost());
    GPU_State *gpu = &platform->gpu;
    gpu->uniform_offset_alignment = (u64)uniform_offset_alignment;
    gpu->texture_target_y_direction = 1.f;

    for (u32 shader_index = 0; shader_index < gpu_shader_count; shader_index += 1) {
        const GPU_Shader *built = &gpu_shaders[shader_index];
        String stage_texts[GLES3_Shader_Stage_COUNT] = {
            [GLES3_Shader_Stage_VERTEX] = { .data = (const char *)built + built->vertex_offset, .count = built->vertex_size },
            [GLES3_Shader_Stage_FRAGMENT] = { .data = (const char *)built + built->fragment_offset, .count = built->fragment_size },
        };

        GLES3_Shader started = { .program = glCreateProgram() };
        ensure(started.program != 0);
        GLenum stage_kinds[GLES3_Shader_Stage_COUNT] = { [GLES3_Shader_Stage_VERTEX] = GL_VERTEX_SHADER, [GLES3_Shader_Stage_FRAGMENT] = GL_FRAGMENT_SHADER };
        for (GLES3_Shader_Stage stage = 0; stage < GLES3_Shader_Stage_COUNT; stage += 1) {
            GLuint stage_shader = glCreateShader(stage_kinds[stage]);
            ensure(stage_shader != 0);
            const GLchar *text = stage_texts[stage].data;
            GLint text_size = (GLint)stage_texts[stage].count;
            glShaderSource(stage_shader, 1, &text, &text_size);
            glCompileShader(stage_shader);
            glAttachShader(started.program, stage_shader);
            started.stage_shaders[stage] = stage_shader;
        }
        glLinkProgram(started.program);
        gles3->shaders[shader_index] = started;
    }

    if (BUILD_DEBUG) for (u32 shader_index = 0; shader_index < gpu_shader_count; shader_index += 1) {
        GLES3_Shader *shader = &gles3->shaders[shader_index];
        gles3__shader_finish(platform, shader);
        ensure(shader->is_ready || gles3__context_is_lost());
    }
}

static void gles3__init(Platform *platform) {
    GLES3_GPU *gles3 = gles3__gpu_from_platform(platform);
    Arena *persistent_arena = platform->persistent_arena;

    gpu__init(platform);
    gles3->shaders = arena_make(persistent_arena, gpu_shader_count, GLES3_Shader);
    gles3->meshes = arena_make(persistent_arena, (1u << GPU_MAX_MESHES_EXPONENT) + 1, GLES3_Mesh);
    gles3->textures = arena_make(persistent_arena, (1u << GPU_MAX_TEXTURES_EXPONENT) + 1, GLES3_Texture);

    gles3__objects_make(platform);
    platform->gpu.is_ready = true;
}
