#version 410 core

layout(location=0) in vec3 pos;
layout(location=1) in vec3 vertexColors;

// Uniform variables
uniform mat4 u_ModelMatrix;
uniform mat4 u_ViewMatrix;
uniform mat4 u_Projection;

out vec3 v_vertexColors;

void main(void)
{
    // Meshes
    vec4 newPos = u_Projection * u_ViewMatrix * u_ModelMatrix * vec4(pos, 1.0f);
    gl_Position = vec4(newPos.x, newPos.y, newPos.z, newPos.w);
    v_vertexColors = vertexColors;
}