//
// Created by trric on 25.10.2026.
//

#ifndef ZPG_POINTLIGHT_H
#define ZPG_POINTLIGHT_H
#include "Transformation.h"
#include "glm/vec3.hpp"


namespace Lights {
    struct PointLight {
        glm::vec3 diffuse{1.0f};
        glm::vec3 specular{1.0f};
        float constant{1.0f};
        float linear{0.09f};
        float quadratic{0.032f};
        Transformation transformation;

        PointLight() = default;
        PointLight(const glm::vec3& color, float intensity)
            : diffuse(color * intensity), specular(color * intensity) {}
        PointLight(const glm::vec3& diffuse, const glm::vec3& specular, float intensity)
            : diffuse(diffuse * intensity), specular(specular * intensity) {}
    };
}

using PointLight = Lights::PointLight;


#endif //ZPG_POINTLIGHT_H
