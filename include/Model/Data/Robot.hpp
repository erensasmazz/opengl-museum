#ifndef ROBOT_HPP
#define ROBOT_HPP

#include "Model/Data/MuseumObject.hpp"
#include "Model/Data/RobotArm.hpp"
#include "Model/Services/GLTFLoader.hpp"
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <memory>
#include "View/Rendering/shader.hpp"

class SceneManager;

// Robot animasyon durumları
enum class AnimationState {
    IDLE,     // Duruyor
    WALKING   // Yürüyor
};

// Ana robot sınıfı
class Robot : public MuseumObject {
public:
    Robot(const glm::vec3& startPos = glm::vec3(0.0f), float speed = 2.0f);
    ~Robot();

    // Model yükleme
    bool loadGLBModel(const std::string& filePath);
    
    // Ana döngü fonksiyonları
    void update(float deltaTime) override;
    void draw(unsigned int shaderProgram) const override;

    // Ayar fonksiyonları
    void setShader(Shader* shader) { m_shader = shader; }
    void setSceneManager(SceneManager* sceneManager) { m_sceneManager = sceneManager; }
    
    // Input kontrolü
    void handleKeyInput(int key, int action);
    void rotate(float yawDelta);
    void resetAllKeyStates();
    
    // Panel kontrolü
    void setPanelActive(bool active) { m_isPanelActive = active; }
    bool isPanelActive() const { return m_isPanelActive; }
    
    void stopMovement();
    
    float getGroundLevel() const { return m_groundLevel; }
    
    // Kamera pozisyon hesaplamaları
    glm::vec3 getThirdPersonCameraPosition() const;
    glm::vec3 getThirdPersonCameraTarget() const;
    
    // Getter/Setter fonksiyonları
    void setSpeed(float speed);
    float getSpeed() const;
    float getYaw() const;
    void setYaw(float yaw);
    glm::vec3 getDirection() const;
    bool isMoving() const;
    AnimationState getAnimationState() const;
    
    // Robot kol erişimi
    RobotArm* getRobotArm() { return &m_robotArm; }
    const RobotArm* getRobotArm() const { return &m_robotArm; }
    float getArmRotationAngle() const;

private:
    // İç fonksiyonlar
    void updateMovement(float deltaTime);
    bool checkCollisionAndMove(glm::vec3& newPosition);
    bool isPositionColliding(const glm::vec3& pos, const AABB& aabb, float distance);
    void clampYaw();
    void updateDirection();

    // Hareket değişkenleri
    float m_speed;
    float m_yaw;
    float m_animationTime;
    bool m_isMoving;
    AnimationState m_animState;
    glm::vec3 m_velocity;
    glm::vec3 m_direction;
    
    // Input durumları
    bool m_keyW, m_keyA, m_keyS, m_keyD;
    bool m_isPanelActive = false;
    
    // Bileşenler
    RobotArm m_robotArm;
    Shader* m_shader = nullptr;
    float m_groundLevel;
    SceneManager* m_sceneManager = nullptr;
};

#endif
