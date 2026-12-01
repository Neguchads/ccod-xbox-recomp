#pragma once
// TAA - Temporal Anti-Aliasing
// Inspirado no jmafort/CastlevaniaCOD-PC
// Implementa anti-aliasing temporal para suavizar bordas e reduzir flickering

#pragma once
#include <cstdint>
#include <d3d12.h>
#include <wrl/client.h>
#include <memory>

namespace dev {
namespace render {

// Configuração do TAA
struct TaaConfig {
    bool enabled = false;
    float jitter_strength = 1.0f;      // Força do jitter (0.0 a 2.0)
    float history_blend = 0.9f;        // Mistura com frame anterior (0.0 a 1.0)
    float min_history_blend = 0.7f;    // Mínimo de mistura
    float max_history_blend = 0.95f;   // Máximo de mistura
    float sharpening = 0.3f;           // Nitidez após TAA (0.0 a 1.0)
    bool motion_blur = false;          // Desfoque de movimento
    float motion_blur_strength = 0.5f; // Força do desfoque
};

// Estado do TAA
struct TaaState {
    bool enabled = false;
    uint32_t frame_index = 0;
    float jitter_offset_x = 0.0f;
    float jitter_offset_y = 0.0f;
    float history_blend = 0.9f;
    uint32_t frame_count = 0;

    // Recursos D3D12
    Microsoft::WRL::ComPtr<ID3D12Resource> history_texture_a;  // Frame anterior A
    Microsoft::WRL::ComPtr<ID3D12Resource> history_texture_b;  // Frame anterior B
    Microsoft::WRL::ComPtr<ID3D12Resource> current_texture;    // Frame atual
    Microsoft::WRL::ComPtr<ID3D12Resource> velocity_texture;   // Textura de velocidade
    Microsoft::WRL::ComPtr<ID3D12Resource> depth_texture;      // Textura de profundidade

    // Descritores
    uint32_t srv_slot = 0;
    uint32_t rtv_slot = 0;
    uint32_t uav_slot = 0;
};

// Classe do sistema TAA
class TaaSystem {
public:
    TaaSystem() = default;
    ~TaaSystem() = default;

    // Inicializar o sistema TAA
    bool Initialize(ID3D12Device* device, uint32_t width, uint32_t height);

    // Atualizar configurações
    void SetConfig(const TaaConfig& config);

    // Obter configuração atual
    const TaaConfig& GetConfig() const { return config_; }

    // Verificar se está habilitado
    bool IsEnabled() const { return config_.enabled; }

    // Preparar frame (chamado antes do desenho)
    void PrepareFrame(ID3D12GraphicsCommandList* command_list);

    // Executar o passe TAA
    void Execute(ID3D12GraphicsCommandList* command_list,
                 ID3D12Resource* current_color,
                 ID3D12Resource* depth_buffer,
                 ID3D12Resource* velocity_buffer,
                 ID3D12Resource* output_texture);

    // Obter textura de saída
    ID3D12Resource* GetOutputTexture() const;

    // Obter textura de história
    ID3D12Resource* GetHistoryTexture() const;

    // Obter deslocamento de jitter
    float GetJitterOffsetX() const { return state_.jitter_offset_x; }
    float GetJitterOffsetY() const { return state_.jitter_offset_y; }

    // Obter matriz de projeção com jitter
    void GetJitteredProjectionMatrix(float* out_matrix) const;

    // Obter tamanho do texto
    uint32_t GetWidth() const { return width_; }
    uint32_t GetHeight() const { return height_; }

private:
    TaaConfig config_;
    TaaState state_;
    uint32_t width_ = 0;
    uint32_t height_ = 0;

    // Criar recursos
    bool CreateResources(ID3D12Device* device, uint32_t width, uint32_t height);

    // Criar pipeline
    bool CreatePipeline(ID3D12Device* device);

    // Gerar offset de jitter
    void GenerateJitterOffset();

    // Pipeline do TAA
    Microsoft::WRL::ComPtr<ID3D12PipelineState> taa_pipeline_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> taa_root_signature_;

    // Histórico de offsets
    float jitter_history_[16] = {0.0f};
    int jitter_index_ = 0;
};

} // namespace render
} // namespace dev
