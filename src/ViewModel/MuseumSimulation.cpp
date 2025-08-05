#include "ViewModel/MuseumSimulation.hpp"
#include "Model/Managers/Light.hpp"
#include <memory>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Model/Managers/SceneManager.hpp"
#include "View/Rendering/Renderer.hpp"
#include "Model/Data/Camera.hpp"
#include "View/UI/UIController.hpp"
#include "Model/Services/GLTFLoader.hpp"
#include "View/Rendering/shader.hpp"

static MuseumSimulation* g_app = nullptr;

MuseumSimulation::MuseumSimulation()
    : m_width(1280), m_height(720)
{
    m_scene    = std::make_unique<SceneManager>();
    m_renderer = std::make_unique<Renderer>();
    m_camera   = std::make_unique<Camera>();
    m_ui       = std::make_unique<UIController>();
    
    initLights();
}

MuseumSimulation::~MuseumSimulation() {
    shutdown();
}

void MuseumSimulation::initLights() {
    m_lights = createMuseumLights();
}

bool MuseumSimulation::init(int width, int height, const std::string& title) {
    m_width  = width;
    m_height = height;
    g_app    = this;

    if (!initWindow(title) || !initGL())
        return false;

    // ImGui arayüz kütüphanesini başlat
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    
    io.IniFilename = "external/imgui/imgui.ini";
    
    // Klavye navigasyonunu etkinleştir
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    m_ui->initialize(m_window);
    m_ui->setSceneManager(std::shared_ptr<SceneManager>(m_scene.get(), [](SceneManager*){}));
    m_scene->setUIController(std::shared_ptr<UIController>(m_ui.get(), [](UIController*) {}));

    // Kamerayı müze içine yerleştir (başlangıç pozisyonu)
    m_camera = std::make_unique<Camera>(glm::vec3(0.0f, 0.0f, -20.0f), glm::vec3(0.0f, 0.0f, -21.0f));
    
    return true;
}

void MuseumSimulation::run() {
    // Sahneyi yükle (robotlar, modeller, vb.)
    m_scene->loadScene();
    
    // Shader'ları yükle ve render sistemi kur
    m_shader = std::make_unique<Shader>("assets/shaders/basic.vert", "assets/shaders/basic.frag");
    m_renderer->setShaderProgram(m_shader->ID);
    m_renderer->loadTextures();
    m_renderer->initRoomGeometry();
    m_renderer->setLights(m_lights);
    
    float lastFrame = 0.0f;
    
    // Ana simülasyon döngüsü  pencere kapanana kadar devam eder
    while (!glfwWindowShouldClose(m_window)) {
        // Frame zamanlama hesaplaması
        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Kullanıcı input'larını işle
        processInput();
        m_scene->update(deltaTime);
        
        // Robot kontrolü aktifse robot input'larını da işle
        if (m_robotControlEnabled) {
            processRobotInput();
            updateThirdPersonCamera();
        }
        
        // Ekranı temizle (koyu gri arka plan)
        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Shader'ı aktifleştir ve kamera matrislerini gönder
        m_shader->use();
        
        glm::mat4 view = m_camera->viewMatrix();
        glm::mat4 projection = glm::perspective(
            glm::radians(m_camera->getZoom()),
            static_cast<float>(m_width) / static_cast<float>(m_height),
            0.01f, 300.0f);
        
        m_shader->setMat4("view", view);
        m_shader->setMat4("projection", projection);
        
        // Kamera pozisyonu ve ışık sayısını shader'a gönder
        glm::vec3 cameraPos = m_camera->getPosition();
        m_shader->setVec3("viewPos", cameraPos);
        m_shader->setInt("numLights", static_cast<int>(m_lights.size()));
        
        // Render sistemi güncellemeleri
        m_renderer->uploadLightsToShader();
        m_renderer->setCameraVectors(cameraPos, m_camera->getFront(), m_camera->getUp());
        m_renderer->setView(view);
        m_renderer->setProj(projection);
        
        // Sahneyi çiz ve UI'yi güncelle
        m_renderer->render(*m_scene);
        m_ui->update();
        renderImGui();

        // Çizilenleri ekrana yansıtır ve olayları kontrol eder
        glfwSwapBuffers(m_window);
        glfwPollEvents();

        // ImGui fare kontrolü durumuna göre mouse cursor'u ayarla
        if (ImGui::GetIO().WantCaptureMouse) {
            glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        } else {
            glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
    }

    // Program kapanırken ImGui ve GLFW temizliği
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
}

void MuseumSimulation::shutdown() {
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    glfwTerminate();
}

void MuseumSimulation::renderImGui() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    
    m_ui->renderImGuiPanels();
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool MuseumSimulation::initWindow(const std::string& title) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    // Monitörün tam çözünürlüğünü al ve fullscreen mod oluştur
    GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
    
    m_width = mode->width;
    m_height = mode->height;
    
    m_window = glfwCreateWindow(m_width, m_height, title.c_str(), primaryMonitor, NULL);
    
    if (!m_window) {
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(m_window);
    glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);
    glfwSetCursorPosCallback(m_window, mouse_callback);
    glfwSetScrollCallback(m_window, scroll_callback);
    glfwSetKeyCallback(m_window, keyCB);
    
    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    return true;
}

