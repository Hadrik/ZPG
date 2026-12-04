//
// Created by trric on 01.10.2026.
//

#ifndef ZPG_MODEL_H
#define ZPG_MODEL_H
#include <vector>

#include "glad/gl.h"
#include "glm/mat4x4.hpp"
#include "./VertexAttributes.h"


class Model {
public:
    Model(const float* mesh, GLsizei vertexCount, VertexAttributes::Attributes attributes = VertexAttributes::Attributes::None);
    ~Model();

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;
    Model(Model&& other) noexcept;
    Model& operator=(Model&& other) noexcept;

    void updateInstanceMatrices(const std::vector<glm::mat4>& matrices) const;

    [[nodiscard]] GLuint VAO() const { return _vao; }
    [[nodiscard]] GLsizei vertexCount() const { return _vertexCount; }
    [[nodiscard]] bool hasColor() const { return _hasColor; }
    [[nodiscard]] bool hasUv() const { return _hasUv; }

private:
    bool _hasColor = false;
    bool _hasUv = false;
    GLuint _vbo = 0;
    GLuint _instanceVbo = 0;
    GLuint _vao = 0;
    GLsizei _vertexCount = 0;
};



#endif //ZPG_MODEL_H
