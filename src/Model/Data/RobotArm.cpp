#include "Model/Data/RobotArm.hpp"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>

RobotArm::RobotArm()
    : m_currentAngle(0.0f),
      m_targetAngle(0.0f),
      m_rotationSpeed(DEFAULT_SPEED),
      m_movingUp(false),
      m_movingDown(false),
      m_isScanning(false),
      m_scanningTime(0.0f) {
}

void RobotArm::update(float deltaTime) {
    // Tarama modundaysa özel animasyon çalıştır
    if (m_isScanning) {
        updateScanningAnimation(deltaTime);
        return;
    }
    
    // Normal hareket kontrolü
    updateMovement(deltaTime);
    clampAngle();
}

void RobotArm::updateMovement(float deltaTime) {
    // Tuş durumuna göre hedef açıyı belirle
    if (m_movingUp && !m_movingDown) {
        m_targetAngle = MIN_ANGLE;
    } else if (m_movingDown && !m_movingUp) {
        m_targetAngle = MAX_ANGLE;
    }
    
    // Mevcut açıdan hedef açıya yumuşak geçiş
    float angleDiff = m_targetAngle - m_currentAngle;
    if (std::abs(angleDiff) > 0.1f) {
        float direction;
        if (angleDiff > 0) {
            direction = 1.0f;
        } else {
            direction = -1.0f;
        }
        m_currentAngle += direction * m_rotationSpeed * deltaTime;
        
        // Hedef açıyı aşmayı engelle
        if ((direction > 0 && m_currentAngle > m_targetAngle) ||
            (direction < 0 && m_currentAngle < m_targetAngle)) {
            m_currentAngle = m_targetAngle;
        }
    }
}

void RobotArm::moveUp() {
    if (!m_isScanning) m_movingUp = true;
}

void RobotArm::moveDown() {
    if (!m_isScanning) m_movingDown = true;
}

void RobotArm::stopMoving() {
    m_movingUp = m_movingDown = false;
    m_targetAngle = m_currentAngle;
}

void RobotArm::handleInput(int key, int action) {
    // Tarama modundayken input'u engelle
    if (m_isScanning) return;
    
    bool isPress = (action == GLFW_PRESS);
    bool isRelease = (action == GLFW_RELEASE);
    
    // Yukarı ok tuşu - robot kolunu yukarı hareket ettir
    if (key == GLFW_KEY_UP) {
        if (isPress) {
            moveUp();
        } else if (isRelease) {
            m_movingUp = false;
            // Diğer yön basılı değilse hareketi durdur
            if (!m_movingDown) m_targetAngle = m_currentAngle;
        }
    }
    // Aşağı ok tuşu - robot kolunu aşağı hareket ettir
    else if (key == GLFW_KEY_DOWN) {
        if (isPress) {
            moveDown();
        } else if (isRelease) {
            m_movingDown = false;
            // Diğer yön basılı değilse hareketi durdur
            if (!m_movingUp) m_targetAngle = m_currentAngle;
        }
    }
}

void RobotArm::setRotationAngle(float angle) {
    m_currentAngle = m_targetAngle = angle;
    clampAngle();
}

void RobotArm::updateScanningAnimation(float deltaTime) {
    m_scanningTime += deltaTime;
    
    // Tarama animasyonu
    constexpr float amplitude = 30.0f;  // Salınım genliği
    constexpr float frequency = 2.0f;   // Salınım frekansı
    m_currentAngle = amplitude * std::sin(m_scanningTime * frequency);
    m_targetAngle = m_currentAngle;
}

void RobotArm::resetToCenter() {
    // Kolu merkez pozisyonuna getir ve hareketi durdur
    m_currentAngle = m_targetAngle = 0.0f;
    m_movingUp = m_movingDown = false;
}

void RobotArm::resetScanningAnimation() {
    m_scanningTime = 0.0f;
}

void RobotArm::clampAngle() {
    m_currentAngle = std::clamp(m_currentAngle, MIN_ANGLE, MAX_ANGLE);
    m_targetAngle = std::clamp(m_targetAngle, MIN_ANGLE, MAX_ANGLE);
} 