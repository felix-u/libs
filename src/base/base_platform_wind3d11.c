#define BASE_PLATFORM_WIND3D11

META(shader_language = hlsl)

#include "base/base_platform_windows_common.c"

// https://learn.microsoft.com/en-us/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format
enum {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R32G32B32A32_UINT = 3,
    DXGI_FORMAT_R32G32B32_FLOAT = 6,
    DXGI_FORMAT_R32G32B32_UINT = 7,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R32G32_FLOAT = 16,
    DXGI_FORMAT_R32G32_UINT = 17,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_UINT = 36,
    DXGI_FORMAT_R32_FLOAT = 41,
    DXGI_FORMAT_R32_UINT = 42,
    DXGI_FORMAT_D24_UNORM_S8_UINT = 45,
    DXGI_FORMAT_R16_UINT = 57,
    DXGI_FORMAT_R8_UNORM = 61,
};

// https://learn.microsoft.com/en-us/windows/win32/direct3ddxgi/d3d10-graphics-reference-dxgi
enum {
    DXGI_USAGE_RENDER_TARGET_OUTPUT = 0x00000020,
    DXGI_SCALING_NONE = 1,
    DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL = 3,
    DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT = 64,
    DXGI_MWA_NO_WINDOW_CHANGES = 1 << 0,
    DXGI_MWA_NO_ALT_ENTER = 1 << 1,
    DXGI_ERROR_DEVICE_REMOVED = (long)0x887A0005,
    DXGI_ERROR_DEVICE_RESET = (long)0x887A0007,
};

typedef struct {
    unsigned Count;
    unsigned Quality;
} DXGI_SAMPLE_DESC;
typedef struct {
    unsigned Width;
    unsigned Height;
    unsigned Format;
    int Stereo;
    DXGI_SAMPLE_DESC SampleDesc;
    unsigned BufferUsage;
    unsigned BufferCount;
    unsigned Scaling;
    unsigned SwapEffect;
    unsigned AlphaMode;
    unsigned Flags;
} DXGI_SWAP_CHAIN_DESC1;
typedef struct {
    long left;
    long top;
    long right;
    long bottom;
} D3D11_RECT;
typedef struct {
    unsigned DirtyRectsCount;
    D3D11_RECT *pDirtyRects;
    D3D11_RECT *pScrollRect;
    void *pScrollOffset;
} DXGI_PRESENT_PARAMETERS;

typedef struct IDXGIAdapter { // https://learn.microsoft.com/en-us/windows/win32/api/dxgi/nn-dxgi-idxgiadapter
    const struct {
        void *QueryInterface, *AddRef, *Release, *SetPrivateData, *SetPrivateDataInterface, *GetPrivateData;
        long (*GetParent)(void *self, const GUID *interface_id, void **parent);
    } *lpVtbl;
} IDXGIAdapter;
typedef struct IDXGIDevice { // https://learn.microsoft.com/en-us/windows/win32/api/dxgi/nn-dxgi-idxgidevice
    const struct {
        void *QueryInterface, *AddRef, *Release, *SetPrivateData, *SetPrivateDataInterface, *GetPrivateData, *GetParent;
        long (*GetAdapter)(void *self, IDXGIAdapter **adapter);
    } *lpVtbl;
} IDXGIDevice;
typedef struct IDXGIFactory2 { // https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_2/nn-dxgi1_2-idxgifactory2
    const struct {
        void *QueryInterface, *AddRef, *Release, *SetPrivateData, *SetPrivateDataInterface, *GetPrivateData, *GetParent, *EnumAdapters;
        long (*MakeWindowAssociation)(void *self, void *window, unsigned flags);
        void *GetWindowAssociation, *CreateSwapChain, *CreateSoftwareAdapter, *EnumAdapters1, *IsCurrent, *IsWindowedStereoEnabled;
        long (*CreateSwapChainForHwnd)(void *self, void *device, void *window, const DXGI_SWAP_CHAIN_DESC1 *description, const void *fullscreen_description, void *restrict_to_output, void **swap_chain);
    } *lpVtbl;
} IDXGIFactory2;
typedef struct IDXGISwapChain2 { // https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_3/nn-dxgi1_3-idxgiswapchain2
    const struct {
        void *QueryInterface, *AddRef, *Release, *SetPrivateData, *SetPrivateDataInterface, *GetPrivateData, *GetParent, *GetDevice;
        long (*Present)(void *self, unsigned sync_interval, unsigned flags);
        long (*GetBuffer)(void *self, unsigned buffer, const GUID *interface_id, void **surface);
        void *SetFullscreenState, *GetFullscreenState, *GetDesc;
        long (*ResizeBuffers)(void *self, unsigned buffer_count, unsigned width, unsigned height, unsigned format, unsigned flags);
        void *ResizeTarget, *GetContainingOutput, *GetFrameStatistics, *GetLastPresentCount, *GetDesc1, *GetFullscreenDesc, *GetHwnd, *GetCoreWindow;
        long (*Present1)(void *self, unsigned sync_interval, unsigned flags, const DXGI_PRESENT_PARAMETERS *parameters);
        void *IsTemporaryMonoSupported;
        void *GetRestrictToOutput, *SetBackgroundColor, *GetBackgroundColor, *SetRotation, *GetRotation, *SetSourceSize, *GetSourceSize, *SetMaximumFrameLatency, *GetMaximumFrameLatency;
        void *(*GetFrameLatencyWaitableObject)(void *self);
    } *lpVtbl;
} IDXGISwapChain2;

// https://learn.microsoft.com/en-us/windows/win32/direct3d11/d3d11-graphics-reference-d3d11
enum {
    D3D_DRIVER_TYPE_HARDWARE = 1,
    D3D_DRIVER_TYPE_WARP = 5,
    D3D_FEATURE_LEVEL_11_0 = 0xb000,
    D3D_FEATURE_LEVEL_11_1 = 0xb100,
    D3D11_SDK_VERSION = 7,
    D3D11_CREATE_DEVICE_SINGLETHREADED = 0x1,
    D3D11_CREATE_DEVICE_DEBUG = 0x2,
    D3D11_FEATURE_D3D11_OPTIONS = 5,
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3,
    D3D11_BIND_VERTEX_BUFFER = 0x1,
    D3D11_BIND_INDEX_BUFFER = 0x2,
    D3D11_BIND_CONSTANT_BUFFER = 0x4,
    D3D11_BIND_SHADER_RESOURCE = 0x8,
    D3D11_BIND_RENDER_TARGET = 0x20,
    D3D11_BIND_DEPTH_STENCIL = 0x40,
    D3D11_CPU_ACCESS_WRITE = 0x10000,
    D3D11_CPU_ACCESS_READ = 0x20000,
    D3D11_RESOURCE_MISC_GENERATE_MIPS = 0x1,
    D3D11_MAP_READ = 1,
    D3D11_MAP_WRITE_DISCARD = 4,
    D3D11_CLEAR_DEPTH = 0x1,
    D3D11_CLEAR_STENCIL = 0x2,
    D3D11_PRIMITIVE_TOPOLOGY_POINTLIST = 1,
    D3D11_PRIMITIVE_TOPOLOGY_LINELIST = 2,
    D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST = 4,
    D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP = 5,
    D3D11_INPUT_PER_VERTEX_DATA = 0,
    D3D11_INPUT_PER_INSTANCE_DATA = 1,
    D3D11_BLEND_ZERO = 1,
    D3D11_BLEND_ONE = 2,
    D3D11_BLEND_SRC_ALPHA = 5,
    D3D11_BLEND_INV_SRC_ALPHA = 6,
    D3D11_BLEND_OP_ADD = 1,
    D3D11_COLOR_WRITE_ENABLE_ALPHA = 0x8,
    D3D11_COLOR_WRITE_ENABLE_ALL = 0xf,
    D3D11_COMPARISON_NEVER = 1,
    D3D11_COMPARISON_LESS = 2,
    D3D11_COMPARISON_LESS_EQUAL = 4,
    D3D11_COMPARISON_ALWAYS = 8,
    D3D11_FILL_SOLID = 3,
    D3D11_CULL_NONE = 1,
    D3D11_CULL_FRONT = 2,
    D3D11_CULL_BACK = 3,
    D3D11_FILTER_MIP_LINEAR = 0x1,
    D3D11_FILTER_MAG_LINEAR = 0x4,
    D3D11_FILTER_MIN_LINEAR = 0x10,
    D3D11_TEXTURE_ADDRESS_WRAP = 1,
    D3D11_TEXTURE_ADDRESS_MIRROR = 2,
    D3D11_TEXTURE_ADDRESS_CLAMP = 3,
    D3D11_MESSAGE_SEVERITY_WARNING = 2,
};
#define D3D11_FLOAT32_MAX 3.402823466e+38f

