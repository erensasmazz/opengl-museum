#include "View/UI/UIController.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

UIController::UIController() 
    : m_showMainMenu(false),
      m_showScanPanel(false),
      m_isScanning(false),
      m_showModelInfo(false),
      m_scanProgress(0.0f),
      window(nullptr) {
    m_lastPanelCloseTime = std::chrono::steady_clock::now();
}

UIController::~UIController() {
}

void UIController::initialize(GLFWwindow* win) {
    this->window = win;
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void UIController::render() {
    if (m_showMainMenu) {
        ImGui::Begin("Museum Control Panel");
        
        if (ImGui::Button("Add Object")) {
        }
        
        ImGui::End();
    }
}

void UIController::update() {
    auto currentTime = std::chrono::steady_clock::now();
    float timeSinceLastClose = std::chrono::duration<float>(currentTime - m_lastPanelCloseTime).count();
    
    if (m_showScanPanel || m_isScanning || m_showModelInfo) {
        if (this->window && glfwGetKey(this->window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            m_showScanPanel = false;
            m_isScanning = false;
            m_showModelInfo = false;
            m_lastPanelCloseTime = currentTime;
        }
        if (this->window && glfwGetKey(this->window, GLFW_KEY_ENTER) == GLFW_PRESS && m_showScanPanel) {
            m_showScanPanel = false;
            m_isScanning = true;
            m_scanStartTime = currentTime;
            m_showModelInfo = false;
        }
        return;
    }

    if (timeSinceLastClose < PANEL_COOLDOWN)
        return;
}

void UIController::renderImGuiPanels() {
    // Tarama animasyonu paneli
    if (m_isScanning)
    {
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(300, 120));
        
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.05f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
        
        ImGui::Begin("Scanning", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
        
        ImGui::SetWindowFontScale(1.3f);
        
        // Tarama ilerlemesini hesapla (3 saniye sürer)
        auto currentTime = std::chrono::steady_clock::now();
        float elapsedSeconds = std::chrono::duration<float>(currentTime - m_scanStartTime).count();
        m_scanProgress = elapsedSeconds / 3.0f;
        
        int percentage = (int)(m_scanProgress * 100.0f);
        if (percentage > 100) percentage = 100;
        
        ImGui::Text("Scanning...");
        
        char progressText[32];
        sprintf(progressText, "%d%%", percentage);
        ImGui::ProgressBar(m_scanProgress, ImVec2(-1, 0), progressText);
        
        // 3 saniye sonra model bilgi paneline geç
        if (elapsedSeconds >= 3.0f) {
            m_isScanning = false;
            m_showModelInfo = true;
            m_scanStartTime = std::chrono::steady_clock::now();
        }
        
        ImGui::End();
        
        ImGui::PopStyleColor(3);
    }

    // Model bilgi paneli
    if (m_showModelInfo)
    {
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(800, 600));
        
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        
        ImGui::Begin("Model Info", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
        
        ImGui::SetWindowFontScale(1.3f);
        
        // Model hakkında detaylı bilgi göster
        std::string modelText = getModelInfoText(m_currentModelName);
        ImGui::TextWrapped("%s", modelText.c_str());
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Press ESC to close");
        
        ImGui::End();
        
        ImGui::PopStyleColor(2);
    }

    // Tarama başlatma paneli
    if (m_showScanPanel)
    {
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(300, 200));
        
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.05f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        
        ImGui::Begin("Model Scan", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);
        
        ImGui::SetWindowFontScale(1.3f);
        
        // Yeşil SCAN butonu
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.7f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.8f, 0.3f, 1.0f));
        if (ImGui::Button("SCAN", ImVec2(280, 50)))
        {
            m_showScanPanel = false;
            m_isScanning = true;
            m_scanStartTime = std::chrono::steady_clock::now();
            m_showModelInfo = false;
        }
        ImGui::PopStyleColor(2);
        
        ImGui::TextColored(ImVec4(0.9f, 0.9f, 0.9f, 1.0f), "ENTER");
        ImGui::Spacing();
        ImGui::Spacing();
        
        // Kırmızı SKIP butonu
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.7f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.8f, 0.3f, 0.3f, 1.0f));
        if (ImGui::Button("SKIP", ImVec2(280, 50)))
        {
            m_showScanPanel = false;
            m_isScanning = false;
            m_showModelInfo = false;
            m_lastPanelCloseTime = std::chrono::steady_clock::now();
        }
        ImGui::PopStyleColor(2);
        
        ImGui::TextColored(ImVec4(0.9f, 0.9f, 0.9f, 1.0f), "ESC");
        
        ImGui::End();
        
        ImGui::PopStyleColor(2);
    }
}

const float UIController::PANEL_COOLDOWN = 2.5f;
const float UIController::INFO_DURATION = 5.0f;
const float UIController::PANEL_CLOSE_TIMEOUT = 10.0f;

