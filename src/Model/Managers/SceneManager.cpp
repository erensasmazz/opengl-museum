#include "Model/Managers/SceneManager.hpp"
#include "Model/Data/Robot.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

void SceneManager::update(float deltaTime) {
    for (auto& obj : m_objects) {
        if (obj) {
            obj->update(deltaTime);
        }
    }
    
    if (m_robot) {
        m_robot->update(deltaTime);
    }
}

void SceneManager::add(std::shared_ptr<MuseumObject> obj) {
    m_objects.push_back(obj);
}

const std::vector<std::shared_ptr<MuseumObject>>& SceneManager::objects() const {
    return m_objects;
}

void SceneManager::initializeModels() {
    // 6 model için yer ayır (5 müze eseri + 1 robot)
    m_glbModels.resize(6);
    
    // Müze eserlerini sırayla yükle
    loadGLBModel("assets/models/KirikLahit/LAHIT.gltf", 0);           // Kırık Lahit
    loadGLBModel("assets/models/Erkek_Adam_Heykeli/erkekheykeli.gltf", 1);  // Erkek Adam Heykeli
    loadGLBModel("assets/models/Tarhunda/Tarhunda.gltf", 2);          // Tarhunda Heykeli
    loadGLBModel("assets/models/TamLahit/TamLahit.gltf", 3);          // Tam Lahit
    loadGLBModel("assets/models/tombstone/Tombstone.gltf", 4);        // Mezar Taşı
    loadGLBModel("assets/models/robot/LittleRobot.gltf", 5);          // Robot Modeli
    
    // Robot modelinin scene manager referansını ayarla
    if (m_glbModels[5].loader) {
        m_glbModels[5].loader->setSceneManager(this);
    }
}

void SceneManager::loadScene() {
    // Önce tüm modelleri yükle
    initializeModels();
    
    // Robot nesnesini oluştur (başlangıç pozisyonu: x=0, y=0, z=-15)
    auto robot = std::make_shared<Robot>(glm::vec3(0.0f, 0.0f, -15.0f), 5.0f);
    robot->setScale(1.2f);
    
    // Robot'a scene manager referansı ver (çarpışma testi için)
    robot->setSceneManager(this);
    
    // Robot için shader oluştur
    m_robotShader = std::make_shared<Shader>("assets/shaders/basic.vert", "assets/shaders/basic.frag");
    robot->setShader(m_robotShader.get());
    
    // Robot modelini yükle
    robot->loadGLBModel("assets/models/robot/LittleRobot.gltf");
    
    // Robot'un çarpışma sınırlarını ayarla
    BoundingBox bounds;
    bounds.min = robot->getPosition() + glm::vec3(-0.5f, 0.0f, -0.5f);
    bounds.max = robot->getPosition() + glm::vec3(0.5f, 2.0f, 0.5f);
    robot->setBounds(bounds);
    
    robot->setMessage("Museum Guide Robot");
    
    // Robot'u sahne nesnelerine ekle
    add(robot);
    m_robot = robot;
}

bool SceneManager::loadGLBModel(const std::string& filepath, size_t modelIndex) {
    if (modelIndex >= m_glbModels.size()) {
        m_glbModels.resize(modelIndex + 1);
    }
    
    if (!m_glbModels[modelIndex].loader) {
        m_glbModels[modelIndex].loader = std::make_unique<GLTFMeshLoader>();
    }
    
    m_glbModels[modelIndex].modelPath = filepath;
    m_glbModels[modelIndex].isLoaded = m_glbModels[modelIndex].loader->loadModel(filepath);
    
    return m_glbModels[modelIndex].isLoaded;
}

const GLTFMeshLoader* SceneManager::getGLBMeshLoader(size_t modelIndex) const {
    if (modelIndex >= m_glbModels.size()) {
        return nullptr;
    }
    
    return m_glbModels[modelIndex].loader.get();
}

std::vector<AABB> SceneManager::getAllGLBAABBs() const {
    std::vector<AABB> aabbs;
    
    // Her müze eserinin transform bilgileri (pozisyon, rotasyon, ölçek)
    struct ModelTransform {
        glm::vec3 position;
        glm::vec3 rotation;
        glm::vec3 scale;
        size_t modelIndex;
    };
    
    // Müze eserleri ve konumları (Renderer.cpp'deki konumlarla aynı)
    std::vector<ModelTransform> transforms = {
        { glm::vec3(40.0f, -6.0f, -40.0f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(0.5f), 0 },   // Kırık Lahit
        { glm::vec3(-40.0f, -10.3f, -90.0f), glm::vec3(-90.0f, 180.0f, 0.0f), glm::vec3(5.0f), 1 }, // Erkek Adam
        { glm::vec3(0.0f, -13.5f, -120.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(20.0f), 2 },  // Tarhunda
        { glm::vec3(40.0f, -6.93f, -100.0f), glm::vec3(0.0f, 270.0f, 0.0f), glm::vec3(24.0f), 3 }, // Tam Lahit
        { glm::vec3(-40.0f, -7.85f, -40.0f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(1.0f), 4 }   // Mezar Taşı
    };
    
    // Her model için transform uygulanmış AABB hesapla
    for (const auto& transform : transforms) {
        const GLTFMeshLoader* loader = getGLBMeshLoader(transform.modelIndex);
        if (loader) {
            // Model transform matrix'ini oluştur
            glm::mat4 modelTransform = glm::mat4(1.0f);
            modelTransform = glm::translate(modelTransform, transform.position);
            
            // Erkek Adam Heykeli için özel rotasyon (farklı eksende)
            if (transform.modelIndex == 1) {
                modelTransform = glm::rotate(modelTransform, glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
                modelTransform = glm::rotate(modelTransform, glm::radians(180.0f), glm::vec3(1.0f, 1.0f, 0.0f));
            } else {
                // Diğer modeller için standart XYZ rotasyon
                modelTransform = glm::rotate(modelTransform, glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
                modelTransform = glm::rotate(modelTransform, glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
                modelTransform = glm::rotate(modelTransform, glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
            }
            
            modelTransform = glm::scale(modelTransform, transform.scale);
            
            // Transform uygulanmış AABB'yi hesapla
            AABB transformedAABB = loader->calculateTransformedAABB(modelTransform);
            if (transformedAABB.isValid()) {
                aabbs.push_back(transformedAABB);
            }
        }
    }
    
    return aabbs;  // Robot çarpışma testi için kullanılacak
}