typedef struct {
    unsigned left;
    unsigned top;
    unsigned front;
    unsigned right;
    unsigned bottom;
    unsigned back;
} D3D11_BOX;
typedef struct {
    float TopLeftX;
    float TopLeftY;
    float Width;
    float Height;
    float MinDepth;
    float MaxDepth;
} D3D11_VIEWPORT;
typedef struct {
    unsigned ByteWidth;
    unsigned Usage;
    unsigned BindFlags;
    unsigned CPUAccessFlags;
    unsigned MiscFlags;
    unsigned StructureByteStride;
} D3D11_BUFFER_DESC;
typedef struct {
    unsigned Width;
    unsigned Height;
    unsigned MipLevels;
    unsigned ArraySize;
    unsigned Format;
    DXGI_SAMPLE_DESC SampleDesc;
    unsigned Usage;
    unsigned BindFlags;
    unsigned CPUAccessFlags;
    unsigned MiscFlags;
} D3D11_TEXTURE2D_DESC;
typedef struct {
    const void *pSysMem;
    unsigned SysMemPitch;
    unsigned SysMemSlicePitch;
} D3D11_SUBRESOURCE_DATA;
typedef struct {
    void *pData;
    unsigned RowPitch;
    unsigned DepthPitch;
} D3D11_MAPPED_SUBRESOURCE;
typedef struct {
    const char *SemanticName;
    unsigned SemanticIndex;
    unsigned Format;
    unsigned InputSlot;
    unsigned AlignedByteOffset;
    unsigned InputSlotClass;
    unsigned InstanceDataStepRate;
} D3D11_INPUT_ELEMENT_DESC;
typedef struct {
    unsigned Filter;
    unsigned AddressU;
    unsigned AddressV;
    unsigned AddressW;
    float MipLODBias;
    unsigned MaxAnisotropy;
    unsigned ComparisonFunc;
    float BorderColor[4];
    float MinLOD;
    float MaxLOD;
} D3D11_SAMPLER_DESC;
typedef struct {
    int BlendEnable;
    unsigned SrcBlend;
    unsigned DestBlend;
    unsigned BlendOp;
    unsigned SrcBlendAlpha;
    unsigned DestBlendAlpha;
    unsigned BlendOpAlpha;
    unsigned char RenderTargetWriteMask;
} D3D11_RENDER_TARGET_BLEND_DESC;
typedef struct {
    int AlphaToCoverageEnable;
    int IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
} D3D11_BLEND_DESC;
typedef struct {
    unsigned StencilFailOp;
    unsigned StencilDepthFailOp;
    unsigned StencilPassOp;
    unsigned StencilFunc;
} D3D11_DEPTH_STENCILOP_DESC;
typedef struct {
    int DepthEnable;
    unsigned DepthWriteMask;
    unsigned DepthFunc;
    int StencilEnable;
    unsigned char StencilReadMask;
    unsigned char StencilWriteMask;
    D3D11_DEPTH_STENCILOP_DESC FrontFace;
    D3D11_DEPTH_STENCILOP_DESC BackFace;
} D3D11_DEPTH_STENCIL_DESC;
typedef struct {
    unsigned FillMode;
    unsigned CullMode;
    int FrontCounterClockwise;
    int DepthBias;
    float DepthBiasClamp;
    float SlopeScaledDepthBias;
    int DepthClipEnable;
    int ScissorEnable;
    int MultisampleEnable;
    int AntialiasedLineEnable;
} D3D11_RASTERIZER_DESC;
typedef struct {
    int OutputMergerLogicOp;
    int UAVOnlyRenderingForcedSampleCount;
    int DiscardAPIsSeenByDriver;
    int FlagsForUpdateAndCopySeenByDriver;
    int ClearView;
    int CopyWithOverlap;
    int ConstantBufferPartialUpdate;
    int ConstantBufferOffsetting;
    int MapNoOverwriteOnDynamicConstantBuffer;
    int MapNoOverwriteOnDynamicBufferSRV;
    int MultisampleRTVWithForcedSampleCountOne;
    int SAD4ShaderInstructions;
    int ExtendedDoublesShaderInstructions;
    int ExtendedResourceSharing;
} D3D11_FEATURE_DATA_D3D11_OPTIONS;
typedef struct {
    unsigned Category;
    unsigned Severity;
    unsigned ID;
    const char *pDescription;
    size_t DescriptionByteLength;
} D3D11_MESSAGE;

typedef struct ID3D11Device { // https://learn.microsoft.com/en-us/windows/win32/api/d3d11/nn-d3d11-id3d11device
    const struct {
        long (*QueryInterface)(void *self, const GUID *interface_id, void **object);
        void *AddRef, *Release;
        long (*CreateBuffer)(void *self, const D3D11_BUFFER_DESC *description, const D3D11_SUBRESOURCE_DATA *initial_data, void **buffer);
        void *CreateTexture1D;
        long (*CreateTexture2D)(void *self, const D3D11_TEXTURE2D_DESC *description, const D3D11_SUBRESOURCE_DATA *initial_data, void **texture);
        void *CreateTexture3D;
        long (*CreateShaderResourceView)(void *self, void *resource, const void *description, void **view);
        void *CreateUnorderedAccessView;
        long (*CreateRenderTargetView)(void *self, void *resource, const void *description, void **view);
        long (*CreateDepthStencilView)(void *self, void *resource, const void *description, void **view);
        long (*CreateInputLayout)(void *self, const D3D11_INPUT_ELEMENT_DESC *elements, unsigned element_count, const void *vertex_bytecode, size_t vertex_bytecode_size, void **input_layout);
        long (*CreateVertexShader)(void *self, const void *bytecode, size_t bytecode_size, void *class_linkage, void **shader);
        void *CreateGeometryShader, *CreateGeometryShaderWithStreamOutput;
        long (*CreatePixelShader)(void *self, const void *bytecode, size_t bytecode_size, void *class_linkage, void **shader);
        void *CreateHullShader, *CreateDomainShader, *CreateComputeShader, *CreateClassLinkage;
        long (*CreateBlendState)(void *self, const D3D11_BLEND_DESC *description, void **state);
        long (*CreateDepthStencilState)(void *self, const D3D11_DEPTH_STENCIL_DESC *description, void **state);
        long (*CreateRasterizerState)(void *self, const D3D11_RASTERIZER_DESC *description, void **state);
        long (*CreateSamplerState)(void *self, const D3D11_SAMPLER_DESC *description, void **state);
        void *CreateQuery, *CreatePredicate, *CreateCounter, *CreateDeferredContext, *OpenSharedResource, *CheckFormatSupport, *CheckMultisampleQualityLevels, *CheckCounterInfo;
        void *CheckCounter;
        long (*CheckFeatureSupport)(void *self, unsigned feature, void *data, unsigned data_size);
        void *GetPrivateData, *SetPrivateData, *SetPrivateDataInterface, *GetFeatureLevel, *GetCreationFlags;
        long (*GetDeviceRemovedReason)(void *self);
    } *lpVtbl;
} ID3D11Device;
typedef struct ID3D11DeviceContext1 { // https://learn.microsoft.com/en-us/windows/win32/api/d3d11_1/nn-d3d11_1-id3d11devicecontext1
    const struct {
        void *QueryInterface, *AddRef, *Release, *GetDevice, *GetPrivateData, *SetPrivateData, *SetPrivateDataInterface, *VSSetConstantBuffers;
        void (*PSSetShaderResources)(void *self, unsigned start_slot, unsigned view_count, void *const *views);
        void (*PSSetShader)(void *self, void *shader, void *const *class_instances, unsigned class_instance_count);
        void (*PSSetSamplers)(void *self, unsigned start_slot, unsigned sampler_count, void *const *samplers);
        void (*VSSetShader)(void *self, void *shader, void *const *class_instances, unsigned class_instance_count);
        void *DrawIndexed, *Draw;
        long (*Map)(void *self, void *resource, unsigned subresource, unsigned map_type, unsigned flags, D3D11_MAPPED_SUBRESOURCE *mapped);
        void (*Unmap)(void *self, void *resource, unsigned subresource);
        void *PSSetConstantBuffers;
        void (*IASetInputLayout)(void *self, void *input_layout);
        void (*IASetVertexBuffers)(void *self, unsigned start_slot, unsigned buffer_count, void *const *buffers, const unsigned *strides, const unsigned *offsets);
        void (*IASetIndexBuffer)(void *self, void *buffer, unsigned format, unsigned offset);
        void (*DrawIndexedInstanced)(void *self, unsigned index_count, unsigned instance_count, unsigned start_index, int base_vertex, unsigned start_instance);
        void (*DrawInstanced)(void *self, unsigned vertex_count, unsigned instance_count, unsigned start_vertex, unsigned start_instance);
        void *GSSetConstantBuffers, *GSSetShader;
        void (*IASetPrimitiveTopology)(void *self, unsigned topology);
        void (*VSSetShaderResources)(void *self, unsigned start_slot, unsigned view_count, void *const *views);
        void (*VSSetSamplers)(void *self, unsigned start_slot, unsigned sampler_count, void *const *samplers);
        void *Begin, *End, *GetData, *SetPredication, *GSSetShaderResources, *GSSetSamplers;
        void (*OMSetRenderTargets)(void *self, unsigned view_count, void *const *target_views, void *depth_view);
        void *OMSetRenderTargetsAndUnorderedAccessViews;
        void (*OMSetBlendState)(void *self, void *state, const float *blend_factor, unsigned sample_mask);
        void (*OMSetDepthStencilState)(void *self, void *state, unsigned stencil_reference);
        void *SOSetTargets, *DrawAuto, *DrawIndexedInstancedIndirect, *DrawInstancedIndirect, *Dispatch, *DispatchIndirect;
        void (*RSSetState)(void *self, void *state);
        void (*RSSetViewports)(void *self, unsigned viewport_count, const D3D11_VIEWPORT *viewports);
        void (*RSSetScissorRects)(void *self, unsigned rectangle_count, const D3D11_RECT *rectangles);
        void (*CopySubresourceRegion)(void *self, void *destination, unsigned destination_subresource, unsigned x, unsigned y, unsigned z, void *source, unsigned source_subresource, const D3D11_BOX *source_box);
        void *CopyResource;
        void (*UpdateSubresource)(void *self, void *destination, unsigned destination_subresource, const D3D11_BOX *box, const void *data, unsigned row_pitch, unsigned depth_pitch);
        void *CopyStructureCount;
        void (*ClearRenderTargetView)(void *self, void *view, const float *color);
        void *ClearUnorderedAccessViewUint, *ClearUnorderedAccessViewFloat;
        void (*ClearDepthStencilView)(void *self, void *view, unsigned flags, float depth, unsigned char stencil);
        void (*GenerateMips)(void *self, void *view);
        void *SetResourceMinLOD, *GetResourceMinLOD, *ResolveSubresource, *ExecuteCommandList, *HSSetShaderResources, *HSSetShader, *HSSetSamplers, *HSSetConstantBuffers;
        void *DSSetShaderResources, *DSSetShader, *DSSetSamplers, *DSSetConstantBuffers, *CSSetShaderResources, *CSSetUnorderedAccessViews, *CSSetShader, *CSSetSamplers;
        void *CSSetConstantBuffers, *VSGetConstantBuffers, *PSGetShaderResources, *PSGetShader, *PSGetSamplers, *VSGetShader, *PSGetConstantBuffers, *IAGetInputLayout, *IAGetVertexBuffers;
        void *IAGetIndexBuffer, *GSGetConstantBuffers, *GSGetShader, *IAGetPrimitiveTopology, *VSGetShaderResources, *VSGetSamplers, *GetPredication, *GSGetShaderResources, *GSGetSamplers;
        void *OMGetRenderTargets, *OMGetRenderTargetsAndUnorderedAccessViews, *OMGetBlendState, *OMGetDepthStencilState, *SOGetTargets, *RSGetState, *RSGetViewports, *RSGetScissorRects;
        void *HSGetShaderResources, *HSGetShader, *HSGetSamplers, *HSGetConstantBuffers, *DSGetShaderResources, *DSGetShader, *DSGetSamplers, *DSGetConstantBuffers, *CSGetShaderResources;
        void *CSGetUnorderedAccessViews, *CSGetShader, *CSGetSamplers, *CSGetConstantBuffers;
        void (*ClearState)(void *self);
        void (*Flush)(void *self);
        void *GetType, *GetContextFlags, *FinishCommandList, *CopySubresourceRegion1, *UpdateSubresource1, *DiscardResource, *DiscardView;
        void (*VSSetConstantBuffers1)(void *self, unsigned start_slot, unsigned buffer_count, void *const *buffers, const unsigned *first_constants, const unsigned *constant_counts);
        void *HSSetConstantBuffers1, *DSSetConstantBuffers1, *GSSetConstantBuffers1;
        void (*PSSetConstantBuffers1)(void *self, unsigned start_slot, unsigned buffer_count, void *const *buffers, const unsigned *first_constants, const unsigned *constant_counts);
        void *CSSetConstantBuffers1, *VSGetConstantBuffers1, *HSGetConstantBuffers1, *DSGetConstantBuffers1, *GSGetConstantBuffers1, *PSGetConstantBuffers1, *CSGetConstantBuffers1, *SwapDeviceContextState;
        void (*ClearView)(void *self, void *view, const float *color, const D3D11_RECT *rectangles, unsigned rectangle_count);
    } *lpVtbl;
} ID3D11DeviceContext1;
typedef struct ID3D11InfoQueue { // https://learn.microsoft.com/en-us/windows/win32/api/d3d11sdklayers/nn-d3d11sdklayers-id3d11infoqueue
    const struct {
        void *QueryInterface, *AddRef, *Release, *SetMessageCountLimit;
        void (*ClearStoredMessages)(void *self);
        long (*GetMessage)(void *self, u64 message_index, D3D11_MESSAGE *message, size_t *message_size);
        void *GetNumMessagesAllowedByStorageFilter, *GetNumMessagesDeniedByStorageFilter, *GetNumStoredMessages;
        u64 (*GetNumStoredMessagesAllowedByRetrievalFilter)(void *self);
    } *lpVtbl;
} ID3D11InfoQueue;

