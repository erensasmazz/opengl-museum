#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Kamera sınıfı FPS kontrolü için
class Camera {
public:
    Camera(
        glm::vec3 position = glm::vec3(0.0f, 1.6f, -5.0f),
        glm::vec3 target = glm::vec3(0.0f, 1.6f, -6.0f),
        float speed = 5.0f,
        float sens = 0.1f,
        float zoom = 45.0f
    );

    // Ana fonksiyonlar
    glm::mat4 viewMatrix() const;
    float getZoom() const { return m_zoom; }
    glm::vec3 getPosition() const;
    
    // Yön vektörleri
    glm::vec3 getFront() const { return m_front; }
    glm::vec3 getUp() const { return m_up; }
    glm::vec3 getRight() const { return m_right; }
    
    // Pozisyon ayarlama
    void setPosition(const glm::vec3& position) { 
        m_pos = position; 
        updateVectors(); 
    }

    // Hedef noktaya bak
    void lookAt(const glm::vec3& target);

    // Mouse kontrolleri
    void rotate(float xoffset, float yoffset, bool constrainPitch = true);
    void zoomWheel(float yoffset);

private:
    void updateVectors();

    // Kamera değişkenleri
    glm::vec3 m_pos, m_front, m_up, m_right, m_worldUp;
    float m_yaw, m_pitch;
    float m_speed, m_sensitivity, m_zoom;
};

#endif
