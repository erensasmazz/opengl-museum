#include "View/Rendering/Renderer.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glad/glad.h>

Renderer::Renderer() {
    m_cameraPos = glm::vec3(0.0f, 0.0f, 10.0f);
    m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    
    m_view = glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
    m_proj = glm::perspective(
        glm::radians(55.0f),
        800.0f / 600.0f,
        0.01f,
        300.0f
    );
    
    m_textureManager = std::make_unique<TextureManager>();
    m_geometryRenderer = std::make_unique<GeometryRenderer>();
}


void Renderer::setShaderProgram(unsigned int shaderID) {
    m_shader = shaderID;
}

void Renderer::setCameraVectors(const glm::vec3& pos, const glm::vec3& front, const glm::vec3& up) {
    m_cameraPos = pos;
    m_cameraFront = front;
    m_cameraUp = up;
    
    m_view = glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
}

void Renderer::setView(const glm::mat4& view) {
    m_view = view;
}

void Renderer::setProj(const glm::mat4& proj) {
    m_proj = proj;
}

void Renderer::setLights(const std::vector<Light>& lights) {
    m_lights = lights;
}

void Renderer::uploadLightsToShader() const {
    if (m_shader == 0) {
        return;
    }
    
    glUniform1i(glGetUniformLocation(m_shader, "lightCount"), static_cast<int>(m_lights.size()));
    
    for (size_t i = 0; i < m_lights.size(); ++i) {
        const Light& light = m_lights[i];
        
        std::string baseStr = "lights[" + std::to_string(i) + "]";
        
        glUniform3f(glGetUniformLocation(m_shader, (baseStr + ".position").c_str()), 
                   light.position.x, light.position.y, light.position.z);
        
        glUniform3f(glGetUniformLocation(m_shader, (baseStr + ".direction").c_str()), 
                   light.direction.x, light.direction.y, light.direction.z);
        
        glUniform3f(glGetUniformLocation(m_shader, (baseStr + ".color").c_str()), 
                   light.color.x, light.color.y, light.color.z);
        
        glUniform1f(glGetUniformLocation(m_shader, (baseStr + ".intensity").c_str()), light.intensity);
        
        glUniform1f(glGetUniformLocation(m_shader, (baseStr + ".cutOff").c_str()), light.cutOffCos);
        glUniform1f(glGetUniformLocation(m_shader, (baseStr + ".outerCutOff").c_str()), light.outerCutOffCos);
        
        glUniform1f(glGetUniformLocation(m_shader, (baseStr + ".constant").c_str()), 1.0f);
        glUniform1f(glGetUniformLocation(m_shader, (baseStr + ".linear").c_str()), 0.09f);
        glUniform1f(glGetUniformLocation(m_shader, (baseStr + ".quadratic").c_str()), 0.032f);
    }
}

void Renderer::loadTextures() {
    m_textureManager->loadRoomTextures();
}

void Renderer::initRoomGeometry() {
    m_geometryRenderer->initRoomGeometry();
}

void Renderer::renderRoom() {
    if (m_shader == 0) {
        return;
    }
    
    glUseProgram(m_shader);
    
    GLboolean depthTestEnabled;
    glGetBooleanv(GL_DEPTH_TEST, &depthTestEnabled);
    if (!depthTestEnabled) {
        glEnable(GL_DEPTH_TEST);
    }
    
    glUniform3f(glGetUniformLocation(m_shader, "viewPos"), m_cameraPos.x, m_cameraPos.y, m_cameraPos.z);
    glUniformMatrix4fv(glGetUniformLocation(m_shader, "view"), 1, GL_FALSE, glm::value_ptr(m_view));
    glUniformMatrix4fv(glGetUniformLocation(m_shader, "projection"), 1, GL_FALSE, glm::value_ptr(m_proj));
    
    uploadLightsToShader();
    
    m_geometryRenderer->renderRoom(
        m_shader,
        m_textureManager->getDuvarAlbedo(), m_textureManager->getDuvarNormal(), 
        m_textureManager->getDuvarRoughness(), m_textureManager->getDuvarAO(),
        m_textureManager->getTavanAlbedo(), m_textureManager->getTavanNormal(), 
        m_textureManager->getTavanRoughness(),
        m_textureManager->getZeminAlbedo(), m_textureManager->getZeminNormal(), 
        m_textureManager->getZeminRoughness()
    );
}