META(link = "D3d11")
long D3D11CreateDevice(void *adapter, unsigned driver_type, void *software, unsigned flags, const unsigned *feature_levels, unsigned feature_level_count, unsigned sdk_version, ID3D11Device **device, unsigned *feature_level, void **context);


enum { D3D11_FRAME_WAIT_MILLISECONDS_MAX = 1000 };

typedef enum {
    D3D11_Input_Slot_VERTEX,
    D3D11_Input_Slot_INSTANCE,

    D3D11_Input_Slot_COUNT,
} D3D11_Input_Slot;

typedef struct {
    void *vertex_shader;
    void *pixel_shader;
    void *input_layout;
} D3D11_Shader;

typedef struct {
    void *vertex_buffer;
    void *index_buffer;
} D3D11_Mesh;

typedef struct {
    void *texture;
    void *shader_view;
    void *sampler;
    void *target_view;
    void *depth_view;
} D3D11_Texture;

typedef struct {
    ID3D11Device *device;
    ID3D11DeviceContext1 *context;
    ID3D11InfoQueue *info_queue;
    IDXGISwapChain2 *swap_chain;
    void *frame_latency_waitable;
    bool present_must_be_waited_for;

    Thread hardware_device_thread;
    ID3D11Device *hardware_device;
    void *hardware_context;
    u32 hardware_device_is_ready;

    void *window;
    void *window_texture;
    void *window_target_view;
    void *window_depth_view;
    u32 window_width;
    u32 window_height;

    void *blend_states[GPU_Blend_Mode_COUNT][2];
    void *depth_states[GPU_Depth_Test_COUNT][2];
    void *rasterizer_states[GPU_Cull_Mode_COUNT];
    void *sampler_without_texture;

    void *stream_buffers[GPU_Stream_Kind_COUNT];
    u64 stream_buffer_sizes[GPU_Stream_Kind_COUNT];

    D3D11_Shader *shaders;
    D3D11_Mesh *meshes;
    D3D11_Texture *textures;
} D3D11_GPU;

static void d3d11__objects_release(void **objects, u64 object_count) {
    for (u64 i = 0; i < object_count; i += 1) {
        Win32_COM_Unknown *object = objects[i];
        if (object != 0) object->methods->Release(object);
        objects[i] = 0;
    }
}

struct Platform_Implementation {
    Platform base;
    D3D11_GPU d3d11;
};

static bool d3d11__device_is_lost(const D3D11_GPU *d3d11) {
    return d3d11->device->lpVtbl->GetDeviceRemovedReason(d3d11->device) < 0;
}

static void *d3d11__depth_view_make(const D3D11_GPU *d3d11, u32 width, u32 height) {
    void *depth_view = 0;
    D3D11_TEXTURE2D_DESC description = {
        .Width = width,
        .Height = height,
        .MipLevels = 1,
        .ArraySize = 1,
        .Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
        .SampleDesc.Count = 1,
        .Usage = D3D11_USAGE_DEFAULT,
        .BindFlags = D3D11_BIND_DEPTH_STENCIL,
    };
    void *depth_texture = 0;
    bool ok = d3d11->device->lpVtbl->CreateTexture2D(d3d11->device, &description, 0, &depth_texture) >= 0;
    ok = ok && d3d11->device->lpVtbl->CreateDepthStencilView(d3d11->device, depth_texture, 0, &depth_view) >= 0;
    ensure(ok || d3d11__device_is_lost(d3d11));
    d3d11__objects_release(&depth_texture, 1);
    return depth_view;
}

static D3D11_GPU *d3d11__gpu_from_platform(Platform *platform) {
    return &((Platform_Implementation *)platform)->d3d11;
}

