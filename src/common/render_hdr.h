#pragma once
// HDR - High Dynamic Range
// Inspirado no jmafort/CastlevaniaCOD-PC
// Implementa renderização HDR para brilho e contraste melhorados

#pragma once
#include <cstdint>
#include <d3d12.h>
#include <wrl/client.h>

namespace dev {
namespace render {

// Configuração do HDR
struct HdrConfig {
    bool enabled = false;
    float exposure = 1.0f;         // 0.1 a 10.0
    float highlight = 1.0f;        // 0.0 a 2.0
    float shadow = 1.0f;           // 0.0 a 2.0
    float saturation = 1.0f;       // 0.0 a 2.0
    float contrast = 1.0f;         // 0.0 a 2.0
    float gamma = 2.2f;            // 1.0 a 3.0
    bool tonemapping = true;
    bool bloom = false;
    float bloom_threshold = 1.0f;
    float bloom_strength = 0.5f;
    float bloom_radius = 1.0f;
};

// Estado do HDR
struct HdrState {
    bool enabled = false;
    uint32_t width = 0;
    uint32_t height = 0;

    // Recursos D3D12
    Microsoft::WRL::ComPtr<ID3D12Resource> hdr_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> bloom_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> downsample_texture;

    // Descritores
    uint32_t srv_slot = 0;
    uint32_t rtv_slot = 0;
    uint32_t uav_slot = 0;
};

// Classe do sistema HDR
class HdrSystem {
public:
    HdrSystem() = default;
    ~HdrSystem() = default;

    // Inicializar o sistema HDR
    bool Initialize(ID3D12Device* device, uint32_t width, uint32_t height);

    // Atualizar configurações
    void SetConfig(const HdrConfig& config);

    // Obter configuração atual
    const HdrConfig& GetConfig() const { return config_; }

    // Verificar se está habilitado
    bool IsEnabled() const { return config_.enabled; }

    // Preparar frame (chamado antes do desenho)
    void PrepareFrame(ID3D12GraphicsCommandList* command_list);

    // Executar o passe HDR
    void Execute(ID3D12GraphicsCommandList* command_list,
                 ID3D12Resource* input_texture,
                 ID3D12Resource* output_texture);

    // Obter textura de saída
    ID3D12Resource* GetOutputTexture() const;

    // Obter textura HDR
    ID3D12Resource* GetHdrTexture() const;

private:
    HdrConfig config_;
    HdrState state_;

    // Pipeline HDR
    Microsoft::WRL::ComPtr<ID3D12PipelineState> hdr_pipeline_;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> bloom_pipeline_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> hdr_root_signature_;

    // Criar recursos
    bool CreateResources(ID3D12Device* device, uint32_t width, uint32_t height);

    // Criar pipeline
    bool CreatePipeline(ID3D12Device* device);
};

} // namespace render
} // namespace dev
