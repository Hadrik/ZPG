//
// Created by trric on 04.10.2026.
//

#include "Transformation.h"

#include "glm/glm.hpp"
#include "glm/ext/matrix_transform.hpp"
#include <chrono>
#include <cmath>
#include <stdexcept>

Transformation& Transformation::translate(const glm::vec3 translation) {
    _operations.emplace_back([translation] { return glm::translate(glm::mat4(1.0f), translation); });
    return *this;
}

Transformation& Transformation::scale(const glm::vec3 scale) {
    _operations.emplace_back([scale] { return glm::scale(glm::mat4(1.0f), scale); });
    return *this;
}

Transformation& Transformation::scale(const float scale) {
    _operations.emplace_back([scale] { return glm::scale(glm::mat4(1.0f), glm::vec3(scale)); });
    return *this;
}

Transformation& Transformation::rotate(const float angle, const glm::vec3 axis) {
    _operations.emplace_back([angle, axis] { return glm::rotate(glm::mat4(1.0f), angle, axis); });
    return *this;
}

Transformation& Transformation::rotateDynamic(const float speed, const glm::vec3 axis) {
    const auto start = std::chrono::steady_clock::now();
    _operations.emplace_back([speed, axis, start] {
        const auto elapsed = std::chrono::duration<float>(
            std::chrono::steady_clock::now() - start).count();
        return glm::rotate(glm::mat4(1.0f), elapsed * speed, axis);
    });
    return *this;
}

Transformation& Transformation::lambda(Operation operation) {
    _operations.emplace_back(std::move(operation));
    return *this;
}

Transformation& Transformation::followPath(
    std::shared_ptr<BezierSpline> spline, const float speed, const bool faceDirection
) {
    if (!spline) {
        throw std::invalid_argument("A path-following transformation requires a spline");
    }

    const auto start = std::chrono::steady_clock::now();
    _operations.emplace_back([spline = std::move(spline), speed, faceDirection, start] {
        const auto elapsed = std::chrono::duration<float>(
            std::chrono::steady_clock::now() - start).count();
        float parameter = std::fmod(elapsed * speed, 1.0f);
        if (parameter < 0.0f) {
            parameter += 1.0f;
        }

        glm::mat4 result = glm::translate(glm::mat4(1.0f), spline->position(parameter));
        if (faceDirection) {
            const glm::vec3 direction = spline->derivative(parameter);
            // Non-zero direction
            if (glm::dot(direction, direction) > 1e-8f) {
                const glm::vec3 forward = glm::normalize(direction);
                constexpr glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
                // Use different up if forward is facing worldUp
                const glm::vec3 referenceUp =
                    std::abs(glm::dot(forward, worldUp)) > 0.999f
                        ? glm::vec3(0.0f, 0.0f, 1.0f)
                        : worldUp;
                const glm::vec3 right = glm::normalize(glm::cross(forward, referenceUp));
                const glm::vec3 up = glm::cross(right, forward);

                // Orientation matrix
                glm::mat4 orientation(1.0f);
                orientation[0] = glm::vec4(right, 0.0f);
                orientation[1] = glm::vec4(up, 0.0f);
                orientation[2] = glm::vec4(-forward, 0.0f);
                result *= orientation;
            }
        }
        return result;
    });
    return *this;
}

Transformation& Transformation::combine(const Transformation& transformation) {
    _operations.emplace_back([transformation] {
        return transformation.getMatrix();
    });
    return *this;
}

Transformation& Transformation::combine(const Camera& camera) {
    _operations.emplace_back([&camera] {
        return glm::inverse(camera.getViewMatrix());
    });
    return *this;
}

glm::mat4 Transformation::getMatrix() const {
    glm::mat4 result(1.0f);
    for (const auto& operation : _operations) {
        result *= operation();
    }
    return result;
}

glm::vec3 Transformation::getPosition() const {
    const glm::vec4 position = getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    return { position };
}

glm::vec3 Transformation::getDirection() const {
    const glm::vec4 direction = getMatrix() * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
    return glm::normalize(glm::vec3(direction));
}
