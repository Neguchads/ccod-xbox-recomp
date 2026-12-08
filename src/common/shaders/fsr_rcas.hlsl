// FSR RCAS - Robust Contrast Adaptive Sharpening
// Sharpens upscaled image while preserving contrast

Texture2D input_texture : register(t0);
SamplerState linear_sampler : register(s0);

cbuffer FsrRcasParams : register(b0) {
    float sharpness;
    float input_width;
    float input_height;
    float pad;
};

struct PS_OUTPUT {
    float4 color : SV_TARGET;
};

float4 fsr_rcas_ps(float2 uv : TEXCOORD0) : SV_TARGET {
    // Anisotropic sharpening filter (5 taps)
    float2 inv_input_size = float2(1.0f / input_width, 1.0f / input_height);
    float2 offset1 = inv_input_size;
    float2 offset2 = 2.0f * inv_input_size;

    float4 center = input_texture.Sample(linear_sampler, uv);
    float4 tap1 = input_texture.Sample(linear_sampler, uv + offset1);
    float4 tap2 = input_texture.Sample(linear_sampler, uv - offset1);
    float4 tap3 = input_texture.Sample(linear_sampler, uv + offset2);
    float4 tap4 = input_texture.Sample(linear_sampler, uv - offset2);

    // Calculate local contrast
    float4 average = (tap1 + tap2 + tap3 + tap4) * 0.25f;
    float4 contrast = center - average;

    // Adaptive sharpening amount based on local contrast
    float4 abs_contrast = abs(contrast);
    float4 sharpen = sharpness * abs_contrast / (abs_contrast + 0.01f);

    // Apply sharpening
    float4 sharpened = center + sharpen * contrast;

    PS_OUTPUT output;
    output.color = sharpened;
    return output;
}
