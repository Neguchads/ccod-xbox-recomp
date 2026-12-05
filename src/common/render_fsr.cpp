#include "render_fsr.h"
#include "core/log.h"
#include <cmath>

namespace dev {
namespace render {

namespace {

// Qualidade do FSR
enum class FsrQuality {
    UltraQuality = 0,  // 1.3x upscale
    Quality = 1,       // 1.5x upscale
    Balanced = 2,      // 1.7x upscale
    Performance = 3,   // 2.0x upscale
};

// Constantes de qualidade do FSR
constexpr float FSR_QUALITY_SCALES[] = {1.3f, 1.5f, 1.7f, 2.0f};
constexpr int FSR_QUALITY_RC[] = {2, 2, 3, 4};  // Número de passos de RC
constexpr int FSR_QUALITY_TAPS[] = {8, 8, 8, 8};  // Número de taps

} // namespace

// ============================================================================
// Implementação da classe FsrSystem
// ============================================================================

bool FsrSystem::Initialize(ID3D12Device* device, uint32_t input_width, uint32_t input_height,
                           uint32_t output_width, uint32_t output_height) {
    if (!device) {
        LOGE("fsr: device is null");
        return false;
    }

    state_.input_width = input_width;
    state_.input_height = input_height;
    state_.output_width = output_width;
    state_.output_height = output_height;
    state_.scale_factor = CalculateScaleFactor(input_width, input_height,
                                                output_width, output_height);

    if (!CreateResources(device)) {
        LOGE("fsr: failed to create resources");
        return false;
    }

    if (!CreatePipeline(device)) {
        LOGE("fsr: failed to create pipeline");
        return false;
    }

    LOGI("fsr: initialized %ux%u -> %ux%u (scale: %.2fx)", input_width, input_height,
         output_width, output_height, state_.scale_factor);
    return true;
}

void FsrSystem::SetConfig(const FsrConfig& config) {
    config_ = config;
    state_.enabled = config.enabled;
}

bool FsrSystem::CreateResources(ID3D12Device* device) {
    D3D12_HEAP_PROPERTIES heap_props = {};
    heap_props.Type = D3D12_HEAP_TYPE_DEFAULT;
    heap_props.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
    heap_props.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
    heap_props.CreationNodeMask = 1;
    heap_props.VisibleNodeMask = 1;

    // Formato RGBA16 float para precisão HDR
    D3D12_RESOURCE_DESC tex_desc = {};
    tex_desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_desc.Width = state_.output_width;
    tex_desc.Height = state_.output_height;
    tex_desc.DepthOrArraySize = 1;
    tex_desc.MipLevels = 1;
    tex_desc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    tex_desc.SampleDesc.Count = 1;
    tex_desc.SampleDesc.Quality = 0;
    tex_desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    tex_desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    D3D12_CLEAR_VALUE clear_value = {};
    clear_value.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    clear_value.Color[0] = 0.0f;
    clear_value.Color[1] = 0.0f;
    clear_value.Color[2] = 0.0f;
    clear_value.Color[3] = 1.0f;

    // Criar textura de saída
    HRESULT hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.output_texture)
    );

    if (FAILED(hr)) {
        LOGE("fsr: failed to create output texture");
        return false;
    }

    return true;
}

bool FsrSystem::CreatePipeline(ID3D12Device* device) {
    // Implementação simplificada do pipeline FSR
    // Em uma implementação completa, criaríamos shaders HLSL compilados
    // do FSR 2/3 (EASU - Edge Adaptive Spatial Upscaling e
    // RCAS - Robust Contrast Adaptive Sharpening) e um
    // ID3D12PipelineState para executar o upscaling.
    //
    // O FSR funciona em dois passos:
    // 1. EASU: Upscaling adaptativo de bordas (gera imagem em alta resolução)
    // 2. RCAS: Sharpening adaptativo de contraste (restaura detalhes)
    //
    // Por enquanto, criamos um placeholder que apenas copia a textura de entrada.

    return true;
}

void FsrSystem::PrepareFrame(ID3D12GraphicsCommandList* command_list) {
    if (!config_.enabled) return;

    // Preparar para o frame atual
    // Em uma implementação completa, configuraríamos parâmetros de shader
    // como: input texture, output texture, depth, motion vectors, exposure,
    // jitter offset (do TAA), etc.
}

void FsrSystem::Execute(ID3D12GraphicsCommandList* command_list,
                        ID3D12Resource* input_texture,
                        ID3D12Resource* depth_texture,
                        ID3D12Resource* velocity_texture,
                        ID3D12Resource* output_texture) {
    if (!config_.enabled) return;

    // Implementação simplificada do FSR
    // Em uma implementação completa, faríamos:
    // 1. Configurar root descriptors com input_texture, depth_texture,
    //    velocity_texture, output_texture
    // 2. Dispatch/draw com shader EASU (upscaling)
    // 3. Dispatch/draw com shader RCAS (sharpening)
    // 4. Output para output_texture
    //
    // Por enquanto, apenas armazenamos as texturas de entrada e saída.
    // A implementação completa requer shaders HLSL compilados do FSR SDK.

    state_.input_texture = input_texture;
    state_.output_texture = output_texture;
}

ID3D12Resource* FsrSystem::GetOutputTexture() const {
    return state_.output_texture.Get();
}

float FsrSystem::CalculateScaleFactor(uint32_t input_width, uint32_t input_height,
                                      uint32_t output_width, uint32_t output_height) {
    float width_scale = static_cast<float>(output_width) / static_cast<float>(input_width);
    float height_scale = static_cast<float>(output_height) / static_cast<float>(input_height);
    return (width_scale < height_scale) ? width_scale : height_scale;
}

const char* FsrSystem::GetQualityModeName() const {
    switch (static_cast<int>(config_.quality_mode)) {
        case 0: return "Ultra Quality";
        case 1: return "Quality";
        case 2: return "Balanced";
        case 3: return "Performance";
        default: return "Unknown";
    }
}

} // namespace render
} // namespace dev
