//
// Created by trric on 2026-11-22.
//

#ifndef ZPG_DIRECTIONALLIGHT_H
#define ZPG_DIRECTIONALLIGHT_H
#include "Transformation.h"
#include "glm/vec3.hpp"


namespace Lights {
    struct DirectionalLight {
        glm::vec3 diffuse{1.0f};
        glm::vec3 specular{1.0f};
        Transformation transformation;

        DirectionalLight() = default;
        DirectionalLight(const glm::vec3& diffuse,
                         const glm::vec3& specular = glm::vec3(1.0f))
            : diffuse(diffuse), specular(specular) {}
    };
}

using DirectionalLight = Lights::DirectionalLight;


#endif //ZPG_DIRECTIONALLIGHT_H
