#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 atexCoord;

uniform mat4 uModel;
out vec2 vtexCoord;

void main()
{
    gl_Position = uModel * vec4(aPos, 1.0);
    vtexCoord = atexCoord;
}