[[vk::binding(1, 0)]] Sampler2D texture;

struct SurfaceParameters {
    float textureBlend;
    float dissolveAmount;
};
[[vk::push_constant]] SurfaceParameters surface;

float3 graySurfaceColor(float grayShade) {
    // The swapchain encodes linear output as sRGB.
    float linearGray = pow((grayShade + 0.055) / 1.055, 2.4);
    return float3(linearGray, linearGray, linearGray);
}

float4 sampleSurfaceColor(float2 texCoord, float grayShade) {
    float3 gray = graySurfaceColor(grayShade);
    return float4(lerp(gray, texture.Sample(texCoord).rgb, surface.textureBlend), 1.0);
}
