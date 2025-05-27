#version 410 core

layout(location=0) in vec4 textVertex; // <vec2 pos, vec2 tex>
out vec2 textCoords;

// Uniform variables
uniform mat4 u_TextProjection;

void main(void)
{
    // Text
    gl_Position = u_TextProjection * vec4(textVertex.xy, 0.0f, 1.0f);
    textCoords = textVertex.zw;
}