#version 330 core

in vec3 worldNormal;
in vec3 surfaceColor;
in vec2 textureCoordinates;
in vec3 fragmentWorldPosition;

uniform vec3 lightDirection;
uniform float ambientStrength;
uniform bool useTexture;
uniform sampler2D diffuseTexture;
uniform vec3 tintColor;
uniform vec3 cameraPosition;
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;

out vec4 fragmentColor;

void main()
{
    vec3 normal = normalize(worldNormal);

    // lightDirection describes the direction the light rays travel, so its
    // opposite points from the surface toward the light source.
    float diffuseStrength = max(dot(normal, normalize(-lightDirection)), 0.0);
    float totalLight = ambientStrength + (1.0 - ambientStrength) * diffuseStrength;

    vec3 baseColor = surfaceColor;
    if (useTexture)
    {
        baseColor = texture(diffuseTexture, textureCoordinates).rgb;
    }
    baseColor *= tintColor;

    vec3 litColor = baseColor * totalLight;
    float distanceFromCamera = length(fragmentWorldPosition - cameraPosition);
    float fogAmount = smoothstep(fogStart, fogEnd, distanceFromCamera);

    fragmentColor = vec4(mix(litColor, fogColor, fogAmount), 1.0);
}

