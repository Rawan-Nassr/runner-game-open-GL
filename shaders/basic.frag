#version 330 core

in vec3 worldNormal;
in vec3 surfaceColor;

uniform vec3 lightDirection;
uniform float ambientStrength;

out vec4 fragmentColor;

void main()
{
    vec3 normal = normalize(worldNormal);

    // lightDirection describes the direction the light rays travel, so its
    // opposite points from the surface toward the light source.
    float diffuseStrength = max(dot(normal, normalize(-lightDirection)), 0.0);
    float totalLight = ambientStrength + (1.0 - ambientStrength) * diffuseStrength;

    fragmentColor = vec4(surfaceColor * totalLight, 1.0);
}

