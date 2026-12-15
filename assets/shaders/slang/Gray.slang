#include "Surface.slang"

[shader("fragment")] float4 fragMain([[vk::location(1)]] nointerpolation float grayShade) : SV_TARGET
{
	return float4(solidSurfaceColor(grayShade), 1.0);
}
