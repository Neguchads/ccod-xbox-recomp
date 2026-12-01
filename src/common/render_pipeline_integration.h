#pragma once
// RenderPipelineIntegration - Ponte entre o backend D3D12 do SDK e o RenderPipeline
// Inspirado no jmafort/CastlevaniaCOD-PC
// Inclua este header onde você tem acesso ao ID3D12Device e ID3D12GraphicsCommandList
// para inicializar e executar o pipeline de render (TAA, FSR, HDR, DXR, DLSS).

#include <cstdint>
#include <d3d12.h>
#include "render_pipeline.h"

namespace dev {
namespace render {

// Inicializa o pipeline de render com o device D3D12.
// Chamar uma vez, após a criação do device e antes do primeiro frame.
// Retorna true se inicializado com sucesso.
bool RenderPipelineInitialize(ID3D12Device* device,
                               uint32_t render_width,
                               uint32_t render_height,
                               uint32_t output_width,
                               uint32_t output_height,
                               bool taa_enabled,
                               bool fsr_enabled,
                               bool hdr_enabled,
                               bool dxr_enabled,
                               bool dlss_enabled);

// Executa o pipeline de render em um frame.
// Chamar dentro do loop de render, antes de apresentar o frame na swap chain.
// Retorna a textura de saída final (pode ser a mesma de input_color se nenhum
// sistema estiver ativo).
ID3D12Resource* RenderPipelineExecute(ID3D12GraphicsCommandList* command_list,
                                       ID3D12Resource* input_color,
                                       ID3D12Resource* depth_buffer,
                                       ID3D12Resource* velocity_buffer,
                                       ID3D12Resource* normal_buffer,
                                       ID3D12Resource* output_texture);

// Retorna o pipeline para acesso direto (configuração, jitter offset, etc.).
RenderPipeline& RenderPipelineGet();

// Obtém o offset de jitter do TAA (para aplicar na matriz de projeção da câmera).
void RenderPipelineGetJitterOffset(float* out_x, float* out_y);

// Obtém a matriz de projeção com jitter do TAA (16 floats, column-major).
void RenderPipelineGetJitteredProjectionMatrix(float* out_matrix);

// Finaliza o pipeline (libera recursos).
void RenderPipelineShutdown();

} // namespace render
} // namespace dev
