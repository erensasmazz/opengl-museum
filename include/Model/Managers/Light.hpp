#ifndef LIGHT_HPP
#define LIGHT_HPP

#include <glm/glm.hpp>
#include <vector>

// Işık türleri - sadece kullanılan SPOT türü
enum class LightType {
    SPOT          // El feneri gibi koni şeklinde
};

class Light {
public:
    LightType type;
    glm::vec3 position;    // Işık konumu
    glm::vec3 direction;   // Işık yönü
    glm::vec3 color;       // Işık rengi
    float intensity;       // Işık gücü
    
    // Spot ışık için açı değerleri
    float cutOffCos;
    float outerCutOffCos;
    
    // Spot ışık oluştur
    static Light createSpot(
        const glm::vec3& pos,
        const glm::vec3& dir,
        const glm::vec3& col = glm::vec3(1.0f),
        float cutOffDeg = 45.0f,
        float outerCutOffDeg = 60.0f,
        float intens = 1.0f
    ) {
        Light light;
        light.type = LightType::SPOT;
        light.position = pos;
        light.direction = glm::normalize(dir);
        light.color = col;
        light.cutOffCos = glm::cos(glm::radians(cutOffDeg));
        light.outerCutOffCos = glm::cos(glm::radians(outerCutOffDeg));
        light.intensity = intens;
        return light;
    }
};

// Müze için özel ışıklandırma sistemi
std::vector<Light> createMuseumLights();

#endif
