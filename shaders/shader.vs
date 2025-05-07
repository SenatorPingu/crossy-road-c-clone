#version 410 core

layout(location=0) in vec3 pos;
layout(location=1) in vec3 vertexColors;

uniform mat4 u_ModelMatrix; // uniform variable
uniform mat4 u_Projection;

out vec3 v_vertexColors;

void main(void)
{
    vec4 newPos = u_Projection * u_ModelMatrix * vec4(pos, 1.0f);
    gl_Position = vec4(newPos.x, newPos.y, newPos.z, newPos.w);
    v_vertexColors = vertexColors;
}