static void gpu_backend_commands_draw(Platform *platform) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    ID3D11DeviceContext1 *context = d3d11->context;
    V2 window_size = { .x = roundf(platform->frame.window_size.x), .y = roundf(platform->frame.window_size.y) };

    u32 window_width = (u32)window_size.x;
    u32 window_height = (u32)window_size.y;
    bool window_size_changed = window_width != d3d11->window_width || window_height != d3d11->window_height;
    if (window_size_changed) {
        context->lpVtbl->OMSetRenderTargets(context, 0, 0, 0);
        d3d11__objects_release(&d3d11->window_depth_view, 1);
        d3d11__objects_release(&d3d11->window_target_view, 1);
        d3d11__objects_release(&d3d11->window_texture, 1);
        long result = d3d11->swap_chain->lpVtbl->ResizeBuffers(d3d11->swap_chain, 0, window_width, window_height, DXGI_FORMAT_UNKNOWN, DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT);
        ensure(result >= 0 || d3d11__device_is_lost(d3d11));
        d3d11->window_width = window_width;
        d3d11->window_height = window_height;
    }
    if (d3d11->window_texture == 0) {
        static const GUID IID_ID3D11Texture2D = { 0x6f15aaf2, 0xd208, 0x4e89, { 0x9a, 0xb4, 0x48, 0x95, 0x35, 0xd3, 0x4f, 0x9c } };
        bool ok = d3d11->swap_chain->lpVtbl->GetBuffer(d3d11->swap_chain, 0, &IID_ID3D11Texture2D, &d3d11->window_texture) >= 0;
        ok = ok && d3d11->device->lpVtbl->CreateRenderTargetView(d3d11->device, d3d11->window_texture, 0, &d3d11->window_target_view) >= 0;
        ensure(ok || d3d11__device_is_lost(d3d11));
    }

    GPU_State *gpu = &platform->gpu;
    for (GPU_Stream_Kind kind = 0; kind < GPU_Stream_Kind_COUNT; kind += 1) {
        GPU_Stream *stream = &gpu->streams[kind];
        if (stream->size > d3d11->stream_buffer_sizes[kind]) {
            enum { STREAM_BUFFER_SIZE_MIN = 1 << 16, DOUBLED_COUNT_MAX = 32 };
            u64 buffer_size = MAX(d3d11->stream_buffer_sizes[kind], STREAM_BUFFER_SIZE_MIN);
            for (u32 doubled_count = 0; doubled_count < DOUBLED_COUNT_MAX && buffer_size < stream->size; doubled_count += 1) buffer_size *= 2;
            ensure(buffer_size <= UINT32_MAX);

            d3d11__objects_release(&d3d11->stream_buffers[kind], 1);
            static const unsigned stream_bind_flags[GPU_Stream_Kind_COUNT] = {
                [GPU_Stream_Kind_VERTEX] = D3D11_BIND_VERTEX_BUFFER,
                [GPU_Stream_Kind_INDEX] = D3D11_BIND_INDEX_BUFFER,
                [GPU_Stream_Kind_UNIFORM] = D3D11_BIND_CONSTANT_BUFFER,
            };
            D3D11_BUFFER_DESC description = {
                .ByteWidth = (unsigned)buffer_size,
                .Usage = D3D11_USAGE_DYNAMIC,
                .BindFlags = stream_bind_flags[kind],
                .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
            };
            long result = d3d11->device->lpVtbl->CreateBuffer(d3d11->device, &description, 0, &d3d11->stream_buffers[kind]);
            ensure(result >= 0 || d3d11__device_is_lost(d3d11));
            d3d11->stream_buffer_sizes[kind] = buffer_size;
        }

        bool has_stream = stream->size > 0 && d3d11->stream_buffers[kind] != 0;
        if (has_stream) {
            D3D11_MAPPED_SUBRESOURCE mapped = {0};
            bool map_ok = context->lpVtbl->Map(context, d3d11->stream_buffers[kind], 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped) >= 0;
            ensure(map_ok || d3d11__device_is_lost(d3d11));
            if (map_ok) {
                memcpy(mapped.pData, stream->data, size_t_from_u64(stream->size));
                context->lpVtbl->Unmap(context, d3d11->stream_buffers[kind], 0);
            }
            gpu->stats.bytes_uploaded += stream->size;
        }
    }

    bool window_needs_depth = false;
    for (u64 command_index = 0; command_index < gpu->command_count; command_index += 1) {
        const GPU_Command *command = &gpu->commands[command_index];
        bool draw_uses_window_depth = command->kind == GPU_Command_Kind_DRAW && !command->has_target && command->draw.depth_test != GPU_Depth_Test_NONE;
        window_needs_depth = window_needs_depth || draw_uses_window_depth;
    }
    if (window_needs_depth && d3d11->window_depth_view == 0) d3d11->window_depth_view = d3d11__depth_view_make(d3d11, window_width, window_height);

    bool target_is_bound = false;
    void *bound_target_view = 0;
    const D3D11_Shader *bound_shader = 0;
    void *bound_blend_state = 0;
    void *bound_depth_state = 0;
    void *bound_rasterizer_state = 0;
    u32 bound_topology = 0;
    D3D11_RECT bound_scissor = {0};
    void *bound_views[GPU_MAX_TEXTURES_PER_DRAW] = {0};
    void *bound_samplers[GPU_MAX_TEXTURES_PER_DRAW] = {0};
    u64 command_count = gpu->command_count;
    for (u64 command_index = 0; command_index < command_count; command_index += 1) {
        const GPU_Command *command = &gpu->commands[command_index];

        void *target_texture = d3d11->window_texture;
        void *target_view = d3d11->window_target_view;
        void *target_depth_view = d3d11->window_depth_view;
        V2 target_size = window_size;
        if (command->has_target) {
            const D3D11_Texture *target = &d3d11->textures[command->target_slot];
            target_texture = target->texture;
            target_view = target->target_view;
            target_depth_view = target->depth_view;
            const GPU_Cached_Texture *cached = &gpu->textures[command->target_slot];
            target_size = (V2){ .x = (f32)cached->width, .y = (f32)cached->height };
        }

        switch (command->kind) {
            case GPU_Command_Kind_CLEAR: {
                V4 color = {0};
                colour_float_from_packed(command->clear_color, (f32 *)&color);
                if (!command->has_target) color.w = 1;
                V4 clip = command->draw.clip;
                bool has_clip = !!memcmp(&clip, &(V4){0}, sizeof clip);
                if (target_view != 0 && has_clip) {
                    D3D11_RECT cleared = { .left = (long)clip.x, .top = (long)clip.y, .right = (long)clip.z, .bottom = (long)clip.w };
                    context->lpVtbl->ClearView(context, target_view, &color.x, &cleared, 1);
                }
                if (target_view != 0 && !has_clip) context->lpVtbl->ClearRenderTargetView(context, target_view, &color.x);
                if (target_depth_view != 0) context->lpVtbl->ClearDepthStencilView(context, target_depth_view, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);
            } break;
            case GPU_Command_Kind_DRAW: {
                if (!target_is_bound || target_view != bound_target_view) {
                    memset(bound_views, 0, sizeof bound_views);
                    context->lpVtbl->VSSetShaderResources(context, 0, GPU_MAX_TEXTURES_PER_DRAW, bound_views);
                    context->lpVtbl->PSSetShaderResources(context, 0, GPU_MAX_TEXTURES_PER_DRAW, bound_views);
                    context->lpVtbl->OMSetRenderTargets(context, 1, &target_view, target_depth_view);
                    D3D11_VIEWPORT viewport = { .Width = target_size.x, .Height = target_size.y, .MaxDepth = 1 };
                    context->lpVtbl->RSSetViewports(context, 1, &viewport);
                    target_is_bound = true;
                    bound_target_view = target_view;
                }

                const GPU_Draw *draw = &command->draw;
                const D3D11_Shader *shader = &d3d11->shaders[draw->shader - gpu_shaders];
                if (shader != bound_shader) {
                    context->lpVtbl->IASetInputLayout(context, shader->input_layout);
                    context->lpVtbl->VSSetShader(context, shader->vertex_shader, 0, 0);
                    context->lpVtbl->PSSetShader(context, shader->pixel_shader, 0, 0);
                    bound_shader = shader;
                    gpu->stats.program_changes += 1;
                }

                void *blend_state = d3d11->blend_states[draw->blend_mode][command->has_target];
                if (blend_state != bound_blend_state) context->lpVtbl->OMSetBlendState(context, blend_state, 0, UINT32_MAX);
                bound_blend_state = blend_state;

                void *depth_state = d3d11->depth_states[draw->depth_test][draw->depth_write];
                if (depth_state != bound_depth_state) context->lpVtbl->OMSetDepthStencilState(context, depth_state, 0);
                bound_depth_state = depth_state;

                void *rasterizer_state = d3d11->rasterizer_states[draw->cull_mode];
                if (rasterizer_state != bound_rasterizer_state) context->lpVtbl->RSSetState(context, rasterizer_state);
                bound_rasterizer_state = rasterizer_state;

                static const u32 d3d11_topology[GPU_Topology_COUNT] = {
                    [GPU_Topology_TRIANGLES] = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST,
                    [GPU_Topology_TRIANGLE_STRIP] = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP,
                    [GPU_Topology_LINES] = D3D11_PRIMITIVE_TOPOLOGY_LINELIST,
                    [GPU_Topology_POINTS] = D3D11_PRIMITIVE_TOPOLOGY_POINTLIST,
                };
                u32 topology = command->has_mesh ? d3d11_topology[draw->topology] : D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
                if (topology != bound_topology) context->lpVtbl->IASetPrimitiveTopology(context, topology);
                bound_topology = topology;

                D3D11_RECT scissor = { .right = (long)target_size.x, .bottom = (long)target_size.y };
                bool has_clip = !!memcmp(&draw->clip, &(V4){0}, sizeof draw->clip);
                if (has_clip) {
                    scissor.left = (long)roundf(calc_v4_left(draw->clip));
                    long clip_width = (long)roundf(calc_v4_right(draw->clip) - calc_v4_left(draw->clip));
                    scissor.right = scissor.left + MAX(clip_width, 0);
                    scissor.bottom = (long)target_size.y - (long)roundf(target_size.y - calc_v4_bottom(draw->clip));
                    long clip_height = (long)roundf(calc_v4_bottom(draw->clip) - calc_v4_top(draw->clip));
                    scissor.top = scissor.bottom - MAX(clip_height, 0);
                }
                if (memcmp(&scissor, &bound_scissor, sizeof scissor) != 0) context->lpVtbl->RSSetScissorRects(context, 1, &scissor);
                bound_scissor = scissor;

                u32 texture_count = draw->shader->texture_count;
                void *views[GPU_MAX_TEXTURES_PER_DRAW] = {0};
                void *samplers[GPU_MAX_TEXTURES_PER_DRAW] = {0};
                for (u32 i = 0; i < texture_count; i += 1) {
                    const D3D11_Texture *texture = &d3d11->textures[command->texture_slots[i]];
                    views[i] = texture->shader_view;
                    samplers[i] = texture->sampler != 0 ? texture->sampler : d3d11->sampler_without_texture;
                }
                if (memcmp(views, bound_views, texture_count * sizeof *views) != 0) {
                    context->lpVtbl->VSSetShaderResources(context, 0, texture_count, views);
                    context->lpVtbl->PSSetShaderResources(context, 0, texture_count, views);
                    memcpy(bound_views, views, texture_count * sizeof *views);
                }
                if (memcmp(samplers, bound_samplers, texture_count * sizeof *samplers) != 0) {
                    context->lpVtbl->VSSetSamplers(context, 0, texture_count, samplers);
                    context->lpVtbl->PSSetSamplers(context, 0, texture_count, samplers);
                    memcpy(bound_samplers, samplers, texture_count * sizeof *samplers);
                }

                enum { BYTES_PER_CONSTANT = 16, UNIFORM_BLOCK_COUNT = 2 };
                void *uniform_buffer = d3d11->stream_buffers[GPU_Stream_Kind_UNIFORM];
                void *uniform_buffers[UNIFORM_BLOCK_COUNT] = { uniform_buffer, uniform_buffer };
                unsigned first_constants[UNIFORM_BLOCK_COUNT] = { (unsigned)(command->input_offset / BYTES_PER_CONSTANT), (unsigned)(command->arguments_offset / BYTES_PER_CONSTANT) };
                u64 alignment = gpu->uniform_offset_alignment;
                unsigned constant_counts[UNIFORM_BLOCK_COUNT] = {
                    (unsigned)((GPU_SHADER_INPUT_BLOCK_SIZE + alignment - 1) / alignment * alignment / BYTES_PER_CONSTANT),
                    (unsigned)((draw->arguments.size + alignment - 1) / alignment * alignment / BYTES_PER_CONSTANT),
                };
                unsigned uniform_block_count = draw->arguments.size > 0 ? 2 : 1;
                context->lpVtbl->VSSetConstantBuffers1(context, 0, uniform_block_count, uniform_buffers, first_constants, constant_counts);
                context->lpVtbl->PSSetConstantBuffers1(context, 0, uniform_block_count, uniform_buffers, first_constants, constant_counts);

                void *vertex_buffers[D3D11_Input_Slot_COUNT] = {0};
                unsigned vertex_strides[D3D11_Input_Slot_COUNT] = {0};
                unsigned vertex_offsets[D3D11_Input_Slot_COUNT] = {0};
                const GPU_Cached_Mesh *mesh = &gpu->meshes[command->mesh_slot];
                const D3D11_Mesh *d3d11_mesh = &d3d11->meshes[command->mesh_slot];
                if (command->has_mesh) {
                    vertex_buffers[D3D11_Input_Slot_VERTEX] = mesh->is_streamed ? d3d11->stream_buffers[GPU_Stream_Kind_VERTEX] : d3d11_mesh->vertex_buffer;
                    vertex_strides[D3D11_Input_Slot_VERTEX] = draw->shader->vertex_stride;
                    vertex_offsets[D3D11_Input_Slot_VERTEX] = mesh->is_streamed ? (unsigned)mesh->stream_vertices_offset : 0;
                }
                bool has_instances = draw->instances.size > 0;
                if (has_instances) {
                    vertex_buffers[D3D11_Input_Slot_INSTANCE] = d3d11->stream_buffers[GPU_Stream_Kind_VERTEX];
                    vertex_strides[D3D11_Input_Slot_INSTANCE] = draw->shader->instance_stride;
                    vertex_offsets[D3D11_Input_Slot_INSTANCE] = (unsigned)command->instances_offset;
                }
                if (shader->input_layout != 0) context->lpVtbl->IASetVertexBuffers(context, 0, (u32)D3D11_Input_Slot_COUNT, vertex_buffers, vertex_strides, vertex_offsets);

                u32 instance_count = draw->instance_count;
                if (instance_count == 0) instance_count = has_instances ? (u32)(draw->instances.size / draw->shader->instance_stride) : 1;

                bool is_indexed = command->has_mesh && mesh->index_count > 0;
                if (is_indexed) {
                    static const u32 dxgi_index_format[GPU_Index_Format_COUNT] = {
                        [GPU_Index_Format_NONE] = 0,
                        [GPU_Index_Format_U16] = DXGI_FORMAT_R16_UINT,
                        [GPU_Index_Format_U32] = DXGI_FORMAT_R32_UINT,
                    };

                    void *index_buffer = mesh->is_streamed ? d3d11->stream_buffers[GPU_Stream_Kind_INDEX] : d3d11_mesh->index_buffer;
                    unsigned index_offset = mesh->is_streamed ? (unsigned)mesh->stream_indices_offset : 0;
                    context->lpVtbl->IASetIndexBuffer(context, index_buffer, dxgi_index_format[mesh->index_format], index_offset);
                    context->lpVtbl->DrawIndexedInstanced(context, mesh->index_count, instance_count, 0, 0, 0);
                } else {
                    u32 vertex_count = command->has_mesh ? (u32)(mesh->vertices_size / draw->shader->vertex_stride) : 4;
                    context->lpVtbl->DrawInstanced(context, vertex_count, instance_count, 0, 0);
                }
                gpu->stats.draw_calls += 1;
            } break;
            case GPU_Command_Kind_COPY: {
                const GPU_Cached_Texture *destination = &gpu->textures[command->copy_destination_slot];
                assert(destination->format == (command->has_target ? gpu->textures[command->target_slot].format : GPU_Texture_Format_RGBA8));
                V2 offset = command->copy_offset;
                V2 size = { .x = MIN(target_size.x, (f32)destination->width - offset.x), .y = MIN(target_size.y, (f32)destination->height - offset.y) };
                V4 area = command->draw.rectangle;
                V4 area_rounded = { .x = floorf(area.x), .y = floorf(area.y), .z = ceilf(area.z), .w = ceilf(area.w) };
                D3D11_BOX box = {
                    .left = (unsigned)CLAMP(area_rounded.x, MAX(-offset.x, 0), size.x),
                    .top = (unsigned)CLAMP(area_rounded.y, MAX(-offset.y, 0), size.y),
                    .right = (unsigned)CLAMP(area_rounded.z, MAX(-offset.x, 0), size.x),
                    .bottom = (unsigned)CLAMP(area_rounded.w, MAX(-offset.y, 0), size.y),
                    .back = 1,
                };
                void *destination_texture = d3d11->textures[command->copy_destination_slot].texture;
                bool copies = box.right > box.left && box.bottom > box.top && target_texture != 0 && destination_texture != 0;
                if (copies) context->lpVtbl->CopySubresourceRegion(context, destination_texture, 0, (unsigned)((f32)box.left + offset.x), (unsigned)((f32)box.top + offset.y), 0, target_texture, 0, &box);
            } break;
            case GPU_Command_Kind_READ: {
                V4 area = command->draw.rectangle;
                V4 area_rounded = { .x = floorf(area.x), .y = floorf(area.y), .z = ceilf(area.z), .w = ceilf(area.w) };
                D3D11_BOX box = {
                    .left = (unsigned)CLAMP(area_rounded.x, 0, target_size.x),
                    .top = (unsigned)CLAMP(area_rounded.y, 0, target_size.y),
                    .right = (unsigned)CLAMP(area_rounded.z, 0, target_size.x),
                    .bottom = (unsigned)CLAMP(area_rounded.w, 0, target_size.y),
                    .back = 1,
                };
                bool reads = box.right > box.left && box.bottom > box.top && target_texture != 0;
                if (reads) {
                    D3D11_TEXTURE2D_DESC description = {
                        .Width = box.right - box.left,
                        .Height = box.bottom - box.top,
                        .MipLevels = 1,
                        .ArraySize = 1,
                        .Format = DXGI_FORMAT_R8G8B8A8_UNORM,
                        .SampleDesc.Count = 1,
                        .Usage = D3D11_USAGE_STAGING,
                        .CPUAccessFlags = D3D11_CPU_ACCESS_READ,
                    };
                    void *staging_texture = 0;
                    bool ok = d3d11->device->lpVtbl->CreateTexture2D(d3d11->device, &description, 0, &staging_texture) >= 0;
                    D3D11_MAPPED_SUBRESOURCE mapped = {0};
                    if (ok) {
                        context->lpVtbl->CopySubresourceRegion(context, staging_texture, 0, 0, 0, 0, target_texture, 0, &box);
                        ok = context->lpVtbl->Map(context, staging_texture, 0, D3D11_MAP_READ, 0, &mapped) >= 0;
                    }
                    ensure(ok || d3d11__device_is_lost(d3d11));
                    if (ok) {
                        size_t row_size = (size_t)description.Width * sizeof(u32);
                        for (u32 y = 0; y < description.Height; y += 1) memcpy((u8 *)command->read_destination + y * row_size, (u8 *)mapped.pData + (size_t)y * mapped.RowPitch, row_size);
                        context->lpVtbl->Unmap(context, staging_texture, 0);
                    }
                    d3d11__objects_release(&staging_texture, 1);
                }
            } break;
            default: unreachable;
        }
    }
}

