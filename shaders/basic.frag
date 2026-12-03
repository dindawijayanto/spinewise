#version 330 core

in vec3 vColor;
in vec3 vLocalPos;
in vec3 vFragPos;
in vec3 vNormal;

out vec4 FragColor;

uniform float uAlpha;
uniform int uEnableSideViz;
uniform float uConvexDir;
uniform vec3 uConvexColor;
uniform vec3 uConcaveColor;

uniform vec3 uViewPos;
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform float uAmbientStrength;
uniform float uDiffuseStrength;
uniform float uSpecularStrength;
uniform float uShininess;
uniform vec3 uSpecularColor;

void main()
{
    vec3 baseColor = vColor;
    if (uEnableSideViz != 0)
    {
        float sideFactor = uConvexDir * vLocalPos.x;
        float blendT = clamp(sideFactor * 2.0 + 0.5, 0.0, 1.0);
        vec3 sideColor = mix(uConcaveColor, uConvexColor, blendT);
        baseColor = mix(baseColor, sideColor, 0.45);
    }

    vec3 norm = normalize(vNormal);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    vec3 viewDir = normalize(uViewPos - vFragPos);
    vec3 halfDir = normalize(lightDir + viewDir);

    float diff = max(dot(norm, lightDir), 0.0);
    float backFill = max(dot(norm, -lightDir), 0.0) * 0.10;
    float spec = pow(max(dot(norm, halfDir), 0.0), max(uShininess, 1.0)) * uSpecularStrength;

    vec3 litColor = (uAmbientStrength + (diff * uDiffuseStrength + backFill) * uLightColor) * baseColor
                  + spec * uSpecularColor * uLightColor;

    FragColor = vec4(litColor, uAlpha);
}
