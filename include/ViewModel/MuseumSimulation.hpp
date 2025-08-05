#ifndef MUSEUM_SIMULATION_HPP
#define MUSEUM_SIMULATION_HPP

#include <memory>
#include <string>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// Forward declarations
class SceneManager;
class Renderer;
class Camera;
class UIController;
class Shader;
class Light;

// Ana simülasyon sınıfı tüm sistemleri yönetir
class MuseumSimulation {
public:
    MuseumSimulation();
    ~MuseumSimulation();

    // Pencere ve OpenGL başlatma
    bool init(int width, int height, const std::string& title);
    void run();
    void shutdown();
    void renderImGui();
    
    Camera* getCamera() const { return m_camera.get(); }

    // Robot hareket kontrolü
    void processRobotInput();
    void updateThirdPersonCamera();

private:
    GLFWwindow* m_window = nullptr;
    int m_width, m_height;

    // Ana sistem bileşenleri
    std::unique_ptr<SceneManager> m_scene;
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<UIController> m_ui;
    std::unique_ptr<Shader> m_shader;
    
    std::vector<Light> m_lights;
    
    // Kamera modları
    
    bool m_robotControlEnabled = false;
    
    // Mouse kontrol değişkenleri
    float m_lastMouseX = 0.0f;
    bool m_firstMouse = true;

    // Başlatma fonksiyonları
    bool initWindow(const std::string& title);
    bool initGL();
    void initLights();
    void processInput();

    // GLFW callback fonksiyonları
    static void keyCB(GLFWwindow* win, int key, int /*scancode*/, int action, int /*mods*/);
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    static void mouse_callback(GLFWwindow* window, double x, double y);
    static void scroll_callback(GLFWwindow* window, double /*xoffset*/, double y);
};

#endif