static void gpu_backend_mesh_delete(Platform *platform, u32 slot) {
    d3d11__objects_release((void **)&d3d11__gpu_from_platform(platform)->meshes[slot], sizeof(D3D11_Mesh) / sizeof(void *));
}

static void gpu_backend_mesh_write(Platform *platform, u32 slot, const GPU_Mesh *mesh) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    D3D11_Mesh *d3d11_mesh = &d3d11->meshes[slot];

    D3D11_BUFFER_DESC description = { .ByteWidth = (unsigned)mesh->vertices.size, .Usage = D3D11_USAGE_IMMUTABLE, .BindFlags = D3D11_BIND_VERTEX_BUFFER };
    D3D11_SUBRESOURCE_DATA data = { .pSysMem = mesh->vertices.data };
    bool ok = d3d11->device->lpVtbl->CreateBuffer(d3d11->device, &description, &data, &d3d11_mesh->vertex_buffer) >= 0;

    if (mesh->indices.size > 0) {
        description.ByteWidth = (unsigned)mesh->indices.size;
        description.BindFlags = D3D11_BIND_INDEX_BUFFER;
        data.pSysMem = mesh->indices.data;
        ok = ok && d3d11->device->lpVtbl->CreateBuffer(d3d11->device, &description, &data, &d3d11_mesh->index_buffer) >= 0;
    }
    ensure(ok || d3d11__device_is_lost(d3d11));
}

