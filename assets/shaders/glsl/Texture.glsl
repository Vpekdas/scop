#version 330 core

layout(location = 0) out vec4 color;

uniform sampler2D u_Texture;
uniform float u_ModeFactor;
uniform vec3 u_BaseColor;
uniform float u_TriangleShading;

in vec2 v_TexCoord;

void main()
{

	// 42 determines the number of unique gray shades before the pattern repeats,
	// while 0.2 controls the range of gray shades, ensuring they stay between 0.4 and 0.6.
	float grayShade = 0.4 + mod(float(gl_PrimitiveID), 42.0) / 42.0 * 0.2;

	float brightness = mix(1.0, 2.0 * grayShade, u_TriangleShading);
	vec3 solidColor = brightness * u_BaseColor;

	vec3 textureColor = texture(u_Texture, v_TexCoord).rgb;

	// Mix allows us to make a color more "visible" than the other, so when its set to 1.0f,
	// we will see the texture.
	vec3 finalColor = mix(solidColor, textureColor, u_ModeFactor);

	color = vec4(finalColor, 1.0f);
}
