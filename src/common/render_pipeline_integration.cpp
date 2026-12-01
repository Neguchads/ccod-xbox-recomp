#include "render_pipeline_integration.h"
#include "core/log.h"

namespace dev {
namespace render {

namespace {
RenderPipeline* g_pipeline = nullptr;
} // namespace

bool RenderPipelineInitialize(ID3D12Device* device,
                               uint32_t render_width,
                               uint32_t render_height,
                               uint32_t output_width,
                               uint32_t output_height,
                               bool taa_enabled,
                               bool fsr_enabled,
                               bool hdr_enabled,
                               bool dxr_enabled,
                               bool dlss_enabled) {
    if (!device) {
        LOGE("render_pipeline_integration: device is null");
        return false;
    }

    if (g_pipeline) {
        LOGW("render_pipeline_integration: already initialized, reinitializing");
        delete g_pipeline;
        g_pipeline = nullptr;
    }

    g_pipeline = new RenderPipeline();

    RenderPipelineConfig config{};
    config.render_width = render_width;
    config.render_height = render_height;
    config.output_width = output_width;
    config.output_height = output_height;
    config.taa_enabled = taa_enabled;
    config.fsr_enabled = fsr_enabled;
    config.hdr_enabled = hdr_enabled;
    config.dxr_enabled = dxr_enabled;
    config.dlss_enabled = dlss_enabled;

    // Configurações padrão para cada sistema
    config.taa_config.enabled = taa_enabled;
    config.taa_config.jitter_strength = 1.0f;
    config.taa_config.history_blend = 0.9f;
    config.taa_config.sharpening = 0.3f;

    config.fsr_config.enabled = fsr_enabled;
    config.fsr_config.quality_mode = 1; // Balanced
    config.fsr_config.sharpness = 0.3f;

    config.hdr_config.enabled = hdr_enabled;
    config.hdr_config.exposure = 1.0f;
    config.hdr_config.tonemapping = true;

    config.dxr_config.enabled = dxr_enabled;
    config.dxr_config.quality = 1;
    config.dxr_config.ambient_occlusion = true;

    config.dlss_config.enabled = dlss_enabled;
    config.dlss_config.quality_mode = 1;

    if (!g_pipeline->Initialize(device, config)) {
        LOGE("render_pipeline_integration: pipeline Initialize failed");
        delete g_pipeline;
        g_pipeline = nullptr;
        return false;
    }

    LOGI("render_pipeline_integration: initialized (%ux%u -> %ux%u, TAA=%d FSR=%d HDR=%d DXR=%d DLSS=%d)",
         render_width, render_height, output_width, output_height,
         taa_enabled, fsr_enabled, hdr_enabled, dxr_enabled, dlss_enabled);
    return true;
}

ID3D12Resource* RenderPipelineExecute(ID3D12GraphicsCommandList* command_list,
                                       ID3D12Resource* input_color,
                                       ID3D12Resource* depth_buffer,
                                       ID3D12Resource* velocity_buffer,
                                       ID3D12Resource* normal_buffer,
                                       ID3D12Resource* output_texture) {
    if (!g_pipeline) {
        LOGW("render_pipeline_integration: pipeline not initialized");
        return input_color;
    }

    g_pipeline->PrepareFrame(command_list);
    g_pipeline->Execute(command_list,
                         input_color,
                         depth_buffer,
                         velocity_buffer,
                         normal_buffer,
                         output_texture);

    return g_pipeline->GetFinalOutput();
}

RenderPipeline& RenderPipelineGet() {
    if (!g_pipeline) {
        static RenderPipeline dummy;
        return dummy;
    }
    return *g_pipeline;
}

void RenderPipelineGetJitterOffset(float* out_x, float* out_y) {
    if (!g_pipeline) {
        if (out_x) *out_x = 0.0f;
        if (out_y) *out_y = 0.0f;
        return;
    }
    if (out_x) *out_x = g_pipeline->GetJitterOffsetX();
    if (out_y) *out_y = g_pipeline->GetJitterOffsetY();
}

void RenderPipelineGetJitteredProjectionMatrix(float* out_matrix) {
    if (!g_pipeline) {
        for (int i = 0; i < 16; ++i) out_matrix[i] = 0.0f;
        out_matrix[0] = 1.0f; out_matrix[5] = 1.0f;
        out_matrix[10] = 1.0f; out_matrix[15] = 1.0f;
        return;
    }
    g_pipeline->GetJitteredProjectionMatrix(out_matrix);
}

void RenderPipelineShutdown() {
    if (g_pipeline) {
        delete g_pipeline;
        g_pipeline = nullptr;
        LOGI("render_pipeline_integration: shutdown");
    }
}

} // namespace render
} // namespace dev
