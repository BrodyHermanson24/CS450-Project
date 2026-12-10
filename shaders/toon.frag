#version 120

varying vec3 vFragPos;
varying vec3 vNormal;

// Allen's Brush Tool 
varying vec2 allenBrushMask; 
// --- 

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L;
    float attenuation = 1.0;

    if (gl_LightSource[0].position.w == 0.0)
    {
        L = normalize(gl_LightSource[0].position.xyz);
    }
    else
    {
        L = gl_LightSource[0].position.xyz - vFragPos;
        float dist = length(L);
        L = normalize(L);
        attenuation = 1.0 / (gl_LightSource[0].constantAttenuation +
                             gl_LightSource[0].linearAttenuation * dist +
                             gl_LightSource[0].quadraticAttenuation * dist * dist);
    }

    float diffuse = max(dot(N, L), 0.0);

    // Allen's Brush Tool 
    float highlight = allenBrushMask.x;
    float shadow = allenBrushMask.y;

    // Shift the actual calculated light level up or down
    diffuse = diffuse + highlight - shadow;

    // Clamp keeps the math strictly between 0.0 and 1.0 so it doesn't break their bands
    diffuse = clamp(diffuse, 0.0, 1.0);
    // ---

    // quantize the diffuse lighting into four discrete bands
    float band;
    if (diffuse > 0.75)
        band = 1.0;
    else if (diffuse > 0.50)
        band = 0.70;
    else if (diffuse > 0.25)
        band = 0.40;
    else
        band = 0.15;

    // retain ambient lighting and apply the bands to the material color
    vec3 baseColor = gl_FrontMaterial.diffuse.rgb;
    vec3 ambient = gl_LightSource[0].ambient.rgb * gl_FrontMaterial.ambient.rgb;
    vec3 toonColor = baseColor * band * gl_LightSource[0].diffuse.rgb * attenuation + ambient;

    // add a hard-edged, white toon specular highlight
    vec3 V = normalize(-vFragPos);
    vec3 H = normalize(L + V);
    float specular = pow(max(dot(N, H), 0.0), 48.0);
    float specularBand = step(0.78, specular) * step(0.001, diffuse);
    toonColor += vec3(specularBand);

    gl_FragColor = vec4(toonColor, gl_FrontMaterial.diffuse.a);
}