void UIController::triggerScanPanel(const std::string& message, const glm::vec3& modelSize) {
    m_showScanPanel = true;
    m_isScanning = false;
    m_currentModelName = message;
    m_currentModelInfo = modelSize;
    m_scanProgress = 0.0f;
}

void UIController::closeScanPanel() {
    m_showScanPanel = false;
    m_isScanning = false;
    m_showModelInfo = false;
    m_lastPanelCloseTime = std::chrono::steady_clock::now();
}

void UIController::startScanning() {
    m_showScanPanel = false;
    m_isScanning = true;
    m_scanStartTime = std::chrono::steady_clock::now();
    m_showModelInfo = false;
}

float UIController::getTimeSinceLastClose() const {
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<float> elapsed = now - m_lastPanelCloseTime;
    return elapsed.count();
}

void UIController::setSceneManager(std::shared_ptr<SceneManager> sceneManager) {
    m_sceneManager = sceneManager;
}

std::string UIController::getModelInfoText(const std::string& modelName) {
    if (modelName == "Tarhunda" || modelName.find("Tarhunda") != std::string::npos) {
        return "Tarhunda Heykeli\n\n"
               "It was found in the territory of Adana Province, Yuregir District, Cine Village, on a field during plowing. Upon this, taking necessary security precautions rescue excavation was started by Adana Museum Directorate. The sculpture group was restored and opened to visit.\n\n"
               "The chariot and the bulls are made of basalt stone. The monument is self-pedestal. The chariot, pulled by two bulls, was made with a high relief technique. The head of the bull on the left is broken from the eye of the bull. Other parts are in place with full details. The yoke and the beam are very distinctive. There is only a small part of the front left foot and back of the second bull statue supposed to be the right. Only four in thin, though there should have been eight, of the left wheel of the chariot are intact. While the rims of the right wheel are broken traces of them can be seen. There is a shield relief behind the chariot and above there is a mortise upon which the sculpture is sitting. There are geometric motifs around the mortise.\n\n"
               "The god statue is made of hard limestone and has a height of 190 cm. There is a headgear on its head, on the headgear there is two-horned god crown and hood. His hair, beard, and ears are elaborately engraved. Her hair is long and bob cut. His beard is curly on the cheeks, long and combed on the chin.\n\n"
               "There is a tasseled shawl hanging from the left shoulder to the front and back. The arms of the dress are short at elbows. It is not possible to identify its clothes from waist to foot. There is a belt in the waist. On the back side there is a cross band thrown off the shoulder to waist. Both hands of the statue are bended from the elbow and stayed at the chest level. He holds an unidentifiable object in each hands. There are traces of a bullet rivets on the object held in the left hand. It was observed that there are traces of bullet rivets in the eyebrows of the statue.\n\n"
               "Surface of the chariot and bulls are written from end to end. The front bull on the right is written in Phoenician, the others in hieroglyphics.\n\n"
               "Because of the monumental appearance of the statue of god and the depiction of it on the two bulls, it shows similarities to the God of Storm Tarhunza in Kadirli/Karatepe. The sculpture is dated to the Late Hittite Period of 8th century BC, taking into account the writing technique of hieroglyphs and the influence of Assyria seen especially on its hair, beard and clothes.";
    }
    else if (modelName == "Erkek Adam Heykeli" || modelName.find("Erkek Adam") != std::string::npos) {
        return "Erkek Heykeli (Roma Donemi)\n\n"
               "Erkek Heykeli\n"
               "Man Statue\n"
               "Tunc | Bronze\n"
               "Roma Donemi | Roman Period\n"
               "MS 1. Yuzyil | 1st Century AD\n"
               "Buluntu Yeri | Finding Place: Adana Karatas";
    }
    else if (modelName == "Tam Lahit" || modelName.find("Tam Lahit") != std::string::npos) {
        return "Roma Donemi TAM LAHIT\n\n"
               "It is from the second group of Achilles tombs of Attica type from the Roman Imperial Period. The left and short facade and its front facade are allocated to the figures. There is a sphinx in the right short face of the work and opposing Gryphons on its rear long face. Although the work bears the characteristics of Late Antonines Period, it may be dated to between AD 170 and 190.";
    }
    else if (modelName == "Kirik Lahit" || modelName.find("Kirik Lahit") != std::string::npos) {
        return "Lahit\n"
               "Sarcophagus\n"
               "Mermer | Marble\n"
               "Roma Donemi | Roman Period\n"
               "MS 3. Yuzyil | 3rd Century AD";
    }
    else if (modelName == "Tombstone" || modelName.find("Tombstone") != std::string::npos) {
        return "Mezar Tasi (Roma Donemi)\n\n"
               "Figurlu Mezar Tasi\n"
               "Tombstone with Figure\n"
               "Tas | Stone\n"
               "Roma Donemi | Roman Period\n"
               "MS 2. 3. Yuzyil | 2nd 3rd Century AD";
    }
    else {
        return "Model bilgisi bulunamadi.\nModel Information not found.";
    }
}
