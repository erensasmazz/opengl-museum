#ifndef MUSEUM_OBJECT_HPP
#define MUSEUM_OBJECT_HPP

#include <glm/glm.hpp>
#include <string>
#include <glad/glad.h>

// Basit bounding box yapısı
struct BoundingBox {
    glm::vec3 min;
    glm::vec3 max;
};

// Model verileri yapısı
struct Model {
    std::string modelPath;
    
    // Texture dosya yolları
    std::string texBaseColor, texMetallic, texNormal, texRoughness, texAO;
    
    // OpenGL buffer ID'leri
    unsigned int vao = 0, vbo = 0;
    unsigned int texBase = 0, texMet = 0, texNorm = 0, texRough = 0, texAmbient = 0;
    int vertexCount = 0;
    
    // Index buffer bilgileri
    unsigned int ebo = 0;
    int indexCount = 0;
    GLenum indexType = GL_UNSIGNED_INT;
    
    // Transform bilgileri
    glm::vec3 position;
    glm::vec3 rotation = glm::vec3(0.0f);
    float scale;
    BoundingBox bounds;
    
    // Mesaj sistemi
    std::string message;
};

// Temel müze objesi sınıfı
class MuseumObject {
public:
    MuseumObject(std::string name, glm::vec3 position = glm::vec3(0.0f), float scale = 1.0f);
    virtual ~MuseumObject();

    // Sanal fonksiyonlar alt sınıflar tarafından override edilir
    virtual void update(float deltaTime) { }
    virtual void draw(unsigned int shaderProgram) const = 0;

    // Getter fonksiyonları
    const glm::vec3& getPosition() const;
    float getScale() const;

    // Setter fonksiyonları
    void setPosition(const glm::vec3& pos);
    void setScale(float s);
    void setScale(const glm::vec3& s);
    void setModelPath(const std::string& path);
    const std::string& getModelPath() const;

    // Model ayarlama fonksiyonları
    void setModel(const Model& m);
    void setBounds(const BoundingBox& b);
    void setMessage(const std::string& msg);

protected:
    // Temel özellikler
    std::string m_name;
    glm::vec3 m_position;
    float m_scale;
    std::string m_modelPath;

    // Model verileri
    Model m_model;
    BoundingBox m_bounds;
    std::string m_message;
};

#endif