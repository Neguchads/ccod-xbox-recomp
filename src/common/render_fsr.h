#pragma once
// FSR - FidelityFX Super Resolution
// Inspirado no jmafort/CastlevaniaCOD-PC
// Implementa upscaling FSR para melhorar performance em placas menores

#pragma once
#include <cstdint>
#include <d3d12.h>
#include <wrl/client.h>

namespace dev {
namespace render {

// Configuração do FSR
struct FsrConfig {
    bool enabled = false;
    int quality_mode = 1;  // 0=Quality, 1=Balanced, 2=Performance, 3=UltraQuality
    float sharpness = 0.3f;  // 0.0 a 1.0
    bool enable_lumen = false;  // Lumen para melhorar qualidade
    bool enable_subpixel = false;  // Subpixel information
    bool enable_depth_injection = false;  // Informação de profundidade
    bool enable_motion_vectors = false;  // Vetores de movimento
};

// Estado do FSR
struct FsrState {
    bool enabled = false;
    uint32_t input_width = 0;
    uint32_t input_height = 0;
    uint32_t output_width = 0;
    uint32_t output_height = 0;
    float scale_factor = 1.0f;
    uint32_t frame_count = 0;

    // Recursos D3D12
    Microsoft::WRL::ComPtr<ID3D12Resource> input_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> output_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> depth_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> motion_vector_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> exposure_texture;

    // Descritores
    uint32_t srv_slot = 0;
    uint32_t rtv_slot = 0;
    uint32_t uav_slot = 0;
};

// Classe do sistema FSR
class FsrSystem {
public:
    FsrSystem() = default;
    ~FsrSystem() = default;

    // Inicializar o sistema FSR
    bool Initialize(ID3D12Device* device, uint32_t input_width, uint32_t input_height,
                    uint32_t output_width, uint32_t output_height);

    // Atualizar configurações
    void SetConfig(const FsrConfig& config);

    // Obter configuração atual
    const FsrConfig& GetConfig() const { return config_; }

    // Verificar se está habilitado
    bool IsEnabled() const { return config_.enabled; }

    // Preparar frame (chamado antes do desenho)
    void PrepareFrame(ID3D12GraphicsCommandList* command_list);

    // Executar o passe FSR
    void Execute(ID3D12GraphicsCommandList* command_list,
                 ID3D12Resource* input_texture,
                 ID3D12Resource* depth_texture,
                 ID3D12Resource* velocity_texture,
                 ID3D12Resource* output_texture);

    // Obter textura de saída
    ID3D12Resource* GetOutputTexture() const;

    // Obter fator de escala
    float GetScaleFactor() const { return state_.scale_factor; }

    // Obter dimensões
    uint32_t GetInputWidth() const { return state_.input_width; }
    uint32_t GetInputHeight() const { return state_.input_height; }
    uint32_t GetOutputWidth() const { return state_.output_width; }
    uint32_t GetOutputHeight() const { return state_.output_height; }

    // Obter nome do modo de qualidade
    const char* GetQualityModeName() const;

private:
    FsrConfig config_;
    FsrState state_;

    // Pipeline do FSR
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fsr_pipeline_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> fsr_root_signature_;

    // Criar recursos
    bool CreateResources(ID3D12Device* device);

    // Criar pipeline
    bool CreatePipeline(ID3D12Device* device);

    // Calcular fator de escala
    float CalculateScaleFactor(uint32_t input_width, uint32_t input_height,
                               uint32_t output_width, uint32_t output_height);
};

} // namespace render
} // namespace dev
