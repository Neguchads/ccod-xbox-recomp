// TAA - Temporal Anti-Aliasing Shaders
// Compiled at runtime with D3DCompile

// Vertex shader - simple full-screen quad
struct VS_INPUT {
    float4 pos : POSITION;
    float2 uv : TEXCOORD0;
};

struct VS_OUTPUT {
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

VS_OUTPUT taa_vs(VS_INPUT input) {
    VS_OUTPUT output;
    output.pos = input.pos;
    output.uv = input.uv;
    return output;
}

// Pixel shader - temporal anti-aliasing with jitter and history blending
Texture2D current_color : register(t0);
Texture2D history_texture : register(t1);
Texture2D depth_buffer : register(t2);
Texture2D velocity_buffer : register(t3);
SamplerState point_sampler : register(s0);
SamplerState linear_sampler : register(s1);

cbuffer TaaParams : register(b0) {
    float jitter_offset_x;
    float jitter_offset_y;
    float history_blend;
    float sharpening;
    uint frame_index;
    float width;
    float height;
    float pad;
};

struct PS_OUTPUT {
    float4 color : SV_TARGET;
};

float4 taa_ps(VS_OUTPUT input) : SV_TARGET {
    // Sample current color with jitter offset
    float2 jittered_uv = input.uv + float2(jitter_offset_x / width, jitter_offset_y / height);
    float4 current = current_color.Sample(linear_sampler, jittered_uv);

    // Sample history texture with motion vector reprojection
    float2 velocity = velocity_buffer.Sample(linear_sampler, input.uv).xy;
    float2 prev_uv = input.uv - velocity;
    float4 history = history_texture.Sample(linear_sampler, prev_uv);

    // Depth-based rejection (simplified - using alpha as depth proxy)
    float current_depth = current.a;
    float history_depth = history.a;
    float depth_diff = abs(current_depth - history_depth);
    float depth_reject = (depth_diff > 0.01f) ? 1.0f : 0.0f;

    // Blend current and history
    float blend = history_blend * (1.0f - depth_reject);
    float4 blended = lerp(current, history, blend);

    // Simple sharpening
    float4 sharpened = current + sharpening * (current - blended);

    PS_OUTPUT output;
    output.color = sharpened;
    return output;
}

// Compute shader alternative for TAA (not used in this implementation)
// Kept for future expansion