static void gpu_backend_texture_delete(Platform *platform, u32 slot) {
    d3d11__objects_release((void **)&d3d11__gpu_from_platform(platform)->textures[slot], sizeof(D3D11_Texture) / sizeof(void *));
}

static void gpu_backend_texture_write(Platform *platform, u32 slot, const GPU_Texture *texture) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    bool has_mipmaps = !!(texture->flags & GPU_Texture_Flag_MIPMAPS);

    D3D11_Texture *d3d11_texture = &d3d11->textures[slot];
    bool is_new = d3d11_texture->texture == 0;
    if (is_new) {
        ID3D11Device *device = d3d11->device;
        static const u32 dxgi_format[GPU_Texture_Format_COUNT] = {
            [GPU_Texture_Format_RGBA8] = DXGI_FORMAT_R8G8B8A8_UNORM,
            [GPU_Texture_Format_R8] = DXGI_FORMAT_R8_UNORM,
            [GPU_Texture_Format_RGBA16F] = DXGI_FORMAT_R16G16B16A16_FLOAT,
            [GPU_Texture_Format_RG16UI] = DXGI_FORMAT_R16G16_UINT,
        };
        bool is_render_target = !!(texture->flags & GPU_Texture_Flag_RENDER_TARGET);
        D3D11_TEXTURE2D_DESC description = {
            .Width = texture->width,
            .Height = texture->height,
            .MipLevels = has_mipmaps ? 0 : 1,
            .ArraySize = 1,
            .Format = dxgi_format[texture->format],
            .SampleDesc.Count = 1,
            .Usage = D3D11_USAGE_DEFAULT,
            .BindFlags = D3D11_BIND_SHADER_RESOURCE | (is_render_target || has_mipmaps ? D3D11_BIND_RENDER_TARGET : 0),
            .MiscFlags = has_mipmaps ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0,
        };
        bool ok = device->lpVtbl->CreateTexture2D(device, &description, 0, &d3d11_texture->texture) >= 0;
        ok = ok && device->lpVtbl->CreateShaderResourceView(device, d3d11_texture->texture, 0, &d3d11_texture->shader_view) >= 0;
        if (is_render_target) ok = ok && device->lpVtbl->CreateRenderTargetView(device, d3d11_texture->texture, 0, &d3d11_texture->target_view) >= 0;

        static const u32 d3d11_address_mode[GPU_Texture_Wrap_COUNT] = {
            [GPU_Texture_Wrap_CLAMP_TO_EDGE] = D3D11_TEXTURE_ADDRESS_CLAMP,
            [GPU_Texture_Wrap_REPEAT] = D3D11_TEXTURE_ADDRESS_WRAP,
            [GPU_Texture_Wrap_MIRRORED_REPEAT] = D3D11_TEXTURE_ADDRESS_MIRROR,
        };
        bool magnifies_linearly = texture->filter == GPU_Texture_Filter_LINEAR;
        bool minifies_linearly = magnifies_linearly || has_mipmaps;
        D3D11_SAMPLER_DESC sampler_description = {
            .Filter = (minifies_linearly ? D3D11_FILTER_MIN_LINEAR : 0) | (magnifies_linearly ? D3D11_FILTER_MAG_LINEAR : 0) | (has_mipmaps ? D3D11_FILTER_MIP_LINEAR : 0),
            .AddressU = d3d11_address_mode[texture->wrap],
            .AddressV = d3d11_address_mode[texture->wrap],
            .AddressW = d3d11_address_mode[texture->wrap],
            .ComparisonFunc = D3D11_COMPARISON_NEVER,
            .MaxLOD = D3D11_FLOAT32_MAX,
        };
        ok = ok && device->lpVtbl->CreateSamplerState(device, &sampler_description, &d3d11_texture->sampler) >= 0;
        ensure(ok || d3d11__device_is_lost(d3d11));

        bool has_depth_buffer = is_render_target && !!(texture->flags & GPU_Texture_Flag_DEPTH_BUFFER);
        if (has_depth_buffer) d3d11_texture->depth_view = d3d11__depth_view_make(d3d11, texture->width, texture->height);
    }

    bool writes_pixels = texture->pixels.size > 0 && d3d11_texture->shader_view != 0;
    if (writes_pixels) {
        ID3D11DeviceContext1 *context = d3d11->context;
        u32 pixels_per_row = texture->pixels_per_row != 0 ? texture->pixels_per_row : texture->width;
        D3D11_BOX box = { .right = texture->width, .bottom = texture->height, .back = 1 };
        context->lpVtbl->UpdateSubresource(context, d3d11_texture->texture, 0, &box, texture->pixels.data, pixels_per_row * gpu_texture_bytes_per_pixel[texture->format], 0);
        if (has_mipmaps) context->lpVtbl->GenerateMips(context, d3d11_texture->shader_view);
    }
}

static ID3D11Device *d3d11__device_create(u32 driver_type, void **context) {
    ID3D11Device *device = 0;
    long result = 0;
    static const u32 debug_flags[] = { BUILD_DEBUG ? D3D11_CREATE_DEVICE_DEBUG : 0, 0 };
    for (u32 attempt = 0; attempt < COUNT_OF(debug_flags) && device == 0; attempt += 1) {
        static const u32 feature_levels[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };
        result = D3D11CreateDevice(0, driver_type, 0, D3D11_CREATE_DEVICE_SINGLETHREADED | debug_flags[attempt], feature_levels, COUNT_OF(feature_levels), D3D11_SDK_VERSION, &device, 0, context);
    }
    if (device == 0) {
        const char *device_name = driver_type == D3D_DRIVER_TYPE_HARDWARE ? "the GPU" : "WARP (drawing on the CPU)";
        log_info("unable to use %s; D3D11CreateDevice() failed with 0x%x", device_name, (u32)result);
    }
    return device;
}

