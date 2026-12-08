// FSR EASU - Edge Adaptive Spatial Upscaling
// Simplified implementation for upscaling input to output resolution

Texture2D input_texture : register(t0);
Texture2D depth_texture : register(t1);
SamplerState linear_sampler : register(s0);

cbuffer FsrEasuParams : register(b0) {
    float input_width;
    float input_height;
    float output_width;
    float output_height;
    float contrast_threshold;
    float saturation;
    float gamma;
};

struct PS_OUTPUT {
    float4 color : SV_TARGET;
};

float4 fsr_easu_ps(float2 uv : TEXCOORD0) : SV_TARGET {
    // Calculate input UV from output UV
    float2 input_uv = uv * float2(input_width / output_width, input_height / output_height);

    // Sample input texture
    float4 color = input_texture.Sample(linear_sampler, input_uv);

    // Simple edge detection using depth
    float depth = depth_texture.Sample(linear_sampler, input_uv).r;
    float depth_left = depth_texture.Sample(linear_sampler, input_uv + float2(-1.0f / input_width, 0)).r;
    float depth_right = depth_texture.Sample(linear_sampler, input_uv + float2(1.0f / input_width, 0)).r;
    float depth_up = depth_texture.Sample(linear_sampler, input_uv + float2(0, -1.0f / input_height)).r;
    float depth_down = depth_texture.Sample(linear_sampler, input_uv + float2(0, 1.0f / input_height)).r;

    float edge = abs(depth - depth_left) + abs(depth - depth_right) + abs(depth - depth_up) + abs(depth - depth_down);
    float edge_weight = saturate(edge * contrast_threshold);

    // Edge-adaptive upscaling: sharpen edges more
    float4 sharpened = color;
    if (edge_weight > 0.01f) {
        float4 center = color;
        float4 left = input_texture.Sample(linear_sampler, input_uv + float2(-1.0f / input_width, 0));
        float4 right = input_texture.Sample(linear_sampler, input_uv + float2(1.0f / input_width, 0));
        float4 up = input_texture.Sample(linear_sampler, input_uv + float2(0, -1.0f / input_height));
        float4 down = input_texture.Sample(linear_sampler, input_uv + float2(0, 1.0f / input_height));
        float4 laplacian = center * 4.0f - left - right - up - down;
        sharpened = center + saturate(edge_weight) * laplacian * 0.5f;
    }

    // Gamma correction
    sharpened.rgb = pow(sharpened.rgb, 1.0f / gamma);

    PS_OUTPUT output;
    output.color = sharpened;
    return output;
}
