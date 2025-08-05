#version 330 core

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;
in mat3 TBN;

out vec4 FragColor;

#define MAX_LIGHTS 14
#define GAMMA 2.2

struct Light {
    vec3 position;
    vec3 direction;
    vec3 color;
    float cutOff;
    float outerCutOff;
};

uniform Light lights[MAX_LIGHTS];
uniform int numLights;

uniform sampler2D albedoMap;
uniform sampler2D normalMap;
uniform sampler2D roughnessMap;
uniform sampler2D aoMap;
uniform sampler2D texture1;

uniform vec3 viewPos;
uniform int usePBR;
uniform float brightness = 2.0;
uniform vec3 objectColor = vec3(1.0);

// Gamma correction function
vec3 gammaCorrect(vec3 color) {
    return pow(color, vec3(1.0 / GAMMA));
}

void main()
{
    // Non-PBR mode: direct texture rendering
    if (usePBR == 0) {
        vec3 texColor = texture(texture1, TexCoord).rgb * brightness;
        FragColor = vec4(gammaCorrect(texColor), 1.0);
        return;
    }
    
    // PBR mode: advanced lighting
    vec3 albedo = texture(albedoMap, TexCoord).rgb;
    
    // Apply object color override if different from default
    if (distance(objectColor, vec3(1.0)) > 0.01) {
        albedo = objectColor;
    }
    
    // Normal mapping with TBN matrix validation
    vec3 normal;
    vec3 normalMapSample = texture(normalMap, TexCoord).rgb * 2.0 - 1.0;
    
    if (length(TBN[0]) > 0.1) {
        // Valid TBN matrix: use normal mapping
        normal = normalize(TBN * normalMapSample);
    } else {
        // Fallback: blend vertex normal with subtle normal detail
        normal = normalize(Normal + normalMapSample * 0.2);
    }
    
    // PBR textures
    float roughness = texture(roughnessMap, TexCoord).r;
    float ao = texture(aoMap, TexCoord).r;

    // Ambient lighting
    vec3 result = vec3(0.3) * albedo;

    // Dynamic lighting - sadece spot ışık hesaplaması
    for (int i = 0; i < numLights; ++i) {
        vec3 lightDir = normalize(lights[i].position - FragPos);
        float theta = dot(lightDir, normalize(-lights[i].direction));
        float epsilon = lights[i].cutOff - lights[i].outerCutOff;
        float intensity = clamp((theta - lights[i].outerCutOff) / epsilon, 0.0, 1.0);

        float diff = max(dot(normal, lightDir), 0.0);
        vec3 diffuse = diff * albedo * intensity * lights[i].color;

        result += diffuse;
    }

    FragColor = vec4(gammaCorrect(result), 1.0);
}
