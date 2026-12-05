//
// Created by trric on 01.10.2026.
//

#include "Scene.h"
#include <algorithm>
#include <string>
#include <stdexcept>

namespace {
constexpr int MAX_LIGHTS = 10;
}

Scene::Scene(const ShaderProgram& shaderProgram)
    : _shaderProgram(shaderProgram) {}

Scene::~Scene() = default;

Scene::Scene(Scene&& other) noexcept
    : _objects(std::move(other._objects)),
      _splines(std::move(other._splines)),
      _skybox(std::move(other._skybox)),
      _spotLights(std::move(other._spotLights)),
      _directionalLights(std::move(other._directionalLights)),
      _pointLights(std::move(other._pointLights)),
      _cameraLocation(other._cameraLocation),
      _bgColor(other._bgColor),
      _shaderProgram(other._shaderProgram),
      _id(other._id) {}

Scene& Scene::operator=(Scene&& other) noexcept {
    if (this == &other) return *this;

    _objects = std::move(other._objects);
    _splines = std::move(other._splines);
    _skybox = std::move(other._skybox);
    _spotLights = std::move(other._spotLights);
    _directionalLights = std::move(other._directionalLights);
    _pointLights = std::move(other._pointLights);
    _cameraLocation = other._cameraLocation;
    _bgColor = other._bgColor;
    _id = other._id;
    return *this;
}

void Scene::addObject(DrawableObject&& object) {
    _objects.push_back(std::move(std::make_tuple(_id.next(), std::move(object))));
}

std::shared_ptr<BezierSpline> Scene::addSpline(BezierSpline&& spline) {
    auto path = std::make_shared<BezierSpline>(std::move(spline));
    _splines.push_back(path);
    return path;
}

void Scene::addLight(Lights::PointLight&& light) {
    _pointLights.push_back(std::move(light));
}

void Scene::addLight(Lights::SpotLight&& light) {
    _spotLights.push_back(std::move(light));
}

void Scene::addLight(Lights::DirectionalLight&& light) {
    _directionalLights.push_back(std::move(light));
}

void Scene::addSkybox(Skybox&& skybox) {
    _skybox = std::move(skybox);
}

void Scene::draw() const {
    if (_skybox.has_value()) {
        _skybox->draw();
    }

    for (const auto& [id, object] : _objects) {
        const auto& shader = object.getShaderOr(_shaderProgram);

        shader.use();
        const int numPointLights = static_cast<int>(
            std::min<std::size_t>(_pointLights.size(), MAX_LIGHTS));
        shader.setIfPresent("numPointLights", numPointLights);
        for (int i = 0; i < numPointLights; ++i) {
            const auto& light = _pointLights[i];
            const std::string prefix = "pointLights[" + std::to_string(i) + "]";
            shader.setIfPresent(prefix + ".position", light.transformation.getPosition());
            shader.setIfPresent(prefix + ".diffuse", light.diffuse);
            shader.setIfPresent(prefix + ".specular", light.specular);
            shader.setIfPresent(prefix + ".constant", light.constant);
            shader.setIfPresent(prefix + ".linear", light.linear);
            shader.setIfPresent(prefix + ".quadratic", light.quadratic);
        }

        const int numSpotLights = static_cast<int>(
            std::min<std::size_t>(_spotLights.size(), MAX_LIGHTS));
        shader.setIfPresent("numSpotLights", numSpotLights);
        for (int i = 0; i < numSpotLights; ++i) {
            const auto& light = _spotLights[i];
            const std::string prefix = "spotLights[" + std::to_string(i) + "]";
            shader.setIfPresent(prefix + ".position", light.transformation.getPosition());
            shader.setIfPresent(prefix + ".direction", light.transformation.getDirection());
            shader.setIfPresent(prefix + ".angleInner", light.angleInner);
            shader.setIfPresent(prefix + ".angleOuter", light.angleOuter);
            shader.setIfPresent(prefix + ".diffuse", light.diffuse);
            shader.setIfPresent(prefix + ".specular", light.specular);
            shader.setIfPresent(prefix + ".constant", light.constant);
            shader.setIfPresent(prefix + ".linear", light.linear);
            shader.setIfPresent(prefix + ".quadratic", light.quadratic);
        }

        const int numDirectionalLights = static_cast<int>(
            std::min<std::size_t>(_directionalLights.size(), MAX_LIGHTS));
        shader.setIfPresent("numDirectionalLights", numDirectionalLights);
        for (int i = 0; i < numDirectionalLights; ++i) {
            const auto& light = _directionalLights[i];
            const std::string prefix = "directionalLights[" + std::to_string(i) + "]";
            shader.setIfPresent(prefix + ".direction", light.transformation.getDirection());
            shader.setIfPresent(prefix + ".diffuse", light.diffuse);
            shader.setIfPresent(prefix + ".specular", light.specular);
        }

        object.draw(shader, id);
    }
}

Scene & Scene::setCameraLocation(const CameraLocation &location) {
    _cameraLocation = location;
    return *this;
}

Scene & Scene::setBackgroundColor(const glm::vec3 &color) {
    _bgColor = color;
    return *this;
}

const DrawableObject& Scene::getObject(const int id) {
    for (const auto& [objectId, object] : _objects) {
        if (objectId == id) {
            return object;
        }
    }
    throw std::runtime_error("Object not found");
}
