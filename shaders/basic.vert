#version 330 core

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec3 vertexNormal;
layout(location = 2) in vec3 vertexColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 worldNormal;
out vec3 surfaceColor;

void main()
{
    vec4 worldPosition = model * vec4(vertexPosition, 1.0);

    // The inverse-transpose normal matrix keeps normals correct if a later model
    // transform uses non-uniform scaling.
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    worldNormal = normalize(normalMatrix * vertexNormal);
    surfaceColor = vertexColor;

    gl_Position = projection * view * worldPosition;
}

