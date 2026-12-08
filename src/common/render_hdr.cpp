#include "render_hdr.h"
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

} // namespace

bool HdrSystem::Initialize(ID3D12Device* device, uint32_t width, uint32_t height) {
    if (!device) {
        LOGE("hdr: device is null");
        return false;
    }

    state_.width = width;
    state_.height = height;

    if (!CreateResources(device, width, height)) {
        LOGE("hdr: failed to create resources");
        return false;
    }

    if (!CreatePipeline(device)) {
        LOGE("hdr: failed to create pipeline");
        return false;
    }

    LOGI("hdr: initialized %ux%u", state_.width, state_.height);
    return true;
}

void HdrSystem::SetConfig(const HdrConfig& config) {
    config_ = config;
    state_.enabled = config.enabled;
}

bool HdrSystem::CreateResources(ID3D12Device* device, uint32_t width, uint32_t height) {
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

    HRESULT hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.hdr_texture)
    );

    if (FAILED(hr)) {
        LOGE("hdr: failed to create HDR texture");
        return false;
    }

    tex_desc.Width = width / 2;
    tex_desc.Height = height / 2;
    hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.bloom_texture)
    );

    if (FAILED(hr)) {
        LOGE("hdr: failed to create bloom texture");
        return false;
    }

    tex_desc.Width = width / 4;
    tex_desc.Height = height / 4;
    hr = device->CreateCommittedResource(
        &heap_props,
        D3D12_HEAP_FLAG_NONE,
        &tex_desc,
        D3D12_RESOURCE_STATE_COMMON,
        &clear_value,
        IID_PPV_ARGS(&state_.downsample_texture)
    );

    if (FAILED(hr)) {
        LOGE("hdr: failed to create downsample texture");
        return false;
    }

    return true;
}

bool HdrSystem::CreatePipeline(ID3D12Device* device) {
    // Simplified HDR pipeline without HLSL shaders.
    // Full HDR requires compiled tonemapping and bloom shaders.

    UINT empty_root_sig[] = {
        0x00000001, // Version 1
        0x00000000, // Num parameters
        0x00000000, // Num static samplers
        0x00000000, // Flags
    };

    Microsoft::WRL::ComPtr<ID3DBlob> root_sig_blob;
    device->CreateRootSignature(0, empty_root_sig, sizeof(empty_root_sig),
                                IID_PPV_ARGS(&hdr_root_signature_));

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso_desc = {};
    pso_desc.pRootSignature = hdr_root_signature_.Get();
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

    device->CreateGraphicsPipelineState(&pso_desc, IID_PPV_ARGS(&hdr_pipeline_));

    LOGI("hdr: pipeline created (simplified - real HDR requires compiled HLSL shaders)");
    return true;
}

void HdrSystem::PrepareFrame(ID3D12GraphicsCommandList* command_list) {
    if (!config_.enabled) return;
}

void HdrSystem::Execute(ID3D12GraphicsCommandList* command_list,
                        ID3D12Resource* input_texture,
                        ID3D12Resource* output_texture) {
    if (!config_.enabled) return;

    D3D12_RESOURCE_BARRIER barriers[2] = {};
    barriers[0].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers[0].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers[0].Transition.pResource = input_texture;
    barriers[0].Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    barriers[0].Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers[0].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers[1].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers[1].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers[1].Transition.pResource = output_texture;
    barriers[1].Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    barriers[1].Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barriers[1].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    command_list->ResourceBarrier(2, barriers);

    command_list->SetPipelineState(hdr_pipeline_.Get());
    command_list->SetGraphicsRootSignature(hdr_root_signature_.Get());
    command_list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    command_list->DrawInstanced(3, 1, 0, 0);

    D3D12_RESOURCE_BARRIER barriers2[2] = {};
    barriers2[0].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers2[0].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers2[0].Transition.pResource = input_texture;
    barriers2[0].Transition.StateBefore = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    barriers2[0].Transition.StateAfter = D3D12_RESOURCE_STATE_COMMON;
    barriers2[0].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    barriers2[1].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barriers2[1].Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barriers2[1].Transition.pResource = output_texture;
    barriers2[1].Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barriers2[1].Transition.StateAfter = D3D12_RESOURCE_STATE_COMMON;
    barriers2[1].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    command_list->ResourceBarrier(2, barriers2);

    state_.hdr_texture = input_texture;
}

ID3D12Resource* HdrSystem::GetOutputTexture() const {
    return state_.hdr_texture.Get();
}

ID3D12Resource* HdrSystem::GetHdrTexture() const {
    return state_.hdr_texture.Get();
}

} // namespace render
} // namespace dev
