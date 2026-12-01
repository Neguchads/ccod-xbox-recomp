#include "render_hdr.h"
#include "core/log.h"
#include <cmath>
#include <algorithm>

namespace dev {
namespace render {

namespace {

// Função de mapeamento de tom (tonemapping) simples - ACES aproximado
float ToneMap(float value, float exposure) {
    // Reproduz o comportamento de tonemapping comum: 1 - exp(-value * exposure)
    return 1.0f - std::exp(-value * exposure);
}

// Ajuste de brilho, contraste, saturação
void AdjustImage(float& r, float& g, float& b,
                 float exposure, float highlight, float shadow,
                 float saturation, float contrast) {
    // Aplicar exposição
    r *= exposure;
    g *= exposure;
    b *= exposure;

    // Ajuste de destaque (highlights) e sombras
    r = std::pow(r, highlight);
    g = std::pow(g, highlight);
    b = std::pow(b, highlight);

    // Ajuste de contraste (centrado em 0.5)
    r = 0.5f + (r - 0.5f) * contrast;
    g = 0.5f + (g - 0.5f) * contrast;
    b = 0.5f + (b - 0.5f) * contrast;

    // Ajuste de saturação
    float gray = 0.299f * r + 0.587f * g + 0.114f * b;
    r = gray + (r - gray) * saturation;
    g = gray + (g - gray) * saturation;
    b = gray + (b - gray) * saturation;
}

// Mapeamento de tom para SDR (gamma 2.2)
float GammaCorrect(float value, float gamma) {
    return std::pow(std::clamp(value, 0.0f, 1.0f), 1.0f / gamma);
}

} // namespace

// ============================================================================
// Implementação da classe HdrSystem
// ============================================================================

bool HdrSystem::Initialize(ID3D12Device* device, uint32_t width, uint32_t height) {
    if (!device) {
        LOGE("hdr: device is null");
        return false;
    }

    state_.width = width;
    state_.height = height;

    if (!CreateResources(device, width, height)) {
        LOGE("hdr: failed to create resources");
        return false;
    }

    if (!CreatePipeline(device)) {
        LOGE("hdr: failed to create pipeline");
        return false;
    }

    LOGI("hdr: initialized %ux%u", state_.width, state_.height);
    return true;
}

void HdrSystem::SetConfig(const HdrConfig& config) {
    config_ = config;
    state_.enabled = config.enabled;
}

bool HdrSystem::CreateResources(ID3D12Device* device, uint32_t width, uint32_t height) {
    D3D12_HEAP_PROPERTIES heap_props = {};
    heap_props.Type = D3D12_HEAP_TYPE_DEFAULT;
    heap_props.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
    heap_props.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
    heap_props.CreationNodeMask = 1;
    heap_props.VisibleNodeMask = 1;

    D3D12_RESOURCE_DESC tex_desc = {};
    tex_desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_desc.Width = width;
    tex_desc.Height = height;
    tex_desc.DepthOrArraySize = 1;
    tex_desc.MipLevels = 1;
    tex_desc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;  // HDR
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

    HRESULT hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.hdr_texture)
    );

    if (FAILED(hr)) {
        LOGE("hdr: failed to create HDR texture");
        return false;
    }

    // Criar textura de bloom (metade da resolução)
    tex_desc.Width = width / 2;
    tex_desc.Height = height / 2;
    hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.bloom_texture)
    );

    if (FAILED(hr)) {
        LOGE("hdr: failed to create bloom texture");
        return false;
    }

    // Criar textura de downsample
    tex_desc.Width = width / 4;
    tex_desc.Height = height / 4;
    hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.downsample_texture)
    );

    if (FAILED(hr)) {
        LOGE("hdr: failed to create downsample texture");
        return false;
    }

    return true;
}

bool HdrSystem::CreatePipeline(ID3D12Device* device) {
    // Implementação simplificada do pipeline HDR
    // Em uma implementação completa, criaríamos shaders HLSL compilados para:
    //   1. Downsample para detecção de pixels brilhantes (bloom threshold)
    //   2. Blur gaussiano para o efeito de bloom
    //   3. Tonemapping (ACES ou Reinhard) + mapeamento para SDR
    //   4. Correção de gamma
    //
    // Por enquanto, criamos um placeholder.

    return true;
}

void HdrSystem::PrepareFrame(ID3D12GraphicsCommandList* command_list) {
    if (!config_.enabled) return;
}

void HdrSystem::Execute(ID3D12GraphicsCommandList* command_list,
                        ID3D12Resource* input_texture,
                        ID3D12Resource* output_texture) {
    if (!config_.enabled) return;

    // Implementação simplificada do HDR
    // Em uma implementação completa, faríamos:
    // 1. Extrair pixels brilhantes (acima do bloom_threshold)
    // 2. Downsample para texturas menores
    // 3. Aplicar blur gaussiano para o bloom
    // 4. Misturar bloom com a imagem original
    // 5. Aplicar tonemapping (ACES/Reinhard) com exposição
    // 6. Ajustar contraste, saturação, gamma
    // 7. Output para output_texture (SDR)
    //
    // Por enquanto, apenas copiamos a textura de entrada para a saída.
    // A implementação completa requer shaders HLSL compilados.

    state_.hdr_texture = input_texture;
}

ID3D12Resource* HdrSystem::GetOutputTexture() const {
    return state_.hdr_texture.Get();
}

ID3D12Resource* HdrSystem::GetHdrTexture() const {
    return state_.hdr_texture.Get();
}

} // namespace render
} // namespace dev
