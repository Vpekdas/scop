#include "Surface.slang"

[[vk::binding(2, 0)]] Sampler2D dissolveNoise;

[shader("fragment")]
float4 fragMain([[vk::location(0)]] float2 texCoord, [[vk::location(1)]] nointerpolation float grayShade) : SV_TARGET {
    float4 color = sampleSurfaceColor(texCoord, grayShade);
    float visibility = dissolveNoise.Sample(texCoord).r * 0.999 - surface.dissolveAmount;
    if (visibility < 0.0) {
        discard;
    }

    float edge = 1.0 - smoothstep(0.0, 0.1501, visibility);
    edge *= step(0.0001, surface.dissolveAmount);
    color.rgb += float3(0.0, 1.0, 1.0) * edge * 0.7;
    return color;
}
