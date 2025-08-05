#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <glm/glm.hpp>
#include <vector>
#include <memory>
#include "Model/Managers/Light.hpp"
#include "Model/Managers/SceneManager.hpp"
#include "Model/Services/TextureManager.hpp"
#include "View/Rendering/GeometryRenderer.hpp"

// Ana render sınıfı
class Renderer {
public:
    Renderer();

    // Shader ve matris ayarları
    void setShaderProgram(unsigned int shaderID);
    void setCameraVectors(const glm::vec3& pos, const glm::vec3& front, const glm::vec3& up);
    void setView(const glm::mat4& view);
    void setProj(const glm::mat4& proj);
    
    // Ana render fonksiyonu
    void render(const SceneManager& scene);
    
    // Başlatma fonksiyonları
    void initRoomGeometry();
    void loadTextures();
    
    // Işık sistemi
    void setLights(const std::vector<Light>& lights);
    void uploadLightsToShader() const;

private:
    unsigned int m_shader = 0;

    // Kamera bilgileri
    glm::vec3 m_cameraPos = glm::vec3(0.0f);
    glm::vec3 m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    // Transform matrisleri
    glm::mat4 m_view = glm::mat4(1.0f);
    glm::mat4 m_proj = glm::mat4(1.0f);

    std::vector<Light> m_lights;
    
    // Alt sistemler
    std::unique_ptr<TextureManager> m_textureManager;
    std::unique_ptr<GeometryRenderer> m_geometryRenderer;
    
    // İç render fonksiyonları
    void renderRoom();
};

#endif
