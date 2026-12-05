//
// Created by trric on 04.10.2026.
//

#ifndef ZPG_TRANSFORMATION_H
#define ZPG_TRANSFORMATION_H
#include <functional>
#include <memory>
#include <vector>

#include "BezierSpline.h"
#include "Camera.h"
#include "glm/mat4x4.hpp"
#include "glm/vec3.hpp"


class Transformation {
public:
    using Operation = std::function<glm::mat4()>;

    Transformation() = default;
    ~Transformation() = default;

    Transformation& translate(glm::vec3 translation);
    Transformation& scale(glm::vec3 scale);
    Transformation& scale(float scale);
    Transformation& rotate(float angle, glm::vec3 axis);
    Transformation& rotateDynamic(float speed, glm::vec3 axis);
    Transformation& lambda(Operation operation);
    Transformation& followPath(std::shared_ptr<BezierSpline> spline, float speed, bool faceDirection = false);
    Transformation& combine(const Transformation& transformation);
    Transformation& combine(const Camera& camera);

    [[nodiscard]] glm::mat4 getMatrix() const;
    [[nodiscard]] glm::vec3 getPosition() const;
    [[nodiscard]] glm::vec3 getDirection() const;

private:
    std::vector<Operation> _operations;
};



#endif //ZPG_TRANSFORMATION_H
