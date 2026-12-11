#version 460 core


out vec4 FragColor;
in  vec2 TexCoords;


uniform float     exposure;
uniform float     chromaticAberrationIntensitiy;
uniform sampler2D screenTexture;


vec3 ApplyGammaCorrection(vec3 color)
{

    vec3 mappedColor = vec3(1.0) - exp(-color * exposure);
    mappedColor = pow(mappedColor, vec3(1.0 / 2.2)); // Gamma fisso 2.2
    return mappedColor;

}

vec3 ApplyChromaticAberration(sampler2D tex, vec2 uv, float intensity)
{

    vec2 offset = (uv - 0.5) * intensity;


    float r = texture(tex, uv + offset).r;
    float g = texture(tex, uv).g;
    float b = texture(tex, uv - offset).b;

    return vec3(r, g, b);

}


void main()
{

    vec3 color  = texture(screenTexture, TexCoords).rgb;
    vec3 finalColor;


    finalColor = ApplyChromaticAberration(screenTexture, TexCoords, chromaticAberrationIntensitiy);
    finalColor = ApplyGammaCorrection(finalColor);


    FragColor = vec4(finalColor, 1.0);

}