#include "Model/Services/ResourceManager.hpp"
#include "stb_image.h"
#include <glad/glad.h>
#include <filesystem>
#include <limits>
#include <algorithm>
#include "Model/Data/MuseumObject.hpp"

#include <vector>

ResourceManager& ResourceManager::instance() {
    // Singleton pattern (tek instance döndürüyoruz)
    static ResourceManager mgr;
    return mgr;
}

unsigned int ResourceManager::loadTexture(const std::string& path, bool isSRGB, bool isRedChannel) {
    // Aynı texture daha önce yüklenmişse cache'den döndür
    if (auto it = m_textures.find(path); it != m_textures.end()) {
        return it->second;
    }

    if (path.empty()) {
        return 0;
    }

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    if (!data) {
        return 0;
    }

    GLenum format, internalFormat;
    if (isRedChannel) {
        format = internalFormat = GL_RED;
    } else {
        if (nrChannels == 4) {
            format = GL_RGBA;
        } else {
            format = GL_RGB;
        }
        
        if (isSRGB) {
            if (format == GL_RGBA) {
                internalFormat = GL_SRGB_ALPHA;
            } else {
                internalFormat = GL_SRGB;
            }
        } else {
            internalFormat = format;
        }
    }

    unsigned int texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    
    // Texture parametreleri (wrapping ve filtering)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
    m_textures[path] = texID;  // Cache'e kaydediyoruz
    
    return texID;
}

unsigned int ResourceManager::getTexture(const std::string& path) const {
    if (auto it = m_textures.find(path); it != m_textures.end())
        return it->second;
    return 0;
}

unsigned int ResourceManager::loadModel(const std::string& path) {
    if (auto it = m_models.find(path); it != m_models.end())
        return it->second;

    unsigned int id = 0;
    m_models[path] = id;
    return id;
}

unsigned int ResourceManager::getModel(const std::string& path) const {
    if (auto it = m_models.find(path); it != m_models.end())
        return it->second;
    return 0;
}
