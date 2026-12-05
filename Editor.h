//
// Created by trric on 2026-11-15.
//

#ifndef ZPG_EDITOR_H
#define ZPG_EDITOR_H

#include <optional>
#include <utility>

#include "Scene.h"
#include "Camera.h"

class Editor {
public:
    Editor(const Camera& camera, const int windowHeight) : _camera(camera), _windowHeight(windowHeight) {}

    void setScene(Scene* scene);
    void setWindowSize(int windowWidth, int windowHeight);

    void click(int x, int y, int modifiers = 0);
    void process();
    void draw(const ShaderProgram& shader);
    void releaseGraphics();
    [[nodiscard]] bool isControlPointSelected() const { return _selectedControlPoint.has_value(); }

private:
    using ControlPointSelection = std::pair<std::size_t, std::size_t>;

    const Camera& _camera;
    Scene* _scene {nullptr};
    std::optional<ControlPointSelection> _selectedControlPoint;
    std::vector<DrawableObject> _objects;
    int _windowHeight {0};
    int _windowWidth {0};
    int _clickX {0};
    int _clickY {0};
    bool _clicked {false};
    int _modifiers {0};
    GLuint _overlayVao {0};
    GLuint _overlayVbo {0};

    [[nodiscard]] bool selectControlPoint(int x, int y);
    [[nodiscard]] glm::vec3 unprojectPosition(int x, int y) const;
    void initializeGraphics();
};



#endif //ZPG_EDITOR_H
