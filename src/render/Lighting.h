#pragma once

#include "render/Shader.h"

#include <glm/vec3.hpp>

namespace render
{
struct BlinnPhongMaterial
{
    float ambient = 0.28f;
    float diffuse = 0.68f;
    float specular = 0.16f;
    float shininess = 20.0f;
    glm::vec3 specularColor{1.0f, 0.97f, 0.90f};
};

inline constexpr BlinnPhongMaterial kBoneMaterial{};

inline constexpr BlinnPhongMaterial kIndicatorMaterial{
    0.55f,
    0.45f,
    0.04f,
    8.0f,
    glm::vec3{1.0f, 1.0f, 1.0f}
};

inline constexpr glm::vec3 kBoneBaseColor{0.88f, 0.85f, 0.78f};
inline constexpr glm::vec3 kDefaultLightColor{1.0f, 0.98f, 0.95f};
inline constexpr glm::vec3 kKeyLightOffset{2.5f, 3.5f, 3.0f};

inline void applyBlinnPhongMaterial(Shader& shader, const BlinnPhongMaterial& mat)
{
    shader.setFloat("uAmbientStrength", mat.ambient);
    shader.setFloat("uDiffuseStrength", mat.diffuse);
    shader.setFloat("uSpecularStrength", mat.specular);
    shader.setFloat("uShininess", mat.shininess);
    shader.setVec3("uSpecularColor", mat.specularColor);
}

inline void applyBlinnPhongLighting(Shader& shader,
                                     const glm::vec3& cameraPos,
                                     const BlinnPhongMaterial& mat = kBoneMaterial)
{
    shader.setVec3("uViewPos", cameraPos);
    shader.setVec3("uLightPos", cameraPos + kKeyLightOffset);
    shader.setVec3("uLightColor", kDefaultLightColor);
    applyBlinnPhongMaterial(shader, mat);
}
} // namespace render

