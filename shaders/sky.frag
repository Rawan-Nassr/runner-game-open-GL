#version 330 core

in vec2 screenCoordinates;

out vec4 fragmentColor;

void main()
{
    const vec3 horizonColor = vec3(0.94, 0.72, 0.68);
    const vec3 topColor = vec3(0.38, 0.58, 0.82);
    float gradient = smoothstep(0.0, 1.0, screenCoordinates.y);
    vec3 color = mix(horizonColor, topColor, gradient);

    // A soft winter moon adds a simple focal point without introducing sky geometry.
    float moonDistance = distance(screenCoordinates, vec2(0.78, 0.76));
    float moon = 1.0 - smoothstep(0.045, 0.055, moonDistance);
    color = mix(color, vec3(1.0, 0.94, 0.78), moon * 0.85);

    fragmentColor = vec4(color, 1.0);
}

