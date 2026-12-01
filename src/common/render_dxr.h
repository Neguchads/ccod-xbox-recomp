#pragma once
// DXR - DirectX Ray Tracing
// Inspirado no jmafort/CastlevaniaCOD-PC
// Implementa rastreamento de raios para sombras, reflexos e iluminação

#pragma once
#include <cstdint>
#include <d3d12.h>
#include <wrl/client.h>

namespace dev {
namespace render {

// Configuração do DXR
struct DxrConfig {
    bool enabled = false;
    int quality = 1;  // 0=Low, 1=Medium, 2=High, 3=Ultra

    // Ambient Occlusion
    bool ambient_occlusion = false;
    int ao_samples = 4;
    float ao_radius = 1.0f;

    // Reflexos
    bool reflections = false;
    int reflection_samples = 4;
    float reflection_radius = 5.0f;

    // Iluminação
    bool path_tracing = false;
    int path_samples = 4;
    float light_radius = 5.0f;

    // Sombras
    bool shadows = false;
    int shadow_samples = 4;
    float shadow_radius = 10.0f;

    // Luzes do céu
    bool sky_lighting = false;
    float sky_radius = 10.0f;
};

// Estado do DXR
struct DxrState {
    bool enabled = false;
    bool dxr_available = false;
    uint32_t width = 0;
    uint32_t height = 0;

    // Recursos D3D12
    Microsoft::WRL::ComPtr<ID3D12Resource> ao_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> reflection_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> lighting_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> shadow_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> sky_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> depth_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> normal_texture;
    Microsoft::WRL::ComPtr<ID3D12Resource> motion_vector_texture;

    // Descritores
    uint32_t srv_slot = 0;
    uint32_t rtv_slot = 0;
    uint32_t uav_slot = 0;

    // Estado DXR
    Microsoft::WRL::ComPtr<ID3D12Device5> dxr_device;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> dxr_command_list;
    Microsoft::WRL::ComPtr<ID3D12StateObject> dxr_state_object;
    Microsoft::WRL::ComPtr<ID3D12StateObjectProperties> dxr_state_properties;
};

// Classe do sistema DXR
class DxrSystem {
public:
    DxrSystem() = default;
    ~DxrSystem() = default;

    // Inicializar o sistema DXR
    bool Initialize(ID3D12Device* device, uint32_t width, uint32_t height);

    // Atualizar configurações
    void SetConfig(const DxrConfig& config);

    // Obter configuração atual
    const DxrConfig& GetConfig() const { return config_; }

    // Verificar se está habilitado
    bool IsEnabled() const { return config_.enabled; }

    // Verificar se DXR está disponível
    bool IsAvailable() const { return state_.dxr_available; }

    // Preparar frame (chamado antes do desenho)
    void PrepareFrame(ID3D12GraphicsCommandList* command_list);

    // Executar o passe DXR
    void Execute(ID3D12GraphicsCommandList* command_list,
                 ID3D12Resource* input_texture,
                 ID3D12Resource* depth_texture,
                 ID3D12Resource* normal_texture,
                 ID3D12Resource* output_texture);

    // Obter textura de saída
    ID3D12Resource* GetOutputTexture() const;

private:
    DxrConfig config_;
    DxrState state_;

    // Pipeline DXR
    Microsoft::WRL::ComPtr<ID3D12PipelineState> dxr_pipeline_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> dxr_root_signature_;

    // Criar recursos
    bool CreateResources(ID3D12Device* device, uint32_t width, uint32_t height);

    // Criar pipeline
    bool CreatePipeline(ID3D12Device* device);

    // Verificar suporte DXR
    bool CheckDxrSupport(ID3D12Device* device);
};

} // namespace render
} // namespace dev
