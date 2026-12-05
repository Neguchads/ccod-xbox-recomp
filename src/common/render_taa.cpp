#include "render_taa.h"
#include "core/log.h"
#include <cmath>
#include <algorithm>

namespace dev {
namespace render {

namespace {

// Vetor 2D simples para jitter do TAA
struct Vector2 {
    float x = 0.0f, y = 0.0f;
};

// Geração de números pseudo-aleatórios para jitter
float Hash(float x) {
    return std::fmod(x * 12.9898f + 78.233f, 1.0f);
}

float RandomFloat(float min, float max, uint32_t seed) {
    float value = Hash(static_cast<float>(seed) * 12.9898f);
    return min + value * (max - min);
}

// Sequência de Halton para jitter sobremostrado (baixa discrepância)
float HaltonSequence(uint32_t index, uint32_t base) {
    float result = 0.0f;
    float inv_base = 1.0f / static_cast<float>(base);
    float fraction = inv_base;

    while (index > 0) {
        result += static_cast<float>(index % base) * fraction;
        index /= base;
        fraction *= inv_base;
    }

    return result;
}

Vector2 HaltonSequence2D(uint32_t index) {
    return Vector2{
        HaltonSequence(index, 2),
        HaltonSequence(index, 3)
    };
}

} // namespace

// ============================================================================
// Implementação da classe TaaSystem
// ============================================================================

bool TaaSystem::Initialize(ID3D12Device* device, uint32_t width, uint32_t height) {
    if (!device) {
        LOGE("taa: device is null");
        return false;
    }

    width_ = width;
    height_ = height;

    if (!CreateResources(device, width, height)) {
        LOGE("taa: failed to create resources");
        return false;
    }

    if (!CreatePipeline(device)) {
        LOGE("taa: failed to create pipeline");
        return false;
    }

    LOGI("taa: initialized %ux%u", width_, height_);
    return true;
}

void TaaSystem::SetConfig(const TaaConfig& config) {
    config_ = config;
    state_.enabled = config.enabled;
}

bool TaaSystem::CreateResources(ID3D12Device* device, uint32_t width, uint32_t height) {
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
    tex_desc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;  // HDR para precisão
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

    // Criar texturas de história (ping-pong)
    for (int i = 0; i < 2; ++i) {
        HRESULT hr = device->CreateCommittedResource(
            &heap_props,
            D3D12_HEAP_FLAG_NONE,
            &tex_desc,
            D3D12_RESOURCE_STATE_COMMON,
            &clear_value,
            IID_PPV_ARGS(i == 0 ? &state_.history_texture_a : &state_.history_texture_b)
        );

        if (FAILED(hr)) {
            LOGE("taa: failed to create history texture %d", i);
            return false;
        }
    }

    // Criar textura atual
    HRESULT hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.current_texture)
    );

    if (FAILED(hr)) {
        LOGE("taa: failed to create current texture");
        return false;
    }

    // Criar textura de velocidade
    tex_desc.Format = DXGI_FORMAT_R16G16_FLOAT;
    tex_desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    clear_value.Format = DXGI_FORMAT_R16G16_FLOAT;

    hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.velocity_texture)
    );

    if (FAILED(hr)) {
        LOGE("taa: failed to create velocity texture");
        return false;
    }

    // Criar textura de profundidade
    tex_desc.Format = DXGI_FORMAT_R32_FLOAT;
    tex_desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    clear_value.Format = DXGI_FORMAT_R32_FLOAT;

    hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.depth_texture)
    );

    if (FAILED(hr)) {
        LOGE("taa: failed to create depth texture");
        return false;
    }

    return true;
}

bool TaaSystem::CreatePipeline(ID3D12Device* device) {
    // Implementação simplificada do pipeline TAA
    // Em uma implementação completa, criaríamos shaders HLSL compilados
    // e um ID3D12PipelineState com um pixel shader que faz:
    //   1. Reprojeção temporal usando vetores de movimento
    //   2. Mistura com frame anterior (history_blend)
    //   3. Rejeição de amostras (clamping)
    //   4. Filtro espacial (sharpening)
    //
    // Por enquanto, criamos um placeholder que apenas copia a textura atual.

    return true;
}

void TaaSystem::PrepareFrame(ID3D12GraphicsCommandList* command_list) {
    if (!config_.enabled) return;

    // Gerar offset de jitter para este frame
    GenerateJitterOffset();

    state_.frame_index++;
    state_.frame_count++;

    // Alternar entre texturas de história A e B (ping-pong)
    state_.history_blend = config_.history_blend;
}

void TaaSystem::Execute(ID3D12GraphicsCommandList* command_list,
                        ID3D12Resource* current_color,
                        ID3D12Resource* depth_buffer,
                        ID3D12Resource* velocity_buffer,
                        ID3D12Resource* output_texture) {
    if (!config_.enabled) return;

    // Implementação simplificada do TAA
    // Em uma implementação completa, faríamos:
    // 1. Configurar root descriptor table com current_color, depth, velocity, history
    // 2. Dispatch/draw com pixel shader de reprojeção temporal
    // 3. Aplicar clamping e sharpening
    // 4. Output para output_texture
    //
    // Por enquanto, apenas incrementamos o contador e copiamos a textura atual
    // para o estado interno. A implementação completa requer shaders HLSL compilados.

    state_.frame_count++;
    state_.current_texture = current_color;
}

ID3D12Resource* TaaSystem::GetOutputTexture() const {
    return state_.current_texture.Get();
}

ID3D12Resource* TaaSystem::GetHistoryTexture() const {
    return state_.history_texture_a.Get();
}

void TaaSystem::GenerateJitterOffset() {
    // Gerar offset de jitter usando sequência de Halton
    // Isso cria um padrão de sub-pixel que, acumulado ao longo dos frames,
    // produz anti-aliasing temporal (suaviza bordas e reduz flickering)
    uint32_t index = state_.frame_count % 16;
    float offset_x = HaltonSequence(index, 2) - 0.5f;
    float offset_y = HaltonSequence(index, 3) - 0.5f;

    // Aplicar força de jitter e converter para coordenadas de projeção
    // (valores em [-1, 1] do espaço de projeção)
    state_.jitter_offset_x = offset_x * config_.jitter_strength * 2.0f / static_cast<float>(width_);
    state_.jitter_offset_y = offset_y * config_.jitter_strength * 2.0f / static_cast<float>(height_);

    jitter_history_[jitter_index_ % 16] = offset_x;
    jitter_index_ = (jitter_index_ + 1) % 16;
}

void TaaSystem::GetJitteredProjectionMatrix(float* out_matrix) const {
    if (!out_matrix) return;

    // Matriz de identidade como base
    for (int i = 0; i < 16; ++i) {
        out_matrix[i] = 0.0f;
    }
    out_matrix[0] = 1.0f;
    out_matrix[5] = 1.0f;
    out_matrix[10] = 1.0f;
    out_matrix[15] = 1.0f;

    // Aplicar deslocamento de jitter na translação da matriz
    // Isso desloca a projeção por uma fração de pixel, criando o efeito
    // de anti-aliasing temporal quando acumulado ao longo dos frames
    out_matrix[12] = state_.jitter_offset_x;
    out_matrix[13] = state_.jitter_offset_y;
}

} // namespace render
} // namespace dev
