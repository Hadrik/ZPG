#include "BezierSpline.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace {
struct SegmentParameter {
    std::size_t segment;
    float parameter;
};

SegmentParameter getSegmentParameter(const float parameter, const std::size_t segmentCount) {
    const float clamped = std::clamp(parameter, 0.0f, 1.0f);
    if (clamped == 1.0f) {
        return {segmentCount - 1, 1.0f};
    }

    const float scaled = clamped * static_cast<float>(segmentCount);
    const auto segment = static_cast<std::size_t>(scaled);
    return {segment, scaled - static_cast<float>(segment)};
}
}

BezierSpline::BezierSpline(std::vector<glm::vec3> controlPoints)
    : _controlPoints(std::move(controlPoints)) {
    if (_controlPoints.size() < 4 || (_controlPoints.size() - 1) % 3 != 0) {
        throw std::invalid_argument("A Bezier spline requires 3n + 1 control points for n >= 1");
    }
}

glm::vec3 BezierSpline::position(const float parameter) const {
    const auto [segment, t] = getSegmentParameter(parameter, segmentCount());
    const std::size_t first = segment * 3;
    // Basis polynomials for 3rd degree Bezier curve (10-15/33)
    const float inverseT = 1.0f - t;
    const float b0 = inverseT * inverseT * inverseT;
    const float b1 = 3.0f * inverseT * inverseT * t;
    const float b2 = 3.0f * inverseT * t * t;
    const float b3 = t * t * t;

    return b0 * _controlPoints[first]
         + b1 * _controlPoints[first + 1]
         + b2 * _controlPoints[first + 2]
         + b3 * _controlPoints[first + 3];
}

glm::vec3 BezierSpline::derivative(const float parameter) const {
    const auto [segment, t] = getSegmentParameter(parameter, segmentCount());
    const std::size_t first = segment * 3;
    // (10-25/33)
    const float inverseT = 1.0f - t;
    const glm::vec3 localDerivative =
        3.0f * inverseT * inverseT * (_controlPoints[first + 1] - _controlPoints[first])
      + 6.0f * inverseT * t * (_controlPoints[first + 2] - _controlPoints[first + 1])
      + 3.0f * t * t * (_controlPoints[first + 3] - _controlPoints[first + 2]);

    return localDerivative * static_cast<float>(segmentCount());
}

void BezierSpline::setControlPoint(const std::size_t index, const glm::vec3& position) {
    _controlPoints.at(index) = position;
}

void BezierSpline::setControlPointC1(const std::size_t index, const glm::vec3& position) {
    const glm::vec3 offset = position - _controlPoints.at(index);
    _controlPoints[index] = position;

    // If end point
    if (index % 3 == 0) {
        if (index == 0) {
            _controlPoints[index + 1] += offset;
            return;
        }

        if (index > 0) {
            _controlPoints[index - 1] += offset;
        }

        if (index + 1 < _controlPoints.size() - 1) {
            _controlPoints[index + 1] += offset;
        }
        return;
    }

    // Control point
    std::size_t join;
    std::size_t oppositeHandle;
    if (index % 3 == 1 && index > 1) {
        join = index - 1;
        oppositeHandle = index - 2;
    } else if (index % 3 == 2 && index + 1 < _controlPoints.size() - 1) {
        join = index + 1;
        oppositeHandle = index + 2;
    } else {
        return;
    }

    _controlPoints[oppositeHandle] = 2.0f * _controlPoints[join] - _controlPoints[index];
}
