#pragma once
// RenderPipeline - Integração dos sistemas gráficos (TAA, FSR, HDR, DXR, DLSS)
// Inspirado no jmafort/CastlevaniaCOD-PC
// Fornece uma interface unificada para gerenciar anti-aliasing, upscaling,
// HDR, ray tracing e DLSS no pipeline de renderização.

#include <cstdint>
#include <d3d12.h>
#include <wrl/client.h>
#include <memory>
#include "render_taa.h"
#include "render_fsr.h"
#include "render_hdr.h"
#include "render_dxr.h"
#include "render_dlss.h"

namespace dev {
namespace render {

// Configuração do pipeline de render
struct RenderPipelineConfig {
    bool taa_enabled = false;
    bool fsr_enabled = false;
    bool hdr_enabled = false;
    bool dxr_enabled = false;
    bool dlss_enabled = false;

    TaaConfig taa_config;
    FsrConfig fsr_config;
    HdrConfig hdr_config;
    DxrConfig dxr_config;
    DlssConfig dlss_config;

    uint32_t render_width = 1920;
    uint32_t render_height = 1080;
    uint32_t output_width = 1920;
    uint32_t output_height = 1080;
};

// Estado do pipeline
struct RenderPipelineState {
    bool initialized = false;
    bool taa_active = false;
    bool fsr_active = false;
    bool hdr_active = false;
    bool dxr_active = false;
    bool dlss_active = false;

    ID3D12Resource* final_output = nullptr;
};

// Gerenciador do pipeline de render
class RenderPipeline {
public:
    RenderPipeline() = default;
    ~RenderPipeline() = default;

    // Inicializar todos os sistemas
    bool Initialize(ID3D12Device* device, const RenderPipelineConfig& config);

    // Atualizar configurações
    void SetConfig(const RenderPipelineConfig& config);

    // Preparar frame (chamado antes do desenho)
    void PrepareFrame(ID3D12GraphicsCommandList* command_list);

    // Executar o pipeline completo
    // Ordem: DXR (se ativo) -> TAA -> FSR/DLSS -> HDR
    void Execute(ID3D12GraphicsCommandList* command_list,
                 ID3D12Resource* input_color,
                 ID3D12Resource* depth_buffer,
                 ID3D12Resource* velocity_buffer,
                 ID3D12Resource* normal_buffer,
                 ID3D12Resource* output_texture);

    // Obter textura de saída final
    ID3D12Resource* GetFinalOutput() const { return state_.final_output; }

    // Obter configuração atual
    const RenderPipelineConfig& GetConfig() const { return config_; }

    // Obter estado atual
    const RenderPipelineState& GetState() const { return state_; }

    // Verificar se um sistema está ativo
    bool IsTAAActive() const { return state_.taa_active; }
    bool IsFSRActive() const { return state_.fsr_active; }
    bool IsHDRActive() const { return state_.hdr_active; }
    bool IsDXRActive() const { return state_.dxr_active; }
    bool IsDLSSActive() const { return state_.dlss_active; }

    // Obter offset de jitter do TAA (para aplicar na projeção da câmera)
    float GetJitterOffsetX() const { return taa_system_.GetJitterOffsetX(); }
    float GetJitterOffsetY() const { return taa_system_.GetJitterOffsetY(); }

    // Obter matriz de projeção com jitter do TAA
    void GetJitteredProjectionMatrix(float* out_matrix) const {
        taa_system_.GetJitteredProjectionMatrix(out_matrix);
    }

private:
    RenderPipelineConfig config_;
    RenderPipelineState state_;

    // Sistemas gráficos
    TaaSystem taa_system_;
    FsrSystem fsr_system_;
    HdrSystem hdr_system_;
    DxrSystem dxr_system_;
    DlssSystem dlss_system_;

    // Texturas intermediárias para ping-pong entre sistemas
    Microsoft::WRL::ComPtr<ID3D12Resource> intermediate_texture_a_;
    Microsoft::WRL::ComPtr<ID3D12Resource> intermediate_texture_b_;

    // Criar texturas intermediárias
    bool CreateIntermediateResources(ID3D12Device* device, uint32_t width, uint32_t height);
};

} // namespace render
} // namespace dev