static void d3d11__device_use(Platform *platform, ID3D11Device *device, void *base_context) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    ensure(device != 0);
    d3d11->device = device;

    static const GUID IID_ID3D11DeviceContext1 = { 0xbb2c6faa, 0xb5fb, 0x4082, { 0x8e, 0x6b, 0x38, 0x8b, 0x8c, 0xfa, 0x90, 0xe1 } };
    long result = ((Win32_COM_Unknown *)base_context)->methods->QueryInterface(base_context, &IID_ID3D11DeviceContext1, (void **)&d3d11->context);
    ensure(result >= 0);
    d3d11__objects_release(&base_context, 1);

    D3D11_FEATURE_DATA_D3D11_OPTIONS options = {0};
    result = device->lpVtbl->CheckFeatureSupport(device, D3D11_FEATURE_D3D11_OPTIONS, &options, sizeof options);
    ensure(result >= 0 && options.ConstantBufferOffsetting);
    enum { UNIFORM_OFFSET_ALIGNMENT = 256 };
    platform->gpu.uniform_offset_alignment = UNIFORM_OFFSET_ALIGNMENT;
    platform->gpu.texture_target_y_direction = -1.f;

    if (BUILD_DEBUG) {
        static const GUID IID_ID3D11InfoQueue = { 0x6543dbb6, 0x1b48, 0x42f5, { 0xab, 0x82, 0xe9, 0x7e, 0xc7, 0x43, 0x26, 0xf6 } };
        (void)device->lpVtbl->QueryInterface(device, &IID_ID3D11InfoQueue, (void **)&d3d11->info_queue);
    }

    {
        d3d11->window_width = (u32)roundf(platform->frame.window_size.x);
        d3d11->window_height = (u32)roundf(platform->frame.window_size.y);
        enum { WINDOW_BUFFER_COUNT = 2 };
        platform->gpu.window_buffer_count = options.ClearView ? WINDOW_BUFFER_COUNT : 0;
        DXGI_SWAP_CHAIN_DESC1 description = {
            .Width = d3d11->window_width,
            .Height = d3d11->window_height,
            .Format = DXGI_FORMAT_R8G8B8A8_UNORM,
            .SampleDesc.Count = 1,
            .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,
            .BufferCount = WINDOW_BUFFER_COUNT,
            .Scaling = DXGI_SCALING_NONE,
            .SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL,
            .Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT,
        };
        static const GUID IID_IDXGIDevice = { 0x54ec77fa, 0x1377, 0x44e6, { 0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c } };
        IDXGIDevice *dxgi_device = 0;
        bool ok = device->lpVtbl->QueryInterface(device, &IID_IDXGIDevice, (void **)&dxgi_device) >= 0;
        IDXGIAdapter *adapter = 0;
        ok = ok && dxgi_device->lpVtbl->GetAdapter(dxgi_device, &adapter) >= 0;
        static const GUID IID_IDXGIFactory2 = { 0x50c83a1c, 0xe072, 0x4c48, { 0x87, 0xb0, 0x36, 0x30, 0xfa, 0x36, 0xa6, 0xd0 } };
        IDXGIFactory2 *factory = 0;
        ok = ok && adapter->lpVtbl->GetParent(adapter, &IID_IDXGIFactory2, (void **)&factory) >= 0;
        void *base_swap_chain = 0;
        ok = ok && factory->lpVtbl->CreateSwapChainForHwnd(factory, device, d3d11->window, &description, 0, 0, &base_swap_chain) >= 0;
        ok = ok && factory->lpVtbl->MakeWindowAssociation(factory, d3d11->window, DXGI_MWA_NO_WINDOW_CHANGES | DXGI_MWA_NO_ALT_ENTER) >= 0;
        static const GUID IID_IDXGISwapChain2 = { 0xa8be2ac4, 0x199f, 0x4946, { 0xb3, 0x31, 0x79, 0x59, 0x9f, 0xb9, 0x8d, 0xe7 } };
        ok = ok && ((Win32_COM_Unknown *)base_swap_chain)->methods->QueryInterface(base_swap_chain, &IID_IDXGISwapChain2, (void **)&d3d11->swap_chain) >= 0;
        ensure(ok);
        d3d11->frame_latency_waitable = d3d11->swap_chain->lpVtbl->GetFrameLatencyWaitableObject(d3d11->swap_chain);
        ensure(d3d11->frame_latency_waitable != 0);
        (void)WaitForSingleObject(d3d11->frame_latency_waitable, D3D11_FRAME_WAIT_MILLISECONDS_MAX);

        void *temporary_objects[] = { base_swap_chain, factory, adapter, dxgi_device };
        d3d11__objects_release(temporary_objects, COUNT_OF(temporary_objects));
    }

    bool states_ok = true;
    for (GPU_Blend_Mode blend_mode = 0; blend_mode < GPU_Blend_Mode_COUNT; blend_mode += 1) for (u32 writes_alpha = 0; writes_alpha < 2; writes_alpha += 1) {
        static const u32 source_factors[GPU_Blend_Mode_COUNT] = {
            [GPU_Blend_Mode_ALPHA] = D3D11_BLEND_SRC_ALPHA,
            [GPU_Blend_Mode_PREMULTIPLIED_ALPHA] = D3D11_BLEND_ONE,
            [GPU_Blend_Mode_ADDITIVE] = D3D11_BLEND_ONE,
            [GPU_Blend_Mode_NONE] = D3D11_BLEND_ONE,
        };
        static const u32 destination_factors[GPU_Blend_Mode_COUNT] = {
            [GPU_Blend_Mode_ALPHA] = D3D11_BLEND_INV_SRC_ALPHA,
            [GPU_Blend_Mode_PREMULTIPLIED_ALPHA] = D3D11_BLEND_INV_SRC_ALPHA,
            [GPU_Blend_Mode_ADDITIVE] = D3D11_BLEND_ONE,
            [GPU_Blend_Mode_NONE] = D3D11_BLEND_ZERO,
        };
        D3D11_BLEND_DESC description = { .RenderTarget[0] = {
            .BlendEnable = blend_mode != GPU_Blend_Mode_NONE,
            .SrcBlend = source_factors[blend_mode],
            .DestBlend = destination_factors[blend_mode],
            .BlendOp = D3D11_BLEND_OP_ADD,
            .SrcBlendAlpha = source_factors[blend_mode],
            .DestBlendAlpha = destination_factors[blend_mode],
            .BlendOpAlpha = D3D11_BLEND_OP_ADD,
            .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL & ~(writes_alpha ? 0 : D3D11_COLOR_WRITE_ENABLE_ALPHA),
        } };
        states_ok = states_ok && device->lpVtbl->CreateBlendState(device, &description, &d3d11->blend_states[blend_mode][writes_alpha]) >= 0;
    }
    for (GPU_Depth_Test depth_test = 0; depth_test < GPU_Depth_Test_COUNT; depth_test += 1) for (u32 depth_write = 0; depth_write < 2; depth_write += 1) {
        static const u32 depth_functions[GPU_Depth_Test_COUNT] = {
            [GPU_Depth_Test_NONE] = D3D11_COMPARISON_ALWAYS,
            [GPU_Depth_Test_LESS] = D3D11_COMPARISON_LESS,
            [GPU_Depth_Test_LESS_OR_EQUAL] = D3D11_COMPARISON_LESS_EQUAL,
        };
        D3D11_DEPTH_STENCIL_DESC description = {
            .DepthEnable = depth_test != GPU_Depth_Test_NONE,
            .DepthWriteMask = depth_write,
            .DepthFunc = depth_functions[depth_test],
        };
        states_ok = states_ok && device->lpVtbl->CreateDepthStencilState(device, &description, &d3d11->depth_states[depth_test][depth_write]) >= 0;
    }
    for (GPU_Cull_Mode cull_mode = 0; cull_mode < GPU_Cull_Mode_COUNT; cull_mode += 1) {
        static const u32 d3d11_cull_modes[GPU_Cull_Mode_COUNT] = {
            [GPU_Cull_Mode_NONE] = D3D11_CULL_NONE,
            [GPU_Cull_Mode_BACK] = D3D11_CULL_BACK,
            [GPU_Cull_Mode_FRONT] = D3D11_CULL_FRONT,
        };
        D3D11_RASTERIZER_DESC description = {
            .FillMode = D3D11_FILL_SOLID,
            .CullMode = d3d11_cull_modes[cull_mode],
            .FrontCounterClockwise = true,
            .DepthClipEnable = true,
            .ScissorEnable = true,
        };
        states_ok = states_ok && device->lpVtbl->CreateRasterizerState(device, &description, &d3d11->rasterizer_states[cull_mode]) >= 0;
    }
    {
        D3D11_SAMPLER_DESC description = {
            .AddressU = D3D11_TEXTURE_ADDRESS_CLAMP,
            .AddressV = D3D11_TEXTURE_ADDRESS_CLAMP,
            .AddressW = D3D11_TEXTURE_ADDRESS_CLAMP,
            .ComparisonFunc = D3D11_COMPARISON_NEVER,
        };
        states_ok = states_ok && device->lpVtbl->CreateSamplerState(device, &description, &d3d11->sampler_without_texture) >= 0;
    }
    ensure(states_ok);

    for (u32 shader_index = 0; shader_index < gpu_shader_count; shader_index += 1) {
        D3D11_Shader *shader = &d3d11->shaders[shader_index];
        const GPU_Shader *built = &gpu_shaders[shader_index];
        const u8 *vertex_bytecode = (const u8 *)built + built->vertex_offset;
        const u8 *pixel_bytecode = (const u8 *)built + built->fragment_offset;
        bool ok = device->lpVtbl->CreateVertexShader(device, vertex_bytecode, built->vertex_size, 0, &shader->vertex_shader) >= 0;
        ok = ok && device->lpVtbl->CreatePixelShader(device, pixel_bytecode, built->fragment_size, 0, &shader->pixel_shader) >= 0;

        D3D11_INPUT_ELEMENT_DESC elements[GPU_MAX_ATTRIBUTES] = {0};
        u32 element_count = 0;
        for (u32 location = 0; location < GPU_MAX_ATTRIBUTES; location += 1) {
            GPU_Shader_Attribute attribute = built->attributes[location];
            if (attribute.format != GPU_Vertex_Format_NONE) {
                static const u32 dxgi_format[GPU_Vertex_Format_COUNT] = {
                    [GPU_Vertex_Format_NONE] = 0,
                    [GPU_Vertex_Format_F32X1] = DXGI_FORMAT_R32_FLOAT,
                    [GPU_Vertex_Format_F32X2] = DXGI_FORMAT_R32G32_FLOAT,
                    [GPU_Vertex_Format_F32X3] = DXGI_FORMAT_R32G32B32_FLOAT,
                    [GPU_Vertex_Format_F32X4] = DXGI_FORMAT_R32G32B32A32_FLOAT,
                    [GPU_Vertex_Format_U32X1] = DXGI_FORMAT_R32_UINT,
                    [GPU_Vertex_Format_U32X2] = DXGI_FORMAT_R32G32_UINT,
                    [GPU_Vertex_Format_U32X3] = DXGI_FORMAT_R32G32B32_UINT,
                    [GPU_Vertex_Format_U32X4] = DXGI_FORMAT_R32G32B32A32_UINT,
                };

                bool is_instance_location = location >= GPU_MAX_VERTEX_ATTRIBUTES;
                elements[element_count] = (D3D11_INPUT_ELEMENT_DESC){
                    .SemanticName = "ATTRIBUTE",
                    .SemanticIndex = location,
                    .Format = dxgi_format[attribute.format],
                    .InputSlot = is_instance_location ? (u32)D3D11_Input_Slot_INSTANCE : (u32)D3D11_Input_Slot_VERTEX,
                    .AlignedByteOffset = attribute.offset,
                    .InputSlotClass = is_instance_location ? D3D11_INPUT_PER_INSTANCE_DATA : D3D11_INPUT_PER_VERTEX_DATA,
                    .InstanceDataStepRate = is_instance_location ? 1 : 0,
                };
                element_count += 1;
            }
        }
        if (element_count > 0) ok = ok && device->lpVtbl->CreateInputLayout(device, elements, element_count, vertex_bytecode, built->vertex_size, &shader->input_layout) >= 0;
        ensure(ok);
    }
}

