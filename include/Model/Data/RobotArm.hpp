#ifndef ROBOT_ARM_HPP
#define ROBOT_ARM_HPP

// Robot kol kontrol sınıfı
class RobotArm {
public:
    RobotArm();
    ~RobotArm() = default;

    // Ana güncelleme fonksiyonları
    void update(float deltaTime);
    void handleInput(int key, int action);
    
    // Hareket kontrolleri
    void moveUp();
    void moveDown();
    void stopMoving();
    
    // Açı kontrolleri
    float getRotationAngle() const { return m_currentAngle; }
    void setRotationAngle(float angle);
    
    // Tarama modu kontrolleri
    void setScanningMode(bool scanning) { m_isScanning = scanning; }
    bool isScanningMode() const { return m_isScanning; }
    
    // Tarama animasyonu
    void updateScanningAnimation(float deltaTime);
    void resetToCenter();
    void resetScanningAnimation();

private:
    // İç güncelleme fonksiyonları
    void updateMovement(float deltaTime);
    void clampAngle();

    // Sabit değerler
    static constexpr float MAX_ANGLE = 45.0f;
    static constexpr float MIN_ANGLE = -45.0f;
    static constexpr float DEFAULT_SPEED = 60.0f;

    // Kol durumu değişkenleri
    float m_currentAngle;
    float m_targetAngle;
    float m_rotationSpeed;
    float m_scanningTime;
    
    // Hareket durumları
    bool m_movingUp;
    bool m_movingDown;
    bool m_isScanning;
};

#endif