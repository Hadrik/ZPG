//
// Created by trric on 2026-11-22.
//

#ifndef ZPG_SPOTLIGHT_H
#define ZPG_SPOTLIGHT_H
#include "Transformation.h"
#include "glm/vec3.hpp"


namespace Lights {
    struct SpotLight {
        glm::vec3 diffuse{1.0f};
        glm::vec3 specular{1.0f};
        float constant{1.0f};
        float linear{0.09f};
        float quadratic{0.032f};
        Transformation transformation;
        float angleInner{15.0f};
        float angleOuter{20.0f};

        SpotLight() = default;
        SpotLight(const glm::vec3& diffuse, const glm::vec3& specular,
                  float angleInner)
            : diffuse(diffuse), specular(specular), angleInner(angleInner),
              angleOuter(angleInner + 5.0f) {}
        SpotLight(const glm::vec3& diffuse, const glm::vec3& specular,
                  float angleInner, float angleOuter)
            : diffuse(diffuse), specular(specular), angleInner(angleInner),
              angleOuter(angleOuter) {}
        SpotLight(const glm::vec3& color, float intensity,
                  float angleInner)
            : diffuse(color * intensity), specular(color * intensity),
              angleInner(angleInner), angleOuter(angleInner + 5.0f) {}
        SpotLight(const glm::vec3& color, float intensity,
                  float angleInner, float angleOuter)
            : diffuse(color * intensity), specular(color * intensity),
              angleInner(angleInner), angleOuter(angleOuter) {}
    };
}

using SpotLight = Lights::SpotLight;


#endif //ZPG_SPOTLIGHT_H