static void d3d11__device_replace(Platform *platform, ID3D11Device *device, void *context) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);

    d3d11__objects_release((void **)d3d11->shaders, gpu_shader_count * sizeof(D3D11_Shader) / sizeof(void *));
    d3d11__objects_release((void **)d3d11->meshes, ((1u << GPU_MAX_MESHES_EXPONENT) + 1) * sizeof(D3D11_Mesh) / sizeof(void *));
    d3d11__objects_release((void **)d3d11->textures, ((1u << GPU_MAX_TEXTURES_EXPONENT) + 1) * sizeof(D3D11_Texture) / sizeof(void *));
    d3d11__objects_release(d3d11->blend_states[0], (u32)GPU_Blend_Mode_COUNT * 2);
    d3d11__objects_release(d3d11->depth_states[0], (u32)GPU_Depth_Test_COUNT * 2);
    d3d11__objects_release(d3d11->rasterizer_states, (u32)GPU_Cull_Mode_COUNT);
    d3d11__objects_release(&d3d11->sampler_without_texture, 1);
    d3d11__objects_release(d3d11->stream_buffers, (u32)GPU_Stream_Kind_COUNT);
    memset(d3d11->stream_buffer_sizes, 0, sizeof d3d11->stream_buffer_sizes);
    d3d11__objects_release(&d3d11->window_depth_view, 1);
    d3d11__objects_release(&d3d11->window_target_view, 1);
    d3d11__objects_release(&d3d11->window_texture, 1);
    CloseHandle(d3d11->frame_latency_waitable);
    d3d11->frame_latency_waitable = 0;
    d3d11->context->lpVtbl->ClearState(d3d11->context);
    d3d11->context->lpVtbl->Flush(d3d11->context);
    d3d11__objects_release((void **)&d3d11->swap_chain, 1);
    d3d11__objects_release((void **)&d3d11->context, 1);
    d3d11__objects_release((void **)&d3d11->info_queue, 1);
    d3d11__objects_release((void **)&d3d11->device, 1);

    gpu__forget_lost_resources(platform);
    d3d11__device_use(platform, device, context);
    base_platform_request_frame(platform);
}

static Thread_Result d3d11__hardware_device_thread(void *thread) {
    Platform *platform = thread_entry_start(thread);
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    d3d11->hardware_device = d3d11__device_create(D3D_DRIVER_TYPE_HARDWARE, &d3d11->hardware_context);
    if (d3d11->hardware_device != 0) {
        atomic_store_u32(&d3d11->hardware_device_is_ready, 1);
        base_platform_request_frame(platform);
    }
    return thread_entry_finish(thread);
}

static void win32_gpu_init(Platform *platform, void *window) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    Arena *persistent_arena = platform->persistent_arena;

    gpu__init(platform);
    d3d11->window = window;
    d3d11->shaders = arena_make(persistent_arena, gpu_shader_count, D3D11_Shader);
    d3d11->meshes = arena_make(persistent_arena, (1u << GPU_MAX_MESHES_EXPONENT) + 1, D3D11_Mesh);
    d3d11->textures = arena_make(persistent_arena, (1u << GPU_MAX_TEXTURES_EXPONENT) + 1, D3D11_Texture);

    void *context = 0;
    ID3D11Device *device = d3d11__device_create(D3D_DRIVER_TYPE_WARP, &context);
    bool warp_is_used = device != 0;
    if (!warp_is_used) device = d3d11__device_create(D3D_DRIVER_TYPE_HARDWARE, &context);
    d3d11__device_use(platform, device, context);
    if (warp_is_used) {
        bool thread_ok = thread_start(&d3d11->hardware_device_thread, d3d11__hardware_device_thread, platform);
        ensure(thread_ok);
    }
    platform->gpu.is_ready = true;
}

static void win32_gpu_present(Platform *platform) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);

    D3D11_RECT dirty_rectangles[GPU_MAX_CHANGED_AREAS] = {0};
    const GPU_Changed_Areas *changed = &platform->gpu.changed_areas;
    u32 changed_area_count = changed->count;
    for (u32 i = 0; i < changed_area_count; i += 1) {
        V4 area = changed->areas[i];
        dirty_rectangles[i] = (D3D11_RECT){ .left = (long)area.x, .top = (long)area.y, .right = (long)area.z, .bottom = (long)area.w };
    }
    DXGI_PRESENT_PARAMETERS parameters = { .DirtyRectsCount = changed->count, .pDirtyRects = changed->count > 0 ? dirty_rectangles : 0 };
    long result = d3d11->swap_chain->lpVtbl->Present1(d3d11->swap_chain, 1, 0, &parameters);

    if (d3d11->info_queue != 0) {
        u64 message_count = d3d11->info_queue->lpVtbl->GetNumStoredMessagesAllowedByRetrievalFilter(d3d11->info_queue);
        for (u64 message_index = 0; message_index < message_count; message_index += 1) {
            Scratch scratch = scratch_begin(platform->frame_arena);
            size_t message_size = 0;
            (void)d3d11->info_queue->lpVtbl->GetMessage(d3d11->info_queue, message_index, 0, &message_size);
            D3D11_MESSAGE *message = (D3D11_MESSAGE *)arena_make(scratch.arena, message_size / sizeof(u64) + 1, u64);
            bool message_ok = d3d11->info_queue->lpVtbl->GetMessage(d3d11->info_queue, message_index, message, &message_size) >= 0;
            bool matters = message_ok && message->Severity <= D3D11_MESSAGE_SEVERITY_WARNING;
            if (matters) print("%s\n", message->pDescription);
            scratch_end(scratch);
        }
        d3d11->info_queue->lpVtbl->ClearStoredMessages(d3d11->info_queue);
    }

    bool device_is_lost = result == DXGI_ERROR_DEVICE_REMOVED || result == DXGI_ERROR_DEVICE_RESET;
    ensure(result >= 0 || device_is_lost);
    if (device_is_lost) {
        log_info("the GPU was lost (0x%x), so everything on it is made again", (u32)d3d11->device->lpVtbl->GetDeviceRemovedReason(d3d11->device));

        void *context = 0;
        ID3D11Device *device = d3d11__device_create(D3D_DRIVER_TYPE_HARDWARE, &context);
        if (device == 0) device = d3d11__device_create(D3D_DRIVER_TYPE_WARP, &context);
        d3d11__device_replace(platform, device, context);
    }
    d3d11->present_must_be_waited_for = !device_is_lost;
}

static void win32_gpu_prepare_frame(Platform *platform) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    win32_gpu_wait_for_present(platform);

    if (atomic_load_u32(&d3d11->hardware_device_is_ready)) {
        thread_join(&d3d11->hardware_device_thread);
        d3d11__device_replace(platform, d3d11->hardware_device, d3d11->hardware_context);
        d3d11->hardware_device_is_ready = 0;
    }
}

static void win32_gpu_wait_for_present(Platform *platform) {
    D3D11_GPU *d3d11 = d3d11__gpu_from_platform(platform);
    if (d3d11->present_must_be_waited_for) (void)WaitForSingleObject(d3d11->frame_latency_waitable, D3D11_FRAME_WAIT_MILLISECONDS_MAX);
    d3d11->present_must_be_waited_for = false;
}

static void program(void) {
    static Platform_Implementation platform;
    win32_program(&platform.base);
}
