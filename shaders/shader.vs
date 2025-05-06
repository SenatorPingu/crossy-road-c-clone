#version 410 core

layout(location=0) in vec3 pos;
layout(location=1) in vec3 vertexColors;

uniform float u_Offset; // uniform variable

out vec3 v_vertexColors;

void main(void)
{
    gl_Position = vec4(pos.x + u_Offset, pos.y, pos.z, 1.0f);
    v_vertexColors = vertexColors;
}