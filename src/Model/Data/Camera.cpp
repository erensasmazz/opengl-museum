#include "Model/Data/Camera.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>
#include <cmath>

Camera::Camera(glm::vec3 position, glm::vec3 target, float speed, float sens, float zoom)
    : m_pos(position),
      m_front(glm::normalize(target - position)),
      m_worldUp({0.0f, 1.0f, 0.0f}),
      m_speed(speed),
      m_sensitivity(sens),
      m_zoom(zoom),
      m_yaw(glm::degrees(atan2(m_front.z, m_front.x))),
      m_pitch(glm::degrees(asin(m_front.y)))
{
    updateVectors();
}

glm::mat4 Camera::viewMatrix() const {
    return glm::lookAt(m_pos, m_pos + m_front, m_up);
}

void Camera::rotate(float xoffset, float yoffset, bool constrainPitch) {
    float sensitivity = 0.1f;  // Mouse hassasiyeti
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    
    // Yaw (sol-sağ) ve Pitch (yukarı-aşağı) açılarını güncelle
    m_yaw   += xoffset;
    m_pitch += yoffset;
    
    // Pitch'i sınırla (baş aşağı bakış engellemek için)
    if (constrainPitch) {
        m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
    }
    
    // Yaw açısını 0-360 derece aralığında tut
    if (m_yaw > 360.0f) m_yaw -= 360.0f;
    if (m_yaw < 0.0f) m_yaw += 360.0f;
    
    // Yeni front vektörünü hesapla (spherical coordinates)
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);
    
    // Right ve Up vektörlerini yeniden hesapla
    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}

void Camera::zoomWheel(float yoffset) {
    float zoomSpeed = 5.0f;  // Zoom hızı
    
    // Mouse wheel ile ileri/geri hareket
    m_pos += yoffset * zoomSpeed * m_front;
    
    // Kamerayı müze sınırları içinde tut
    m_pos.x = glm::clamp(m_pos.x, -29.5f, 29.5f);
    m_pos.y = glm::clamp(m_pos.y, -13.75f, 13.75f);
    m_pos.z = glm::clamp(m_pos.z, -70.0f, 0.0f);
}

void Camera::updateVectors() {
    glm::vec3 f;
    f.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    f.y = sin(glm::radians(m_pitch));
    f.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(f);
    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up    = glm::normalize(glm::cross(m_right, m_front));
}

glm::vec3 Camera::getPosition() const { return m_pos; }

void Camera::lookAt(const glm::vec3& target) {
    // Hedefe bakacak şekilde kamera yönünü ayarla
    glm::vec3 direction = glm::normalize(target - m_pos);
    
    // Direction'dan yaw ve pitch açılarını hesapla
    m_yaw = glm::degrees(atan2(direction.z, direction.x));
    m_pitch = glm::degrees(asin(direction.y));
    
    // Pitch'i güvenli aralıkta tut
    m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
    
    // Kamera vektörlerini güncelle
    updateVectors();
}