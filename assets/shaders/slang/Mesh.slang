struct VSInput
{
	[[vk::location(0)]] float3 inPos;
	[[vk::location(1)]] float3 inNormal;
	[[vk::location(2)]] float2 inTexCoord;
};

struct UniformBuffer
{
	float4x4 view;
	float4x4 proj;
};
[[vk::binding(0, 0)]] ConstantBuffer<UniformBuffer> ubo;

struct DrawParameters
{
	// The fragment surface parameters occupy the first eight bytes.
	[[vk::offset(16)]] float4x4 model;
};
[[vk::push_constant]] DrawParameters draw;

struct VSOutput
{
	float4 pos : SV_Position;
	float pointSize : SV_PointSize;
	[[vk::location(0)]] float2 texCoord;
	[[vk::location(1)]] nointerpolation float grayShade;
};

[shader("vertex")] VSOutput vertMain(VSInput input, uint vertexIndex : SV_VulkanVertexID) {
	VSOutput output;
	output.pos = mul(ubo.proj, mul(ubo.view, mul(draw.model, float4(input.inPos, 1.0))));
	output.pointSize = 1.0;
	output.texCoord = input.inTexCoord;
	// The vertex buffer stores three consecutive vertices per triangle.
	output.grayShade = 0.4 + float(vertexIndex / 3u % 42u) / 42.0 * 0.2;
	return output;
}
