#ifndef UI_CONTROLLER_HPP
#define UI_CONTROLLER_HPP

#include <memory>
#include "Model/Managers/SceneManager.hpp"
#include <glm/glm.hpp>
#include <chrono>
#include <string>

struct GLFWwindow;
class Robot;

// UI kontrol sınıfı ImGui arayüzünü yönetir
class UIController {
public:
    UIController();
    ~UIController();

    // Başlatma ve ana döngü fonksiyonları
    void initialize(GLFWwindow* window);
    void render();
    void update();
    
    // Sistem bağlantıları
    void setSceneManager(std::shared_ptr<SceneManager> sceneManager);
    void setRobot(std::shared_ptr<Robot> robot) { m_robot = robot; }
    void renderImGuiPanels();
    
    // Panel durumu kontrolü
    bool isScanPanelVisible() const { return m_showScanPanel; }
    bool isScanning() const { return m_isScanning; }
    bool isModelInfoVisible() const { return m_showModelInfo; }
    
    // Tarama paneli kontrolü
    void triggerScanPanel(const std::string& message, const glm::vec3& modelSize);
    void closeScanPanel();
    void startScanning();
    float getTimeSinceLastClose() const;
    
    // Model bilgi metni oluştur
    std::string getModelInfoText(const std::string& modelName);

public:
    // Sabit değerler
    static const float PANEL_COOLDOWN;
    static const float INFO_DURATION;
    static const float PANEL_CLOSE_TIMEOUT;
    
private:
    // Panel görünürlük durumları
    bool m_showMainMenu;
    bool m_showScanPanel;
    bool m_isScanning;
    bool m_showModelInfo;
    
    // Zamanlama değişkenleri
    std::chrono::steady_clock::time_point m_scanStartTime;
    std::chrono::steady_clock::time_point m_lastPanelCloseTime;
    
    // Model bilgileri
    glm::vec3 m_currentModelInfo;
    std::string m_currentModelName;
    float m_scanProgress;
    
    GLFWwindow* window;
    
    // Sistem referansları
    std::shared_ptr<SceneManager> m_sceneManager;
    std::shared_ptr<Robot> m_robot;
};

#endif