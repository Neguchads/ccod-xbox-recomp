#include "render_pipeline.h"
#include "core/log.h"

namespace dev {
namespace render {

bool RenderPipeline::CreateIntermediateResources(ID3D12Device* device,
                                                  uint32_t width,
                                                  uint32_t height) {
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

    for (int i = 0; i < 2; ++i) {
        HRESULT hr = device->CreateCommittedResource(
            &heap_props,
            D3D12_HEAP_FLAG_NONE,
            &tex_desc,
            D3D12_RESOURCE_STATE_COMMON,
            &clear_value,
            IID_PPV_ARGS(i == 0 ? &intermediate_texture_a_ : &intermediate_texture_b_)
        );

        if (FAILED(hr)) {
            LOGE("render_pipeline: failed to create intermediate texture %d", i);
            return false;
        }
    }

    return true;
}

bool RenderPipeline::Initialize(ID3D12Device* device,
                                 const RenderPipelineConfig& config) {
    if (!device) {
        LOGE("render_pipeline: device is null");
        return false;
    }

    config_ = config;

    // Criar texturas intermediárias para ping-pong
    if (!CreateIntermediateResources(device, config_.render_width, config_.render_height)) {
        LOGE("render_pipeline: failed to create intermediate resources");
        return false;
    }

    // Inicializar TAA
    if (config_.taa_enabled) {
        if (!taa_system_.Initialize(device,
                                     config_.render_width,
                                     config_.render_height)) {
            LOGE("render_pipeline: failed to initialize TAA");
        } else {
            taa_system_.SetConfig(config_.taa_config);
            state_.taa_active = true;
            LOGI("render_pipeline: TAA enabled");
        }
    }

    // Inicializar FSR
    if (config_.fsr_enabled) {
        if (!fsr_system_.Initialize(device,
                                     config_.render_width,
                                     config_.render_height,
                                     config_.output_width,
                                     config_.output_height)) {
            LOGE("render_pipeline: failed to initialize FSR");
        } else {
            fsr_system_.SetConfig(config_.fsr_config);
            state_.fsr_active = true;
            LOGI("render_pipeline: FSR enabled (%s)",
                 fsr_system_.GetQualityModeName());
        }
    }

    // Inicializar HDR
    if (config_.hdr_enabled) {
        if (!hdr_system_.Initialize(device,
                                     config_.render_width,
                                     config_.render_height)) {
            LOGE("render_pipeline: failed to initialize HDR");
        } else {
            hdr_system_.SetConfig(config_.hdr_config);
            state_.hdr_active = true;
            LOGI("render_pipeline: HDR enabled");
        }
    }

    // Inicializar DXR (Ray Tracing)
    if (config_.dxr_enabled) {
        if (!dxr_system_.Initialize(device,
                                     config_.render_width,
                                     config_.render_height)) {
            LOGE("render_pipeline: failed to initialize DXR");
        } else {
            dxr_system_.SetConfig(config_.dxr_config);
            state_.dxr_active = true;
            LOGI("render_pipeline: DXR enabled");
        }
    }

    // Inicializar DLSS (requer biblioteca NVIDIA)
    if (config_.dlss_enabled) {
        if (!dlss_system_.Initialize(device,
                                      config_.render_width,
                                      config_.render_height,
                                      config_.output_width,
                                      config_.output_height)) {
            LOGE("render_pipeline: failed to initialize DLSS");
        } else {
            dlss_system_.SetConfig(config_.dlss_config);
            state_.dlss_active = true;
            LOGI("render_pipeline: DLSS enabled (%s)",
                 dlss_system_.GetQualityModeName());
        }
    }

    state_.initialized = true;
    state_.final_output = nullptr;

    LOGI("render_pipeline: initialized (%ux%u -> %ux%u)",
         config_.render_width, config_.render_height,
         config_.output_width, config_.output_height);

    return true;
}

void RenderPipeline::SetConfig(const RenderPipelineConfig& config) {
    config_ = config;

    // Atualizar sistemas ativos
    if (state_.taa_active) {
        taa_system_.SetConfig(config_.taa_config);
    }
    if (state_.fsr_active) {
        fsr_system_.SetConfig(config_.fsr_config);
    }
    if (state_.hdr_active) {
        hdr_system_.SetConfig(config_.hdr_config);
    }
    if (state_.dxr_active) {
        dxr_system_.SetConfig(config_.dxr_config);
    }
    if (state_.dlss_active) {
        dlss_system_.SetConfig(config_.dlss_config);
    }
}

void RenderPipeline::PrepareFrame(ID3D12GraphicsCommandList* command_list) {
    if (!state_.initialized) return;

    // Preparar TAA (gera jitter para este frame)
    if (state_.taa_active) {
        taa_system_.PrepareFrame(command_list);
    }

    // Preparar FSR
    if (state_.fsr_active) {
        fsr_system_.PrepareFrame(command_list);
    }

    // Preparar HDR
    if (state_.hdr_active) {
        hdr_system_.PrepareFrame(command_list);
    }

    // Preparar DXR
    if (state_.dxr_active) {
        dxr_system_.PrepareFrame(command_list);
    }

    // Preparar DLSS
    if (state_.dlss_active) {
        dlss_system_.PrepareFrame(command_list);
    }
}

void RenderPipeline::Execute(ID3D12GraphicsCommandList* command_list,
                             ID3D12Resource* input_color,
                             ID3D12Resource* depth_buffer,
                             ID3D12Resource* velocity_buffer,
                             ID3D12Resource* normal_buffer,
                             ID3D12Resource* output_texture) {
    if (!state_.initialized) return;

    // Pipeline de execução:
    // 1. DXR (se ativo) - processa entrada e produz intermediate_texture_a_
    // 2. TAA (se ativo) - consome intermediate_texture_a_ e produz intermediate_texture_b_
    // 3. FSR/DLSS (se ativo) - upscaling de intermediate_texture_b_ para output_texture
    // 4. HDR (se ativo) - tonemapping final em output_texture

    ID3D12Resource* current_input = input_color;
    ID3D12Resource* current_output = intermediate_texture_a_.Get();

    // Passo 1: DXR (Ray Tracing) - se ativo, processa primeiro
    if (state_.dxr_active) {
        dxr_system_.Execute(command_list,
                           current_input,
                           depth_buffer,
                           normal_buffer,
                           current_output);
        current_input = current_output;
        current_output = intermediate_texture_b_.Get();
    }

    // Passo 2: TAA (Temporal Anti-Aliasing)
    if (state_.taa_active) {
        taa_system_.Execute(command_list,
                           current_input,
                           depth_buffer,
                           velocity_buffer,
                           current_output);
        current_input = current_output;
        current_output = (current_output == intermediate_texture_a_.Get())
            ? intermediate_texture_b_.Get()
            : intermediate_texture_a_.Get();
    }

    // Passo 3: FSR ou DLSS (Upscaling)
    if (state_.fsr_active) {
        fsr_system_.Execute(command_list,
                           current_input,
                           depth_buffer,
                           velocity_buffer,
                           output_texture);
        state_.final_output = output_texture;
    } else if (state_.dlss_active) {
        dlss_system_.Execute(command_list,
                            current_input,
                            depth_buffer,
                            velocity_buffer,
                            output_texture);
        state_.final_output = output_texture;
    } else {
        // Sem upscaling: cópia direta
        state_.final_output = current_input;
    }

    // Passo 4: HDR (Tonemapping + Bloom)
    if (state_.hdr_active) {
        hdr_system_.Execute(command_list,
                           state_.final_output,
                           output_texture);
        state_.final_output = output_texture;
    }
}

} // namespace render
} // namespace dev
