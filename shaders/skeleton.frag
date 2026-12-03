#version 330 core

in vec3 vFragPos;
in vec3 vNormal;
flat in int vRegionId;

out vec4 FragColor;

uniform vec3 uViewPos;
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform float uAmbientStrength;
uniform float uDiffuseStrength;
uniform float uSpecularStrength;
uniform float uShininess;
uniform vec3 uSpecularColor;

uniform int uHoveredRegion;
uniform int uSelectedRegion;
uniform vec3 uBoneBaseColor;

void main()
{
    vec3 baseColor;
    if (vRegionId == 1)
        baseColor = vec3(0.18, 0.80, 0.92); 
    else if (vRegionId == 2)
        baseColor = vec3(0.22, 0.84, 0.58); 
    else if (vRegionId == 3)
        baseColor = vec3(0.95, 0.74, 0.22); 
    else
        baseColor = uBoneBaseColor;         // Default: natural bone off-white

    if (vRegionId != 0 && vRegionId == uHoveredRegion && uHoveredRegion != uSelectedRegion)
    {
        baseColor = mix(baseColor, vec3(1.0, 1.0, 1.0), 0.20);
    }

    vec3 norm = normalize(vNormal);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    vec3 viewDir = normalize(uViewPos - vFragPos);
    vec3 halfDir = normalize(lightDir + viewDir);

    float diff = max(dot(norm, lightDir), 0.0);
    float backFill = max(dot(norm, -lightDir), 0.0) * 0.10;
    float spec = pow(max(dot(norm, halfDir), 0.0), max(uShininess, 1.0)) * uSpecularStrength;

    vec3 result = (uAmbientStrength + (diff * uDiffuseStrength + backFill) * uLightColor) * baseColor
                + spec * uSpecularColor * uLightColor;
    FragColor = vec4(result, 1.0);
}
