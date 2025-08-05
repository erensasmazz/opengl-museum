#ifndef GEOMETRY_RENDERER_HPP
#define GEOMETRY_RENDERER_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Oda geometrisi renderer sınıfı
class GeometryRenderer {
public:
    // Oda yüzey türleri
    enum RoomSurface {
        ARKA_DUVAR = 0,
        SAG_DUVAR = 1,
        SOL_DUVAR = 2,
        TAVAN = 3,
        ZEMIN = 4,
        ON_DUVAR = 5
    };

    GeometryRenderer();
    ~GeometryRenderer();

    // Oda geometrisini hazırla
    void initRoomGeometry();
    
    // Ana render fonksiyonu
    void renderRoom(unsigned int shaderProgram, 
                    unsigned int duvarAlbedo, unsigned int duvarNormal, unsigned int duvarRoughness, unsigned int duvarAO,
                    unsigned int tavanAlbedo, unsigned int tavanNormal, unsigned int tavanRoughness,
                    unsigned int zeminAlbedo, unsigned int zeminNormal, unsigned int zeminRoughness);

private:
    // OpenGL buffer'ları
    unsigned int m_roomVAOs[6];
    unsigned int m_roomVBOs[6];
    
    // Yardımcı fonksiyonlar
    void setupGeometry(unsigned int& vao, unsigned int& vbo, float* vertices, size_t size);
    void bindTextures(unsigned int shaderProgram, unsigned int albedo, unsigned int normal, unsigned int roughness, unsigned int ao = 0);
    void renderWall(unsigned int shaderProgram, unsigned int vaoIndex);
};

#endif
