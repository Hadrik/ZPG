#version 400
#define MAX_LIGHTS 10

in vec3 worldNorm;
in vec3 worldPos;
in vec3 vertColor;
in vec2 uv;

struct PointLight {
    vec3 position;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    float angleInner;
    float angleOuter;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

struct DirectionalLight {
    vec3 direction;
    vec3 diffuse;
    vec3 specular;
};

uniform PointLight pointLights[MAX_LIGHTS];
uniform int numPointLights;
uniform SpotLight spotLights[MAX_LIGHTS];
uniform int numSpotLights;
uniform DirectionalLight directionalLights[MAX_LIGHTS];
uniform int numDirectionalLights;

uniform bool hasColor;
uniform bool hasUv;
uniform bool alphaCutout;
uniform mat4 viewMatrix;
uniform vec3 cameraPosition;
uniform sampler2D textureUnit;

out vec4 FragColor;

float attenuation(float d, float c, float l, float q) {
    float att = 1.0 / (c + l * d + q * d * d);
    return clamp(att, 0.0, 1.0);
}

void main() {
    vec4 texel = hasUv ? texture(textureUnit, uv) : vec4(vertColor, 1.0);
    if (alphaCutout) {
        if (texel.a < 0.5) {
            discard;
        }
        texel.a = 1.0;
    } else if (texel.a <= 0.001) {
        discard;
    }
    vec3 color = texel.rgb;
    vec3 norm = normalize(worldNorm);
    vec3 viewDir = normalize(cameraPosition - worldPos);

    // Ambient light
    vec3 result = vec3(0.01);

    for (int i = 0; i < numDirectionalLights; ++i) {
        DirectionalLight light = directionalLights[i];
        vec3 lightDir = normalize(light.direction);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

        result += diff * color * light.diffuse;
        result += spec * light.specular;
    }

    for (int i = 0; i < numPointLights; ++i) {
        PointLight light = pointLights[i];
        vec3 toLight = light.position - worldPos;
        float distance = length(toLight);
        vec3 lightDir = normalize(toLight);
        float att = attenuation(distance, light.constant, light.linear, light.quadratic);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

        result += diff * color * light.diffuse * att;
        result += spec * light.specular * att;
    }

    for (int i = 0; i < numSpotLights; ++i) {
        SpotLight light = spotLights[i];
        vec3 toLight = light.position - worldPos;
        float distance = length(toLight);
        vec3 lightDir = normalize(toLight);
        float spot = dot(normalize(light.direction),
                         normalize(worldPos - light.position));
        float innerCutoff = cos(radians(light.angleInner));
        float outerCutoff = cos(radians(light.angleOuter));
        float intensity = clamp((spot - outerCutoff) /
                                (innerCutoff - outerCutoff), 0.0, 1.0);
        intensity = intensity * intensity * (3.0 - 2.0 * intensity);

        float att = attenuation(distance, light.constant, light.linear, light.quadratic);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

        result += diff * color * light.diffuse * att * intensity;
        result += spec * light.specular * att * intensity;
    }

    FragColor = vec4(result, texel.a);
}