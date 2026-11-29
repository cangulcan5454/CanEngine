#version 330 core

in vec2 vtexCoord;
uniform vec4 uColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(vtexCoord, 0.0, 1.0) * uColor;
}