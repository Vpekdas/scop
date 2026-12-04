#version 330 core

layout(location = 0) out vec4 color;

void main() {
    float grayShade = 0.4 + mod(float(gl_PrimitiveID), 42.0) / 42.0 * 0.2;
    color = vec4(vec3(grayShade), 1.0);
}
