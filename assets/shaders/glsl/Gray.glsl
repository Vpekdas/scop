#version 330 core

layout(location = 0) out vec4 color;

uniform vec3 u_BaseColor;
uniform float u_TriangleShading;

void main()
{
	float grayShade = 0.4 + mod(float(gl_PrimitiveID), 42.0) / 42.0 * 0.2;
	float brightness = mix(1.0, 2.0 * grayShade, u_TriangleShading);
	color = vec4(brightness * u_BaseColor, 1.0);
}
