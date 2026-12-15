[[vk::binding(1, 0)]] Sampler2D texture;

struct SurfaceParameters
{
	float textureBlend;
	float dissolveAmount;
	float triangleShading;
	[[vk::offset(16)]] float3 baseColor;
};
[[vk::push_constant]] SurfaceParameters surface;

float3 solidSurfaceColor(float grayShade)
{
	// The swapchain encodes linear output as sRGB.
	float brightness = lerp(1.0, 2.0 * grayShade, surface.triangleShading);
	float3 srgb = saturate(brightness * surface.baseColor);
	return lerp(srgb / 12.92, pow((srgb + 0.055) / 1.055, 2.4), step(0.04045, srgb));
}

float4 sampleSurfaceColor(float2 texCoord, float grayShade)
{
	float3 solid = solidSurfaceColor(grayShade);
	return float4(lerp(solid, texture.Sample(texCoord).rgb, surface.textureBlend), 1.0);
}