bool MuseumSimulation::initGL() {
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        return false;
    }
    return true;
}

void MuseumSimulation::processInput() {
    // UI paneli açıksa sadece panel kontrollerine izin ver
    if (m_ui->isScanPanelVisible() || m_ui->isScanning() || m_ui->isModelInfoVisible()) {
        if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            if (m_ui->isScanPanelVisible()) {
                m_ui->closeScanPanel();
            }
        }
        if (glfwGetKey(m_window, GLFW_KEY_ENTER) == GLFW_PRESS && m_ui->isScanPanelVisible()) {
            m_ui->startScanning();
        }
        return;
    }

    // R tuşu ile normal kamera/robot modu arasında geçiş
    static bool rKeyPressed = false;
    bool currentRKeyState = glfwGetKey(m_window, GLFW_KEY_R) == GLFW_PRESS;
    
    if (currentRKeyState && !rKeyPressed) {
        m_robotControlEnabled = !m_robotControlEnabled;
        rKeyPressed = true;
        
        auto robot = m_scene->getRobot();
        
        if (m_robotControlEnabled) {
            // Robot moduna geçerken third person kameraya geç
            
            if (robot) {
                glm::vec3 currentPos = robot->getPosition();
                float currentYaw = robot->getYaw();
                currentPos.y = -10.5f;  // Robot zemin seviyesine yerleştir
                robot->setPosition(currentPos);
            }
        } else {
            // Normal kamera moduna geri dön
            
            if (robot) {
                glm::vec3 preservedPos = robot->getPosition();
                float preservedYaw = robot->getYaw();
                robot->resetAllKeyStates();
                robot->setPosition(preservedPos);
                robot->setYaw(preservedYaw);
            }
        }
    }
    
    if (!currentRKeyState) {
        rKeyPressed = false;
    }

    // Robot kontrolü aktifse robot input'larını işle
    if (m_robotControlEnabled) {
        processRobotInput();
        updateThirdPersonCamera();
        return;
    }

    // Normal kamera kontrolü (WASD + Space + Ctrl)
    glm::vec3 newPos = m_camera->getPosition();
    glm::vec3 front = m_camera->getFront();
    glm::vec3 up = m_camera->getUp();
    glm::vec3 right = glm::normalize(glm::cross(front, up));
    float cameraSpeed = 0.5f;
    
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
        newPos += cameraSpeed * front;
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
        newPos -= cameraSpeed * front;
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
        newPos -= cameraSpeed * right;
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
        newPos += cameraSpeed * right;
    if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS)
        newPos += cameraSpeed * up;
    if (glfwGetKey(m_window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        newPos -= cameraSpeed * up;

    // Kamera müze duvarları içinde kalması için sınırla
    newPos.x = glm::clamp(newPos.x, -59.5f, 59.5f);
    newPos.y = glm::clamp(newPos.y, -13.75f, 13.75f);
    newPos.z = glm::clamp(newPos.z, -140.0f, 0.0f);

    m_camera->setPosition(newPos);
}

void MuseumSimulation::framebuffer_size_callback(GLFWwindow*, int w, int h) {
    glViewport(0, 0, w, h);
    if (g_app) g_app->m_width = w, g_app->m_height = h;
}

void MuseumSimulation::keyCB(GLFWwindow*, int /*key*/, int /*scancode*/, int /*action*/, int /*mods*/) {
   
}

void MuseumSimulation::mouse_callback(GLFWwindow*, double x, double y) {
    // UI aktifken mouse hareketini engelle
    if (g_app && g_app->m_ui && 
        (g_app->m_ui->isScanPanelVisible() || 
         g_app->m_ui->isScanning() || 
         g_app->m_ui->isModelInfoVisible() ||
         ImGui::GetIO().WantCaptureMouse)) {
        return;
    }
    
    // Robot modunda mouse hareketini engelle
    if (g_app && g_app->m_robotControlEnabled) {
        return;
    }
    
    static double lastX = 1280.0f / 2.0f;
    static double lastY = 720.0f / 2.0f;
    static bool firstMouse = true;
    
    if (firstMouse) {
        lastX = x;
        lastY = y;
        firstMouse = false;
        return;
    }
    
    float xoffset = float(x - lastX);
    float yoffset = float(lastY - y);
    
    // Aşırı büyük mouse hareketi sınırla (glitch önleme)
    const float MAX_DELTA = 20.0f;
    if (std::abs(xoffset) > MAX_DELTA) {
        if (xoffset > 0) {
            xoffset = MAX_DELTA;
        } else {
            xoffset = -MAX_DELTA;
        }
    }
    
    if (std::abs(yoffset) > MAX_DELTA) {
        if (yoffset > 0) {
            yoffset = MAX_DELTA;
        } else {
            yoffset = -MAX_DELTA;
        }
    }
    
    lastX = x;
    lastY = y;
    
    if (g_app) {
        g_app->m_camera->rotate(xoffset, yoffset);
    }
}

void MuseumSimulation::scroll_callback(GLFWwindow*, double /*xoffset*/, double y) {
    if (g_app && g_app->m_ui && 
        (g_app->m_ui->isScanPanelVisible() || 
         g_app->m_ui->isScanning() || 
         g_app->m_ui->isModelInfoVisible())) {
        return;
    }
    
    if (g_app && g_app->m_robotControlEnabled) {
        return;
    }
    
    if (g_app) g_app->m_camera->zoomWheel(float(y));
}

void MuseumSimulation::processRobotInput() {
    auto robot = m_scene->getRobot();
    if (!robot) return;
    
    // Panel aktifken robot hareketini engelle
    bool panelActive = m_ui->isScanPanelVisible() || m_ui->isScanning() || m_ui->isModelInfoVisible();
    robot->setPanelActive(panelActive);
    
    if (panelActive) {
        robot->resetAllKeyStates();
        return;
    }
    
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS) {
        robot->handleKeyInput(87, GLFW_PRESS);
    } else {
        robot->handleKeyInput(87, GLFW_RELEASE);
    }
    
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS) {
        robot->handleKeyInput(65, GLFW_PRESS);
    } else {
        robot->handleKeyInput(65, GLFW_RELEASE);
    }
    
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS) {
        robot->handleKeyInput(83, GLFW_PRESS);
    } else {
        robot->handleKeyInput(83, GLFW_RELEASE);
    }
    
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS) {
        robot->handleKeyInput(68, GLFW_PRESS);
    } else {
        robot->handleKeyInput(68, GLFW_RELEASE);
    }
    
    // Yön tuşları robot kolu için
    if (glfwGetKey(m_window, GLFW_KEY_UP) == GLFW_PRESS) {
        robot->handleKeyInput(265, GLFW_PRESS);
    } else {
        robot->handleKeyInput(265, GLFW_RELEASE);
    }
    
    if (glfwGetKey(m_window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        robot->handleKeyInput(264, GLFW_PRESS);
    } else {
        robot->handleKeyInput(264, GLFW_RELEASE);
    }
    
    // Mouse ile robot rotasyonu
    double xpos, ypos;
    glfwGetCursorPos(m_window, &xpos, &ypos);
    
    if (m_firstMouse) {
        m_lastMouseX = xpos;
        m_firstMouse = false;
    }
    
    float xoffset = xpos - m_lastMouseX;
    m_lastMouseX = xpos;
    
    const float sensitivity = 0.1f;
    xoffset *= sensitivity;
    
    robot->rotate(-xoffset);
    
    // Robot pozisyonunu al ve eserlere yakınlık kontrolü yap
    glm::vec3 robotPos = robot->getPosition();
    std::vector<AABB> glbAABBs = m_scene->getAllGLBAABBs();
    
    for (size_t i = 0; i < glbAABBs.size(); ++i) {
        const AABB& aabb = glbAABBs[i];
        if (!aabb.isValid()) continue;
        
        float distance = 6.0f;  // Tarama için gerekli yakınlık mesafesi
        
        bool isNear = (robotPos.x >= aabb.min.x - distance && robotPos.x <= aabb.max.x + distance &&
                      robotPos.y >= aabb.min.y - distance && robotPos.y <= aabb.max.y + distance &&
                      robotPos.z >= aabb.min.z - distance && robotPos.z <= aabb.max.z + distance);

        if (isNear) {
            std::vector<std::string> modelNames = {
                "Kirik Lahit", "Erkek Adam Heykeli", "Tarhunda", "Tam Lahit", "Tombstone"
            };
            
            std::string modelMessage;
            if (i < modelNames.size()) {
                modelMessage = modelNames[i];
            } else {
                modelMessage = "Museum Object " + std::to_string(i + 1);
            }
            glm::vec3 modelSize = aabb.getSize();
            
            if (!m_ui->isScanPanelVisible() && m_ui->getTimeSinceLastClose() >= UIController::PANEL_COOLDOWN) {
                m_ui->triggerScanPanel(modelMessage, modelSize);
            }
            break;
        }
    }
}

void MuseumSimulation::updateThirdPersonCamera() {
    auto robot = m_scene->getRobot();
    if (!robot) return;
    
    glm::vec3 cameraPos = robot->getThirdPersonCameraPosition();
    glm::vec3 cameraTarget = robot->getThirdPersonCameraTarget();
    
    m_camera->setPosition(cameraPos);
    m_camera->lookAt(cameraTarget);
}
