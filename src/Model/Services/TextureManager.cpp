#include "Model/Services/TextureManager.hpp"
#include <glad/glad.h>
#include "stb_image.h"

TextureManager::~TextureManager() {
    if (m_tavanAlbedo) glDeleteTextures(1, &m_tavanAlbedo);
    if (m_tavanNormal) glDeleteTextures(1, &m_tavanNormal);
    if (m_tavanRoughness) glDeleteTextures(1, &m_tavanRoughness);
    
    if (m_duvarAlbedo) glDeleteTextures(1, &m_duvarAlbedo);
    if (m_duvarNormal) glDeleteTextures(1, &m_duvarNormal);
    if (m_duvarRoughness) glDeleteTextures(1, &m_duvarRoughness);
    if (m_duvarAO) glDeleteTextures(1, &m_duvarAO);
    
    if (m_zeminAlbedo) glDeleteTextures(1, &m_zeminAlbedo);
    if (m_zeminNormal) glDeleteTextures(1, &m_zeminNormal);
    if (m_zeminRoughness) glDeleteTextures(1, &m_zeminRoughness);
}

unsigned int TextureManager::loadSingleTexture(const std::string& path, GLenum format) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    int width, height, nrChannels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    if (data) {
        GLenum textureFormat;
        if (format == GL_RED) {
            textureFormat = GL_RED;
        } else if (nrChannels == 4) {
            textureFormat = GL_RGBA;
        } else {
            textureFormat = GL_RGB;
        }
        
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, 
                    textureFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
        return textureID;
    } else {
        glDeleteTextures(1, &textureID);
        return 0;
    }
}

void TextureManager::loadRoomTextures() {
    m_tavanAlbedo = loadSingleTexture("assets/textures/tavan_albedo.jpg", GL_RGB);
    m_tavanNormal = loadSingleTexture("assets/textures/tavan_normal.jpg", GL_RGB);
    m_tavanRoughness = loadSingleTexture("assets/textures/tavan_roughness.jpg", GL_RED);
    
    m_duvarAlbedo = loadSingleTexture("assets/textures/duvar_albedo.jpg", GL_RGB);
    m_duvarNormal = loadSingleTexture("assets/textures/duvar_normal.jpg", GL_RGB);
    m_duvarRoughness = loadSingleTexture("assets/textures/duvar_roughness.jpg", GL_RED);
    m_duvarAO = loadSingleTexture("assets/textures/duvar_ao.jpg", GL_RED);
    
    stbi_set_flip_vertically_on_load(true);
    m_zeminAlbedo = loadSingleTexture("assets/textures/zemin_albedo.jpg", GL_RGB);
    m_zeminNormal = loadSingleTexture("assets/textures/zemin_normal.jpg", GL_RGB);
    m_zeminRoughness = loadSingleTexture("assets/textures/zemin_roughness.jpg", GL_RED);

    glBindTexture(GL_TEXTURE_2D, 0);
}