void Renderer::render(const SceneManager& scene) {
    if (m_shader == 0) {
        return;
    }
    
    glUseProgram(m_shader);
    
    // Derinlik testi aktifleştir
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    
    glUniform1f(glGetUniformLocation(m_shader, "brightness"), 0.6f);

    // Önce müze odasını çiz (duvar, tavan, zemin vs)
    renderRoom();
    
    // Kamera ve view matrix'leri güncelle
    glUniform3f(glGetUniformLocation(m_shader, "viewPos"), m_cameraPos.x, m_cameraPos.y, m_cameraPos.z);
    glUniformMatrix4fv(glGetUniformLocation(m_shader, "view"), 1, GL_FALSE, glm::value_ptr(m_view));
    glUniformMatrix4fv(glGetUniformLocation(m_shader, "projection"), 1, GL_FALSE, glm::value_ptr(m_proj));
    
    // PBR materyali aktifleştir
    glUniform1i(glGetUniformLocation(m_shader, "usePBR"), 1);
    
    // 1. Kirik Lahit (sağ ön)
    glm::mat4 modelMat = glm::mat4(1.0f);
    modelMat = glm::translate(modelMat, glm::vec3(40.0f, -6.0f, -40.0f));
    modelMat = glm::rotate(modelMat, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMat = glm::scale(modelMat, glm::vec3(0.5f));
    glUniformMatrix4fv(glGetUniformLocation(m_shader, "model"), 1, GL_FALSE, glm::value_ptr(modelMat));
    
    if (scene.getGLBMeshLoader()) {
        scene.getGLBMeshLoader()->render(m_shader);
    }

    // 2. Erkek Adam Heykeli (sol orta)
    if (scene.getSecondGLBMeshLoader()) {
        glm::mat4 secondModelMat = glm::mat4(1.0f);
        secondModelMat = glm::translate(secondModelMat, glm::vec3(-40.0f, 6.3f, -90.0f));
        secondModelMat = glm::rotate(secondModelMat, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        secondModelMat = glm::rotate(secondModelMat, glm::radians(180.0f), glm::vec3(1.0f, 1.0f, 0.0f));
        secondModelMat = glm::scale(secondModelMat, glm::vec3(5.0f));
        glUniformMatrix4fv(glGetUniformLocation(m_shader, "model"), 1, GL_FALSE, glm::value_ptr(secondModelMat));
        
        scene.getSecondGLBMeshLoader()->render(m_shader);
    }

    // 3. Tarhunda (merkez arka)
    if (scene.getThirdGLBMeshLoader()) {
        glm::mat4 thirdModelMat = glm::mat4(1.0f);
        thirdModelMat = glm::translate(thirdModelMat, glm::vec3(0.0f, -13.5f, -120.0f));
        thirdModelMat = glm::rotate(thirdModelMat, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        thirdModelMat = glm::scale(thirdModelMat, glm::vec3(20.0f));
        glUniformMatrix4fv(glGetUniformLocation(m_shader, "model"), 1, GL_FALSE, glm::value_ptr(thirdModelMat));
        
        scene.getThirdGLBMeshLoader()->render(m_shader);
    }

    // 4. Tam Lahit (sağ orta)
    if (scene.getFourthGLBMeshLoader()) {
        glm::mat4 fourthModelMat = glm::mat4(1.0f);
        fourthModelMat = glm::translate(fourthModelMat, glm::vec3(40.0f, -6.93f, -100.0f));
        fourthModelMat = glm::rotate(fourthModelMat, glm::radians(270.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        fourthModelMat = glm::scale(fourthModelMat, glm::vec3(24.0f));
        glUniformMatrix4fv(glGetUniformLocation(m_shader, "model"), 1, GL_FALSE, glm::value_ptr(fourthModelMat));
        
        glUniform1f(glGetUniformLocation(m_shader, "brightness"), 0.3f);  // Karanlık render
        
        scene.getFourthGLBMeshLoader()->render(m_shader);
        
        glUniform1f(glGetUniformLocation(m_shader, "brightness"), 2.0f);  // Brightness'ı eski haline döndür
    }

    // 5. Tombstone (sol ön)
    if (scene.getFifthGLBMeshLoader()) {
        glm::mat4 fifthModelMat = glm::mat4(1.0f);
        fifthModelMat = glm::translate(fifthModelMat, glm::vec3(-40.0f, -7.85f, -40.0f));
        fifthModelMat = glm::rotate(fifthModelMat, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        fifthModelMat = glm::scale(fifthModelMat, glm::vec3(1.0f));
        glUniformMatrix4fv(glGetUniformLocation(m_shader, "model"), 1, GL_FALSE, glm::value_ptr(fifthModelMat));
        
        scene.getFifthGLBMeshLoader()->render(m_shader);
    }

    // Robot Modeli
    if (scene.getRobotGLBMeshLoader()) {
        glm::vec3 robotPos = glm::vec3(0.0f, -10.5f, -15.0f);
        float robotYaw = 0.0f;
        float robotScale = 0.8f;
        
        auto robot = scene.getRobot();
        if (robot) {
            robotPos = robot->getPosition();
            robotPos.y = -10.5f;  // Robot zeminde kalmalı
            robotYaw = robot->getYaw();
            robotScale = robot->getScale() * 0.8f;
        }
        
        glm::mat4 robotModelMat = glm::mat4(1.0f);
        robotModelMat = glm::translate(robotModelMat, robotPos);
        robotModelMat = glm::rotate(robotModelMat, glm::radians(robotYaw), glm::vec3(0.0f, 1.0f, 0.0f));
        robotModelMat = glm::scale(robotModelMat, glm::vec3(robotScale));
        glUniformMatrix4fv(glGetUniformLocation(m_shader, "model"), 1, GL_FALSE, glm::value_ptr(robotModelMat));
        
        // Robot için özel renk ve parlaklık
        glUniform3f(glGetUniformLocation(m_shader, "objectColor"), 1.0f, 0.0f, 0.0f);  // Kırmızı renk 
        glUniform1f(glGetUniformLocation(m_shader, "brightness"), 4.0f);  
        
        scene.getRobotGLBMeshLoader()->render(m_shader);
        
        // Render sonrası renk ve parlaklığı eski haline döndür
        glUniform3f(glGetUniformLocation(m_shader, "objectColor"), 1.0f, 1.0f, 1.0f);
        glUniform1f(glGetUniformLocation(m_shader, "brightness"), 0.6f);
    }

    for (const auto& obj : scene.objects()) {
        obj->draw(m_shader);
    }
    
    for (int i = 0; i < 5; ++i) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    
    glBindVertexArray(0);
    glUseProgram(0);
}