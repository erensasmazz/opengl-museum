#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

// Shader yönetim sınıfı
class Shader {
public:
    unsigned int ID;

    // Shader dosyalarından oluştur
    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();
    
    // Shader'ı aktif et
    void use();
    
    // Uniform ayarlama fonksiyonları
    void setVec3(const std::string &name, float x, float y, float z) const;
    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setInt(const std::string &name, int value) const;
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setFloat(const std::string& name, float value) const;
};

#endif
