#ifndef GLTF_LOADER_HPP
#define GLTF_LOADER_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <tinygltf/tiny_gltf.h>
#include <string>
#include <vector>
#include <map>

class SceneManager;

// GLTF model yükleme için primitive yapısı
struct Primitive {
    GLuint vao = 0;                         // Vertex Array Object
    std::vector<GLuint> vbos;               // Vertex Buffer Objects
    GLuint ebo = 0;                         // Element Buffer Object
    int materialIdx = -1;                   // Material index
    int vertexCount = 0;                    // Vertex sayısı
    int indexCount = 0;                     // Index sayısı
    GLenum indexType = GL_UNSIGNED_INT;     // Index tipi
};

// Mesh yapısı - primitive'leri gruplar
struct Mesh {
    std::vector<Primitive> primitives;
};

// Bounding box yapısı
struct AABB {
    glm::vec3 min;
    glm::vec3 max;
    
    AABB() : min(glm::vec3(1e30f)), max(glm::vec3(-1e30f)) {}
    
    bool isValid() const {
        return min.x <= max.x && min.y <= max.y && min.z <= max.z;
    }
    
    glm::vec3 getSize() const {
        return isValid() ? (max - min) : glm::vec3(0.0f);
    }
};

// GLTF mesh yükleyici sınıfı
class GLTFMeshLoader {
public:
    GLTFMeshLoader() : m_sceneManager(nullptr) {}
    ~GLTFMeshLoader() { cleanup(); }
    
    // Ana yükleme fonksiyonu
    bool loadModel(const std::string& filepath);
    void render(GLuint shaderProgram) const;
    void cleanup();
    
    // Scene manager ayarla
    void setSceneManager(SceneManager* sceneManager) { m_sceneManager = sceneManager; }
    void setBaseDirectory(const std::string& baseDir) { m_baseDirectory = baseDir; }
    
    // AABB hesaplama
    AABB calculateAABB() const;
    AABB calculateTransformedAABB(const glm::mat4& transform) const;

private:
    tinygltf::Model model;                    // GLTF model verisi
    mutable std::vector<Mesh> meshes;         // Yüklenen mesh'ler
    std::map<int, GLuint> glTextureMap;       // Texture mapping
    std::string m_baseDirectory;              // Dosya yolu
    SceneManager* m_sceneManager;             // Scene manager referansı
    mutable AABB m_cachedAABB;                // Cache edilmiş AABB

    // İç fonksiyonlar
    void processNodeRecursive(int nodeIdx, const glm::mat4& parentTransform);
    Primitive processPrimitive(const tinygltf::Primitive& primitive, const glm::mat4& transform) const;
    void loadTextures();
    GLuint loadTextureImage(int imageIdx);
    GLuint createTextureFromFile(const std::string& filepath);
    
    // AABB hesaplama yardımcıları
    void calculateAABBRecursive(int nodeIdx, const glm::mat4& transform, AABB& aabb) const;
    void updateAABBFromMesh(int meshIdx, const glm::mat4& transform, AABB& aabb) const;
    glm::mat4 calculateNodeTransform(const tinygltf::Node& node) const;
};

#endif 