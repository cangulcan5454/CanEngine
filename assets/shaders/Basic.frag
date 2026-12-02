#version 330 core

in vec2 vtexCoord;
//uniform vec4 uColor;
uniform sampler2D uTexture;
out vec4 FragColor;

void main()
{
    FragColor = texture(uTexture, vtexCoord);
}