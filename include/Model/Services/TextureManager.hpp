#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include <string>
#include <glad/glad.h>

// Texture yöneticisi sınıfı
class TextureManager {
public:
    ~TextureManager();

    // Oda texture'larını yükle
    void loadRoomTextures();
    
    // Duvar texture'ları
    unsigned int getDuvarAlbedo() const { return m_duvarAlbedo; }
    unsigned int getDuvarNormal() const { return m_duvarNormal; }
    unsigned int getDuvarRoughness() const { return m_duvarRoughness; }
    unsigned int getDuvarAO() const { return m_duvarAO; }
    
    // Tavan texture'ları
    unsigned int getTavanAlbedo() const { return m_tavanAlbedo; }
    unsigned int getTavanNormal() const { return m_tavanNormal; }
    unsigned int getTavanRoughness() const { return m_tavanRoughness; }
    
    // Zemin texture'ları
    unsigned int getZeminAlbedo() const { return m_zeminAlbedo; }
    unsigned int getZeminNormal() const { return m_zeminNormal; }
    unsigned int getZeminRoughness() const { return m_zeminRoughness; }

private:
    // Yardımcı fonksiyon
    unsigned int loadSingleTexture(const std::string& path, GLenum format);
    
    // Duvar texture ID'leri
    unsigned int m_duvarAlbedo = 0;
    unsigned int m_duvarNormal = 0;
    unsigned int m_duvarRoughness = 0;
    unsigned int m_duvarAO = 0;
    
    // Tavan texture ID'leri
    unsigned int m_tavanAlbedo = 0;
    unsigned int m_tavanNormal = 0;
    unsigned int m_tavanRoughness = 0;
    
    // Zemin texture ID'leri
    unsigned int m_zeminAlbedo = 0;
    unsigned int m_zeminNormal = 0;
    unsigned int m_zeminRoughness = 0;
};

#endif
