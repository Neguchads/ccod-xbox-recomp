#include "render_taa.h"
#include "core/log.h"
#include <cmath>
#include <algorithm>
#include <wrl/client.h>

namespace dev {
namespace render {

namespace {

struct Vector2 {
    float x = 0.0f, y = 0.0f;
};

float Hash(float x) {
    return std::fmod(x * 12.9898f + 78.233f, 1.0f);
}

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
            IID_PPV_ARGS(i == 0 ? &state_.history_texture_a : &state_.history_texture_b)
        );

        if (FAILED(hr)) {
            LOGE("taa: failed to create history texture %d", i);
            return false;
        }
    }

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
    // Simplified TAA pipeline without compiled HLSL shaders.
    // Real TAA requires D3DCompile of HLSL shaders (taa.hlsl).
    // For now, we create a minimal pipeline that passes the current
    // texture through as a placeholder.

    // Create an empty root signature (empty serialized blob)
    UINT empty_root_sig[] = {
        0x00000001, // Version 1
        0x00000000, // Num parameters
        0x00000000, // Num static samplers
        0x00000000, // Flags
    };

    Microsoft::WRL::ComPtr<ID3DBlob> root_sig_blob;
    device->CreateRootSignature(0, empty_root_sig, sizeof(empty_root_sig),
                                IID_PPV_ARGS(&taa_root_signature_));

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso_desc = {};
    pso_desc.pRootSignature = taa_root_signature_.Get();
    pso_desc.VS = { nullptr, 0 };
    pso_desc.PS = { nullptr, 0 };

    D3D12_RASTERIZER_DESC rs_desc = {};
    rs_desc.FillMode = D3D12_FILL_MODE_SOLID;
    rs_desc.CullMode = D3D12_CULL_MODE_NONE;
    rs_desc.FrontCounterClockwise = FALSE;
    rs_desc.DepthBias = 0;
    rs_desc.DepthBiasClamp = 0.0f;
    rs_desc.SlopeScaledDepthBias = 0.0f;
    rs_desc.DepthClipEnable = TRUE;
    rs_desc.MultisampleEnable = FALSE;
    rs_desc.AntialiasedLineEnable = FALSE;
    rs_desc.ForcedSampleCount = 0;
    rs_desc.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;
    pso_desc.RasterizerState = rs_desc;

    D3D12_BLEND_DESC blend_desc = {};
    blend_desc.AlphaToCoverageEnable = FALSE;
    blend_desc.IndependentBlendEnable = FALSE;
    blend_desc.RenderTarget[0].BlendEnable = FALSE;
    blend_desc.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;
    blend_desc.RenderTarget[0].DestBlend = D3D12_BLEND_ZERO;
    blend_desc.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;
    blend_desc.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;
    blend_desc.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_ZERO;
    blend_desc.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;
    blend_desc.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
    pso_desc.BlendState = blend_desc;

    D3D12_DEPTH_STENCIL_DESC dss_desc = {};
    dss_desc.DepthEnable = FALSE;
    dss_desc.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
    dss_desc.DepthFunc = D3D12_COMPARISON_FUNC_ALWAYS;
    dss_desc.StencilEnable = FALSE;
    dss_desc.StencilReadMask = 0xFF;
    dss_desc.StencilWriteMask = 0xFF;
    dss_desc.FrontFace.StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS;
    dss_desc.FrontFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;
    dss_desc.FrontFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
    dss_desc.FrontFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
    dss_desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS;
    dss_desc.BackFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;
    dss_desc.BackFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
    dss_desc.BackFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
    pso_desc.DepthStencilState = dss_desc;

    pso_desc.InputLayout = { nullptr, 0 };
    pso_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pso_desc.NumRenderTargets = 1;
    pso_desc.RTVFormats[0] = DXGI_FORMAT_R16G16B16A16_FLOAT;
    pso_desc.SampleDesc.Count = 1;
    pso_desc.SampleMask = 0xFFFFFFFF;
    pso_desc.DSVFormat = DXGI_FORMAT_UNKNOWN;

