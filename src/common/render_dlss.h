#pragma once
// DLSS - Deep Learning Super Sampling
// Inspirado no jmafort/CastlevaniaCOD-PC
// Implementa DLSS para melhorar performance em placas NVIDIA RTX

#pragma once
#include <cstdint>
#include <d3d12.h>
#include <wrl/client.h>

namespace dev {
namespace render {

// Configuração do DLSS
struct DlssConfig {
    bool enabled = false;
    int quality_mode = 1;  // 0=Quality, 1=Balanced, 2=Performance, 3=UltraQuality
    float sharpness = 0.3f;  // 0.0 a 1.0
    bool enable_auto_exposure = false;
    bool enable_motion_vectors = false;
    bool enable_depth = false;
    bool enable_jitter = true;
};

// Estado do DLSS
struct DlssState {
    bool enabled = false;
    bool initialized = false;
    uint32_t input_width = 0;
    uint32_t input_height = 0;
    uint32_t output_width = 0;
    uint32_t output_height = 0;
    float scale_factor = 1.0f;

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

    // Handle DLSS (para uso com NGX)
    void* dlss_handle = nullptr;
};

// Classe do sistema DLSS
class DlssSystem {
public:
    DlssSystem() = default;
    ~DlssSystem() = default;

    // Inicializar o sistema DLSS
    bool Initialize(ID3D12Device* device, uint32_t input_width, uint32_t input_height,
                    uint32_t output_width, uint32_t output_height);

    // Atualizar configurações
    void SetConfig(const DlssConfig& config);

    // Obter configuração atual
    const DlssConfig& GetConfig() const { return config_; }

    // Verificar se está habilitado
    bool IsEnabled() const { return config_.enabled; }

    // Preparar frame (chamado antes do desenho)
    void PrepareFrame(ID3D12GraphicsCommandList* command_list);

    // Executar o passe DLSS
    void Execute(ID3D12GraphicsCommandList* command_list,
                 ID3D12Resource* input_texture,
                 ID3D12Resource* depth_texture,
                 ID3D12Resource* velocity_texture,
                 ID3D12Resource* output_texture);

    // Obter textura de saída
    ID3D12Resource* GetOutputTexture() const;

    // Obter fator de escala
    float GetScaleFactor() const { return state_.scale_factor; }

    // Verificar se DLSS está disponível
    static bool IsAvailable();

    // Obter nome do modo de qualidade
    const char* GetQualityModeName() const;

private:
    DlssConfig config_;
    DlssState state_;

    // Pipeline DLSS
    Microsoft::WRL::ComPtr<ID3D12PipelineState> dlss_pipeline_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> dlss_root_signature_;

    // Criar recursos
    bool CreateResources(ID3D12Device* device);

    // Criar pipeline
    bool CreatePipeline(ID3D12Device* device);

    // Calcular fator de escala
    float CalculateScaleFactor(uint32_t input_width, uint32_t input_height,
                               uint32_t output_width, uint32_t output_height);

    // Carregar biblioteca DLSS
    bool LoadDlssLibrary();

    // Carregar função DLSS
    bool LoadDlssFunction();
};

} // namespace render
} // namespace dev
