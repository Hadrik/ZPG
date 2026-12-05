//
// Created by trric on 2026-11-15.
//

#include "Editor.h"

#include <iostream>

#include "GLFW/glfw3.h"
#include "glm/ext/matrix_projection.hpp"
#include "Models/chair.h"

void Editor::setScene(Scene* scene) {
    if (_scene != scene) {
        _selectedControlPoint.reset();
    }
    _scene = scene;
}

void Editor::setWindowSize(const int windowWidth, const int windowHeight) {
    _windowWidth = windowWidth;
    _windowHeight = windowHeight;
}

void Editor::click(const int x, const int y, const int modifiers) {
    _clickX = x;
    _clickY = y;
    _clicked = true;
    _modifiers = modifiers;
}

void Editor::process() {
    if (!_clicked) return;
    _clicked = false;

    const auto x = static_cast<GLint>(_clickX);
    const auto y = static_cast<GLint>(_windowHeight - _clickY - 1.0);

    if (_selectedControlPoint.has_value() && _scene != nullptr) {
        const auto [splineIndex, pointIndex] = *_selectedControlPoint;
        const auto& splines = _scene->getSplines();
        if (splineIndex < splines.size()) {
            const glm::vec3 position = unprojectPosition(x, y);
            if ((_modifiers & GLFW_MOD_CONTROL) != 0) {
                splines[splineIndex]->setControlPoint(pointIndex, position);
            } else {
                splines[splineIndex]->setControlPointC1(pointIndex, position);
            }
        }
        _selectedControlPoint.reset();
        return;
    }

    if (selectControlPoint(x, y)) {
        return;
    }

    if (_scene == nullptr) {
        return;
    }

    GLuint id;
    glReadPixels(x, y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &id);

    GLfloat depth;
    glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    const glm::vec3 position = unprojectPosition(x, y);

    std::cout << "Clicked object - Window [" << _clickX << ", " << _clickY << ", " << depth
            << "] - World [" << position.x << ", " << position.y << ", " << position.z << "] : "
            << _scene->getObject(static_cast<int>(id)).getName() << " (" << id << ")" << std::endl;

    if ((_modifiers & GLFW_MOD_SHIFT) != 0) {
        DrawableObject newObject(Model(chair, chair_vertex_count, VertexAttributes::Attributes::Uv), "placed chair");
        newObject.setTexture(Texture("../Textures/chair.png"));
        newObject.transformation()
                .translate(position)
                .rotate(-M_PI / 2, glm::vec3(1.f, 0.f, 0.f));
        _scene->addObject(std::move(newObject));
    }
}

bool Editor::selectControlPoint(const int x, const int y) {
    if (_scene == nullptr || _windowWidth <= 0 || _windowHeight <= 0) {
        return false;
    }

    const glm::vec4 viewport(0.0f, 0.0f, static_cast<float>(_windowWidth), static_cast<float>(_windowHeight));
    const glm::mat4 view = _camera.getViewMatrix();
    const glm::mat4 projection = _camera.getProjectionMatrix();
    constexpr float selectionRadiusSquared = 14.0f * 14.0f;
    float nearestDistanceSquared = selectionRadiusSquared;
    std::optional<ControlPointSelection> nearest;

    const auto& splines = _scene->getSplines();
    for (std::size_t splineIndex = 0; splineIndex < splines.size(); ++splineIndex) {
        const auto& points = splines[splineIndex]->getControlPoints();
        for (std::size_t pointIndex = 0; pointIndex < points.size(); ++pointIndex) {
            const glm::vec3 screen = glm::project(points[pointIndex], view, projection, viewport);
            if (screen.z < 0.0f || screen.z > 1.0f) {
                continue;
            }

            const float dx = screen.x - static_cast<float>(x);
            const float dy = static_cast<float>(_windowHeight - 1) - screen.y - static_cast<float>(_clickY);
            const float distanceSquared = dx * dx + dy * dy;
            if (distanceSquared < nearestDistanceSquared) {
                nearestDistanceSquared = distanceSquared;
                nearest = ControlPointSelection{splineIndex, pointIndex};
            }
        }
    }

    if (!nearest.has_value()) {
        return false;
    }
    _selectedControlPoint = nearest;
    const auto [splineIndex, pointIndex] = *nearest;
    std::cout << "Selected spline control point " << pointIndex << " on spline " << splineIndex << std::endl;
    return true;
}