    device->CreateGraphicsPipelineState(&pso_desc, IID_PPV_ARGS(&taa_pipeline_));

    LOGI("taa: pipeline created (simplified - real TAA requires compiled HLSL shaders)");
    return true;
}

void TaaSystem::PrepareFrame(ID3D12GraphicsCommandList* command_list) {
    if (!config_.enabled) return;

    GenerateJitterOffset();

    state_.frame_index++;
    state_.frame_count++;
}

void TaaSystem::Execute(ID3D12GraphicsCommandList* command_list,
                        ID3D12Resource* current_color,
                        ID3D12Resource* depth_buffer,
                        ID3D12Resource* velocity_buffer,
                        ID3D12Resource* output_texture) {
    if (!config_.enabled) return;

    D3D12_RESOURCE_BARRIER barriers[4] = {};
    barriers[0].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers[0].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers[0].Transition.pResource = current_color;
    barriers[0].Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    barriers[0].Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers[0].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers[1].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers[1].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers[1].Transition.pResource = state_.history_texture_a.Get();
    barriers[1].Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    barriers[1].Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers[1].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers[2].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers[2].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers[2].Transition.pResource = velocity_buffer;
    barriers[2].Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    barriers[2].Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers[2].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers[3].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers[3].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers[3].Transition.pResource = output_texture;
    barriers[3].Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    barriers[3].Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barriers[3].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    command_list->ResourceBarrier(4, barriers);

    command_list->SetPipelineState(taa_pipeline_.Get());
    command_list->SetGraphicsRootSignature(taa_root_signature_.Get());

    command_list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    command_list->DrawInstanced(3, 1, 0, 0);

    D3D12_RESOURCE_BARRIER barriers2[4] = {};
    barriers2[0].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers2[0].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers2[0].Transition.pResource = current_color;
    barriers2[0].Transition.StateBefore = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers2[0].Transition.StateAfter = D3D12_RESOURCE_STATE_COMMON;
    barriers2[0].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers2[1].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers2[1].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers2[1].Transition.pResource = state_.history_texture_a.Get();
    barriers2[1].Transition.StateBefore = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers2[1].Transition.StateAfter = D3D12_RESOURCE_STATE_COMMON;
    barriers2[1].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers2[2].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers2[2].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers2[2].Transition.pResource = velocity_buffer;
    barriers2[2].Transition.StateBefore = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers2[2].Transition.StateAfter = D3D12_RESOURCE_STATE_COMMON;
    barriers2[2].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers2[3].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers2[3].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers2[3].Transition.pResource = output_texture;
    barriers2[3].Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barriers2[3].Transition.StateAfter = D3D12_RESOURCE_STATE_COMMON;
    barriers2[3].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    command_list->ResourceBarrier(4, barriers2);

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
    uint32_t index = state_.frame_count % 16;
    float offset_x = HaltonSequence(index, 2) - 0.5f;
    float offset_y = HaltonSequence(index, 3) - 0.5f;

    state_.jitter_offset_x = offset_x * config_.jitter_strength * 2.0f / static_cast<float>(width_);
    state_.jitter_offset_y = offset_y * config_.jitter_strength * 2.0f / static_cast<float>(height_);

    jitter_history_[jitter_index_ % 16] = offset_x;
    jitter_index_ = (jitter_index_ + 1) % 16;
}

void TaaSystem::GetJitteredProjectionMatrix(float* out_matrix) const {
    if (!out_matrix) return;

    for (int i = 0; i < 16; ++i) {
        out_matrix[i] = 0.0f;
    }
    out_matrix[0] = 1.0f;
    out_matrix[5] = 1.0f;
    out_matrix[10] = 1.0f;
    out_matrix[15] = 1.0f;

    out_matrix[12] = state_.jitter_offset_x;
    out_matrix[13] = state_.jitter_offset_y;
}

} // namespace render
} // namespace dev
