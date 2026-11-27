#version 330 core

uniform vec3 uiColor;
uniform float uiAlpha;

out vec4 fragmentColor;

void main()
{
    fragmentColor = vec4(uiColor, uiAlpha);
}
