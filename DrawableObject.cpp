//
// Created by trric on 04.10.2026.
//

#include "DrawableObject.h"

void DrawableObject::setTexture(Texture&& texture) {
    _texture = std::move(texture);
}

void DrawableObject::draw(const ShaderProgram& shaderProgram, const unsigned char stencilValue) const {
    if (_transformation.empty()) return;

    const auto shader = _shaderProgram ? _shaderProgram : &shaderProgram;
    shader->use();
    shader->setIfPresent("hasColor", _model.hasColor());
    shader->setIfPresent("hasUv", _model.hasUv());
    shader->setIfPresent("alphaCutout", _alphaCutout);
    const bool usesTransparency =
        _texture.has_value() && _texture->hasTransparency() && !_alphaCutout;
    if (_texture.has_value()) {
        constexpr GLuint textureUnit = 0;
        _texture.value().bind(textureUnit);
        shader->setIfPresent("textureUnit", static_cast<int>(textureUnit));
    }
    GLboolean wasDepthWriteEnabled = GL_TRUE;
    if (usesTransparency) {
        glGetBooleanv(GL_DEPTH_WRITEMASK, &wasDepthWriteEnabled);
        glDepthMask(GL_FALSE);
    }
    shader->setIfPresent("modelMatrix", _transformation.front().getMatrix());

    std::vector<glm::mat4> matrices;
    matrices.reserve(_transformation.size());
    for (const auto& transformation : _transformation) {
        matrices.push_back(transformation.getMatrix());
    }
    _model.updateInstanceMatrices(matrices);

    glBindVertexArray(_model.VAO());
    glStencilFunc(GL_ALWAYS, stencilValue, 0xFF);
    glDrawArraysInstanced(GL_TRIANGLES, 0, _model.vertexCount(), matrices.size());
    if (usesTransparency) {
        glDepthMask(wasDepthWriteEnabled);
    }
}

Transformation& DrawableObject::transformation() {
    if (_transformation.empty()) {
        _transformation.emplace_back();
    }
    return _transformation.back();
}

Transformation& DrawableObject::addTransformation() {
    _transformation.emplace_back();
    return _transformation.back();
}

const ShaderProgram& DrawableObject::getShaderOr(const ShaderProgram& fallback) const {
    return _shaderProgram ? *_shaderProgram : fallback;
}

const std::string& DrawableObject::getName() const {
    return _name;
}
