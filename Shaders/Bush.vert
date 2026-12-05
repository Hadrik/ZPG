#version 400

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 4) in mat4 modelMatrix;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 vertexColor;
out vec3 fragNormal;

void main() {
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
    fragNormal = transpose(inverse(mat3(modelMatrix))) * normal;
    vertexColor = vec3(0.13f, 0.65f, 0.13f);
}