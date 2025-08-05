#include "Model/Data/Robot.hpp"
#include "Model/Managers/SceneManager.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

Robot::Robot(const glm::vec3& startPos, float speed)
    : MuseumObject("Robot", startPos),
      m_speed(speed * 3.5f),
      m_yaw(180.0f),
      m_animationTime(0.0f),
      m_isMoving(false),
      m_animState(AnimationState::IDLE),
      m_velocity(0.0f),
      m_direction(0.0f, 0.0f, -1.0f),
      m_keyW(false), m_keyA(false), m_keyS(false), m_keyD(false),
      m_groundLevel(-10.5f) {  // Robotun zeminde durması gereken Y seviyesi
    
    setModelPath("assets/models/robot/LittleRobot.gltf");
}

Robot::~Robot() {
}

bool Robot::loadGLBModel(const std::string& filePath) {
    setModelPath(filePath);
    return true;
}

void Robot::update(float deltaTime) {
    // Panel aktifken robot hareketsiz kalmalı
    if (m_isPanelActive) {
        resetAllKeyStates();
        m_robotArm.update(deltaTime);
        return;
    }

    updateMovement(deltaTime);
    m_robotArm.update(deltaTime);
    m_animationTime += deltaTime;
}

void Robot::updateMovement(float deltaTime) {
    m_velocity = glm::vec3(0.0f);
    
    // Y ekseni sabitleme - robot uçmasın
    glm::vec3 forward = glm::normalize(glm::vec3(m_direction.x, 0.0f, m_direction.z));
    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    
    // Basılan tuşlara göre hareket yönü belirle
    if (m_keyW) m_velocity += forward * m_speed;
    if (m_keyS) m_velocity -= forward * m_speed;
    if (m_keyA) m_velocity -= right * m_speed;
    if (m_keyD) m_velocity += right * m_speed;
    
    if (glm::length(m_velocity) > 0.0f) {
        if (glm::length(m_velocity) > m_speed) {
            m_velocity = glm::normalize(m_velocity) * m_speed;
        }
        
        // Yeni pozisyonu hesapla ve müze sınırlarını uygula
        glm::vec3 newPosition = m_position + m_velocity * deltaTime;
        newPosition.y = m_groundLevel;  // Robot zeminde kalmalı
        newPosition.x = glm::clamp(newPosition.x, -59.0f, 59.0f);
        newPosition.z = glm::clamp(newPosition.z, -139.0f, -1.0f);
        
        if (checkCollisionAndMove(newPosition)) {
            m_position = newPosition;
        }
    }

    m_isMoving = m_keyW || m_keyS || m_keyA || m_keyD;
    m_animState = m_isMoving ? AnimationState::WALKING : AnimationState::IDLE;
}

bool Robot::checkCollisionAndMove(glm::vec3& newPosition) {
    if (!m_sceneManager) return true;
    
    std::vector<AABB> glbAABBs = m_sceneManager->getAllGLBAABBs();
    constexpr float distance = 5.0f;  // Robotun eserlerden uzak durma mesafesi
    
    for (const AABB& aabb : glbAABBs) {
        if (!aabb.isValid()) continue;
        
        // Yeni pozisyonda çarpışma olup olmadığını kontrol et
        bool wouldCollide = (newPosition.x >= aabb.min.x - distance && newPosition.x <= aabb.max.x + distance &&
                           newPosition.y >= aabb.min.y - distance && newPosition.y <= aabb.max.y + distance &&
                           newPosition.z >= aabb.min.z - distance && newPosition.z <= aabb.max.z + distance);

        if (wouldCollide) {
            // Çarpışma varsa X veya Z ekseninde ayrı ayrı hareket deneme
            glm::vec3 testPosX = m_position;
            testPosX.x = newPosition.x;
            glm::vec3 testPosZ = m_position;
            testPosZ.z = newPosition.z;
            
            if (!isPositionColliding(testPosX, aabb, distance)) {
                newPosition = testPosX;
                return true;
            } else if (!isPositionColliding(testPosZ, aabb, distance)) {
                newPosition = testPosZ;
                return true;
            }
            return false; 
        }
    }
    return true; 
}

bool Robot::isPositionColliding(const glm::vec3& pos, const AABB& aabb, float distance) {
    return (pos.x >= aabb.min.x - distance && pos.x <= aabb.max.x + distance &&
            pos.y >= aabb.min.y - distance && pos.y <= aabb.max.y + distance &&
            pos.z >= aabb.min.z - distance && pos.z <= aabb.max.z + distance);
}

void Robot::setSpeed(float speed) {
    m_speed = speed;
}

void Robot::draw(unsigned int shaderProgram) const {
    return;
}

void Robot::stopMovement() {
    m_velocity = glm::vec3(0.0f);
    m_isMoving = false;
}

glm::vec3 Robot::getThirdPersonCameraPosition() const {
    constexpr float distance = 14.0f;
    constexpr float height = 5.0f;
    
    glm::vec3 cameraOffset = -m_direction * distance;
    cameraOffset.y = height;
    
    return m_position + cameraOffset;
}

glm::vec3 Robot::getThirdPersonCameraTarget() const {
    constexpr glm::vec3 headOffset(0.0f, 5.0f, 0.0f);
    return m_position + headOffset;
}

void Robot::rotate(float yawDelta) {
    m_yaw += yawDelta;
    clampYaw();
    updateDirection();
}

void Robot::clampYaw() {
    while (m_yaw > 360.0f) m_yaw -= 360.0f;
    while (m_yaw < 0.0f) m_yaw += 360.0f;
}

void Robot::updateDirection() {
    float yawRad = glm::radians(m_yaw);
    m_direction.x = sin(yawRad);
    m_direction.z = cos(yawRad);
    m_direction = glm::normalize(m_direction);
}

void Robot::handleKeyInput(int key, int action) {
    bool pressed = (action == GLFW_PRESS);
    
    // ASCII kod tablosuna göre tuş kontrolü
    switch(key) {
        case 87: m_keyW = pressed; break;  // W tuşu
        case 65: m_keyA = pressed; break;  // A tuşu
        case 83: m_keyS = pressed; break;  // S tuşu
        case 68: m_keyD = pressed; break;  // D tuşu
        case 265:  // Yukarı ok tuşu
        case 264:  // Aşağı ok tuşu
            m_robotArm.handleInput(key, action);  // Robot koluna yönlendir
            break;
    }
}

void Robot::resetAllKeyStates() {
    // Tüm hareket tuşlarını serbest bırak
    m_keyW = m_keyA = m_keyS = m_keyD = false;
    m_velocity = glm::vec3(0.0f);
    m_isMoving = false;
    m_animState = AnimationState::IDLE;
}

float Robot::getSpeed() const {
    return m_speed;
}

float Robot::getYaw() const {
    return m_yaw;
}

void Robot::setYaw(float yaw) {
    m_yaw = yaw;
    clampYaw();
    updateDirection();
}

glm::vec3 Robot::getDirection() const {
    return m_direction;
}

bool Robot::isMoving() const {
    return m_isMoving;
}

AnimationState Robot::getAnimationState() const {
    return m_animState;
}

float Robot::getArmRotationAngle() const {
    return m_robotArm.getRotationAngle();
}
