#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <string>
#include <unordered_map>

// Singleton resource manager sınıfı
class ResourceManager {
public:
    static ResourceManager& instance();

    // Texture yükleme ve erişim
    unsigned int loadTexture(const std::string& path, bool isSRGB = false, bool isRedChannel = false);
    unsigned int getTexture(const std::string& path) const;

    // Model yükleme ve erişim
    unsigned int loadModel(const std::string& path);
    unsigned int getModel(const std::string& path) const;

private:
    ResourceManager() = default;
    ~ResourceManager() = default;
    
    // Singleton pattern copy constructor ve assignment operator engelle
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Resource cache'leri
    std::unordered_map<std::string, unsigned int> m_textures;
    std::unordered_map<std::string, unsigned int> m_models;
};

#endif