glm::vec3 Editor::unprojectPosition(const int x, const int y) const {
    GLfloat depth;
    glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

    return glm::unProject(
        glm::vec3(static_cast<float>(x), static_cast<float>(y), depth),
        _camera.getViewMatrix(),
        _camera.getProjectionMatrix(),
        glm::vec4(0.0f, 0.0f, static_cast<float>(_windowWidth), static_cast<float>(_windowHeight))
    );
}

void Editor::initializeGraphics() {
    if (_overlayVao != 0) {
        return;
    }

    glGenVertexArrays(1, &_overlayVao);
    glGenBuffers(1, &_overlayVbo);
    glBindVertexArray(_overlayVao);
    glBindBuffer(GL_ARRAY_BUFFER, _overlayVbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glBindVertexArray(0);
}

void Editor::draw(const ShaderProgram& shader) {
    if (_scene == nullptr || _scene->getSplines().empty()) {
        return;
    }

    initializeGraphics();
    const GLboolean depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);
    const GLboolean stencilTestEnabled = glIsEnabled(GL_STENCIL_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);

    shader.use();
    shader.setIfPresent("modelMatrix", glm::mat4(1.0f));
    glBindVertexArray(_overlayVao);

    for (std::size_t splineIndex = 0; splineIndex < _scene->getSplines().size(); ++splineIndex) {
        // Line
        const auto& spline = *_scene->getSplines()[splineIndex];
        const std::size_t samples = spline.segmentCount() * 32;
        std::vector<float> vertices;
        vertices.reserve((samples + 1) * 6);
        for (std::size_t sample = 0; sample <= samples; ++sample) {
            const glm::vec3 point = spline.position(static_cast<float>(sample) / static_cast<float>(samples));
            vertices.insert(vertices.end(), {point.x, point.y, point.z, 0.15f, 0.8f, 0.9f});
        }
        glBindBuffer(GL_ARRAY_BUFFER, _overlayVbo);
        glBufferData(
            GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)), vertices.data(), GL_DYNAMIC_DRAW
        );
        glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(samples + 1));

        // Control points
        vertices.clear();
        const auto& controlPoints = spline.getControlPoints();
        vertices.reserve(controlPoints.size() * 6);
        for (std::size_t pointIndex = 0; pointIndex < controlPoints.size(); ++pointIndex) {
            const glm::vec3 point = controlPoints[pointIndex];
            const bool selected = _selectedControlPoint == ControlPointSelection{splineIndex, pointIndex};
            const glm::vec3 color = selected ? glm::vec3(1.0f, 0.75f, 0.1f) : glm::vec3(1.0f, 0.2f, 0.2f);
            vertices.insert(vertices.end(), {point.x, point.y, point.z, color.r, color.g, color.b});
        }
        glBufferData(
            GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)), vertices.data(), GL_DYNAMIC_DRAW
        );
        glPointSize(10.0f);
        glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(controlPoints.size()));
    }

    glBindVertexArray(0);
    if (depthTestEnabled) {
        glEnable(GL_DEPTH_TEST);
    }
    if (stencilTestEnabled) {
        glEnable(GL_STENCIL_TEST);
    }
}

void Editor::releaseGraphics() {
    if (_overlayVbo != 0) {
        glDeleteBuffers(1, &_overlayVbo);
        _overlayVbo = 0;
    }
    if (_overlayVao != 0) {
        glDeleteVertexArrays(1, &_overlayVao);
        _overlayVao = 0;
    }
}
