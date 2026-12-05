#ifndef ZPG_BEZIERSPLINE_H
#define ZPG_BEZIERSPLINE_H

#include <cstddef>
#include <vector>

#include "glm/vec3.hpp"

class BezierSpline {
public:
    explicit BezierSpline(std::vector<glm::vec3> controlPoints);

    [[nodiscard]] const std::vector<glm::vec3>& getControlPoints() const { return _controlPoints; }
    [[nodiscard]] std::size_t segmentCount() const { return (_controlPoints.size() - 1) / 3; }
    [[nodiscard]] glm::vec3 position(float parameter) const;
    [[nodiscard]] glm::vec3 derivative(float parameter) const;

    void setControlPoint(std::size_t index, const glm::vec3& position);
    void setControlPointC1(std::size_t index, const glm::vec3& position);

private:
    std::vector<glm::vec3> _controlPoints;
};

#endif // ZPG_BEZIERSPLINE_H
