//
// Created by trric on 01.10.2026.
//

#ifndef ZPG_SCENE_H
#define ZPG_SCENE_H

#include <optional>
#include <memory>
#include <glad/gl.h>
#include <vector>

#include "BezierSpline.h"
#include "DirectionalLight.h"
#include "DrawableObject.h"
#include "IdGenerator.h"
#include "PointLight.h"
#include "ShaderProgram.h"
#include "Skybox.h"
#include "SpotLight.h"

class Scene {
public:
    explicit Scene(const ShaderProgram& shaderProgram);
    ~Scene();
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene(Scene&&) noexcept;
    Scene& operator=(Scene&&) noexcept;

    void addObject(DrawableObject&& object);
    std::shared_ptr<BezierSpline> addSpline(BezierSpline&& spline);
    void addLight(Lights::PointLight&& light);
    void addLight(Lights::SpotLight&& light);
    void addLight(Lights::DirectionalLight&& light);
    void addSkybox(Skybox&& skybox);
    void draw() const;

    Scene& setCameraLocation(const CameraLocation& location);
    [[nodiscard]] CameraLocation getCameraLocation() const { return _cameraLocation; }

    Scene& setBackgroundColor(const glm::vec3& color);
    [[nodiscard]] glm::vec3 getBackgroundColor() const { return _bgColor; }

    [[nodiscard]] const DrawableObject& getObject(int id);
    [[nodiscard]] const std::vector<std::shared_ptr<BezierSpline>>& getSplines() const { return _splines; }

private:
    std::vector<std::tuple<GLint, DrawableObject>> _objects;
    std::vector<std::shared_ptr<BezierSpline>> _splines;
    std::optional<Skybox> _skybox;
    std::vector<Lights::SpotLight> _spotLights;
    std::vector<Lights::DirectionalLight> _directionalLights;
    std::vector<Lights::PointLight> _pointLights;
    CameraLocation _cameraLocation {glm::vec3(0.0f, 0.0f, 3.0f), -90.0f, 0.0f};
    glm::vec3 _bgColor = glm::vec3(1.0f, 1.0f, 1.0f);
    const ShaderProgram& _shaderProgram;
    IdGenerator _id {};
};



#endif //ZPG_SCENE_H
