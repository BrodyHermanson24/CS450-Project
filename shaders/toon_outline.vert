#version 120

// expand the mesh slightly in screen space to create an ink outline.
void main()
{
    vec4 clipPosition = gl_ModelViewProjectionMatrix * gl_Vertex;
    vec3 viewNormal = normalize(gl_NormalMatrix * gl_Normal);

    // move vertices outward along the projected view-space normal
    vec2 outlineDirection = viewNormal.xy;
    float directionLength = length(outlineDirection);
    if (directionLength > 0.0001)
        outlineDirection /= directionLength;
    else
        outlineDirection = vec2(0.0);

    clipPosition.xy += outlineDirection * 0.008 * clipPosition.w;
    gl_Position = clipPosition;
}
