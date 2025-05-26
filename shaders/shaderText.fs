#version 410 core

in vec2 textCoords;
out vec4 color;

// Uniform variables
uniform sampler2D text;
uniform vec3 textColor;

void main(void)
{
   vec4 sampled = vec4(1.0f, 1.0f, 1.0f, texture(text, textCoords).r);
   color = vec4(textColor, 1.0f) * sampled;
}