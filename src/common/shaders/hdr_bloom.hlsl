// HDR Bloom Shader
// Extracts bright pixels and applies Gaussian blur for bloom effect

Texture2D hdr_texture : register(t0);
SamplerState linear_sampler : register(s0);

cbuffer BloomParams : register(b0) {
    float bloom_threshold;
    float bloom_strength;
    float input_width;
    float input_height;
    float blur_direction; // 0 = horizontal, 1 = vertical
    float pad1;
    float pad2;
    float pad3;
};

struct PS_OUTPUT {
    float4 color : SV_TARGET;
};

float4 hdr_bloom_ps(float2 uv : TEXCOORD0) : SV_TARGET {
    // Extract bright pixels (above threshold)
    float4 hdr = hdr_texture.Sample(linear_sampler, uv);
    float3 color = hdr.rgb;

    // Luminance
    float luminance = dot(color, float3(0.299f, 0.587f, 0.114f));

    // Threshold - only keep bright pixels
    float bright = max(luminance - bloom_threshold, 0.0f);
    color *= bright;

    // Gaussian blur
    float2 inv_size = float2(1.0f / input_width, 1.0f / input_height);
    float2 offset = blur_direction == 0.0f ? float2(inv_input_size.x, 0.0f) : float2(0.0f, inv_input_size.y);

    float4 blurred = float4(0, 0, 0, 0);
    float weights[5] = {0.25f, 0.4f, 0.25f, 0.05f, 0.05f};
    float offsets[5] = {-2.0f, -1.0f, 0.0f, 1.0f, 2.0f};

    for (int i = 0; i < 5; i++) {
        float2 sample_uv = uv + offset * offsets[i] * inv_input_size.x * 2.0f;
        float4 sample = hdr_texture.Sample(linear_sampler, sample_uv);
        float sample_lum = dot(sample.rgb, float3(0.299f, 0.587f, 0.114f));
        float sample_bright = max(sample_lum - bloom_threshold, 0.0f);
        sample *= sample_bright;
        blurred += sample * weights[i];
    }

    // Apply bloom strength
    blurred.rgb *= bloom_strength;

    PS_OUTPUT output;
    output.color = blurred;
    return output;
}
