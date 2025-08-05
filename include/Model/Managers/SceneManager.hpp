#ifndef SCENE_MANAGER_HPP
#define SCENE_MANAGER_HPP

#include <vector>
#include <memory>
#include <string>
#include "Model/Data/MuseumObject.hpp"
#include "Model/Services/GLTFLoader.hpp"
#include "Model/Data/Robot.hpp"
#include "View/Rendering/shader.hpp"

class UIController;

// GLB model verileri için yapı
struct GLBModelData {
    std::unique_ptr<GLTFMeshLoader> loader;
    std::string modelPath;
    bool isLoaded = false;
};

// Sahne yöneticisi sınıfı tüm objeleri takip eder
class SceneManager {
public:
    void update(float deltaTime);

    void add(std::shared_ptr<MuseumObject> obj);

    const std::vector<std::shared_ptr<MuseumObject>>& objects() const;

    void loadScene();

    std::shared_ptr<Robot> getRobot() const { return m_robot; }

    void setUIController(std::shared_ptr<UIController> ui) { m_uiController = ui; }
    std::shared_ptr<UIController> getUIController() const { return m_uiController; }

    // Model yükleme fonksiyonları
    void initializeModels();
    bool loadGLBModel(const std::string& filepath, size_t modelIndex);

    // GLB model erişim fonksiyonları
    const GLTFMeshLoader* getGLBMeshLoader(size_t modelIndex = 0) const;

    const GLTFMeshLoader* getSecondGLBMeshLoader() const { return getGLBMeshLoader(1); }
    const GLTFMeshLoader* getThirdGLBMeshLoader() const { return getGLBMeshLoader(2); }
    const GLTFMeshLoader* getFourthGLBMeshLoader() const { return getGLBMeshLoader(3); }
    const GLTFMeshLoader* getFifthGLBMeshLoader() const { return getGLBMeshLoader(4); }
    const GLTFMeshLoader* getRobotGLBMeshLoader() const { return getGLBMeshLoader(5); }

    // Collision detection için AABB'leri al
    std::vector<AABB> getAllGLBAABBs() const;

    size_t getModelCount() const { return m_glbModels.size(); }

private:
    std::vector<std::shared_ptr<MuseumObject>> m_objects;  // Sahnedeki tüm objeler
    std::shared_ptr<Robot> m_robot;                        // Robot referansı
    std::shared_ptr<UIController> m_uiController;          // UI kontrol referansı
    std::shared_ptr<Shader> m_robotShader;                 // Robot için shader
    std::vector<GLBModelData> m_glbModels;                 // Yüklenen GLB modeller
};

#endif
