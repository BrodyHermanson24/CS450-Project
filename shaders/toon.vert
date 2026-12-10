#version 120

varying vec3 vFragPos;
varying vec3 vNormal;

// Allen's Brush Tool 
// varying keyword passes this variable to the fragment shader 
varying vec2 allenBrushMask; 
// ---

void main() 
{ 
    vFragPos = vec3(gl_ModelViewMatrix * gl_Vertex); 
    vNormal = gl_NormalMatrix * gl_Normal; 
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex; 

    // Allen's Brush Tool
    // Grab the brush data we stored in the texture coordinates 
    allenBrushMask = gl_MultiTexCoord0.xy; 
    // ---
}
