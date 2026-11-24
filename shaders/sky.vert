#version 330 core

out vec2 screenCoordinates;

void main()
{
    // One oversized triangle covers the screen without a vertex buffer and avoids a
    // diagonal seam that can appear when a full-screen rectangle uses two triangles.
    vec2 positions[3] = vec2[](
        vec2(-1.0, -1.0),
        vec2(3.0, -1.0),
        vec2(-1.0, 3.0));

    vec2 position = positions[gl_VertexID];
    screenCoordinates = position * 0.5 + 0.5;
    gl_Position = vec4(position, 0.0, 1.0);
}

