// HDR Tonemapping Shader
// Converts HDR (R16G16B16A16_FLOAT) to SDR output with tone mapping

Texture2D hdr_texture : register(t0);
SamplerState linear_sampler : register(s0);

cbuffer HdrParams : register(b0) {
    float exposure;
    float highlight;
    float shadow;
    float saturation;
    float contrast;
    float gamma;
    float pad1;
    float pad2;
};

struct PS_OUTPUT {
    float4 color : SV_TARGET;
};

// ACES filmic tone mapping approximation
float3 aces_filmic(float3 x) {
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return (x * (a * x + b)) / (x * (c * x + d) + e);
}

float4 hdr_tonemap_ps(float2 uv : TEXCOORD0) : SV_TARGET {
    float4 hdr = hdr_texture.Sample(linear_sampler, uv);

    // Apply exposure
    float3 color = hdr.rgb * exposure;

    // Apply highlight and shadow adjustments
    color = pow(color, shadow) * highlight;

    // ACES filmic tone mapping
    color = aces_filmic(color);

    // Apply contrast
    color = 0.5f + (color - 0.5f) * contrast;

    // Apply saturation
    float3 lum = float3(0.299f, 0.587f, 0.114f);
    float gray = dot(color, lum);
    color = lerp(gray, color, saturation);

    // Gamma correction
    color = pow(color, 1.0f / gamma);

    // Clamp to [0, 1]
    color = saturate(color);

    PS_OUTPUT output;
    output.color = float4(color, hdr.a);
    return output;
}
