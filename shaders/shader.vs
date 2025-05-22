#version 410 core

layout(location=0) in vec3 pos;
layout(location=1) in vec3 vertexColors;

// Uniform variables
uniform mat4 u_ModelMatrix;
uniform mat4 u_ViewMatrix;
uniform mat4 u_Projection;

out vec3 v_vertexColors;

// Text Render
layout(location=2) in vec4 vertexText;
out vec2 TextCoords;

uniform mat4 u_TextProj;

void main(void)
{
    // Meshes
    vec4 newPos = u_Projection * u_ViewMatrix * u_ModelMatrix * vec4(pos, 1.0f);
    gl_Position = vec4(newPos.x, newPos.y, newPos.z, newPos.w);
    v_vertexColors = vertexColors;

    // Text
    gl_PosText = u_TextProj * vec4(vertexText.xy, 0.0f, 1.0f);
    TextCoords = vertexText.zw;
}