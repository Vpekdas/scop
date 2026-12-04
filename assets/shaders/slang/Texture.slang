#include "Surface.slang"

[shader("fragment")]
float4 fragMain([[vk::location(0)]] float2 texCoord, [[vk::location(1)]] nointerpolation float grayShade) : SV_TARGET {
    return sampleSurfaceColor(texCoord, grayShade);
}
