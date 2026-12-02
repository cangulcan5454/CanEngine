#version 330 core

in vec2 vtexCoord;
//uniform vec4 uColor;
uniform sampler2D uTexture0;
uniform sampler2D uTexture1;
out vec4 FragColor;

void main()
{
    vec4 colorA = texture(uTexture0, vtexCoord);
    vec4 colorB = texture(uTexture1, vtexCoord);
    FragColor = mix(colorA, colorB, colorB.a);
}