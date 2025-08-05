#include "View/Rendering/GeometryRenderer.hpp"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

GeometryRenderer::GeometryRenderer() {
    for (int i = 0; i < 6; ++i) {
        m_roomVAOs[i] = 0;
        m_roomVBOs[i] = 0;
    }
}

GeometryRenderer::~GeometryRenderer() {
    glDeleteVertexArrays(6, m_roomVAOs);
    glDeleteBuffers(6, m_roomVBOs);
}

void GeometryRenderer::setupGeometry(unsigned int& vao, unsigned int& vbo, float* vertices, size_t size) {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    
    // Vertex attributes - position, normal, texture coordinates
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
}

void GeometryRenderer::bindTextures(unsigned int shaderProgram, unsigned int albedo, unsigned int normal, unsigned int roughness, unsigned int ao) {
    // PBR texture binding (her texture unit'e farklı map olsun)
    glActiveTexture(GL_TEXTURE1); 
    glBindTexture(GL_TEXTURE_2D, albedo); 
    glUniform1i(glGetUniformLocation(shaderProgram, "albedoMap"), 1);
    
    glActiveTexture(GL_TEXTURE2); 
    glBindTexture(GL_TEXTURE_2D, normal); 
    glUniform1i(glGetUniformLocation(shaderProgram, "normalMap"), 2);
    
    glActiveTexture(GL_TEXTURE3); 
    glBindTexture(GL_TEXTURE_2D, roughness); 
    glUniform1i(glGetUniformLocation(shaderProgram, "roughnessMap"), 3);
    
    if (ao != 0) {
        glActiveTexture(GL_TEXTURE4); 
        glBindTexture(GL_TEXTURE_2D, ao); 
        glUniform1i(glGetUniformLocation(shaderProgram, "aoMap"), 4);
    }
    
    glUniform1i(glGetUniformLocation(shaderProgram, "usePBR"), 1);
}

void GeometryRenderer::renderWall(unsigned int shaderProgram, unsigned int vaoIndex) {
    glm::mat4 model = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(m_roomVAOs[vaoIndex]);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void GeometryRenderer::initRoomGeometry() {
    // Müze odası geometrisi - her duvar için ayrı vertex array
    float arkaduvarVertexleri[] = {
        -60.0f, -13.75f, -140.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
        60.0f, -13.75f, -140.0f,  0.0f, 0.0f, 1.0f,  2.0f, 0.0f,
        60.0f,  13.75f, -140.0f,  0.0f, 0.0f, 1.0f,  2.0f, 1.0f,

        -60.0f, -13.75f, -140.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
        60.0f,  13.75f, -140.0f,  0.0f, 0.0f, 1.0f,  2.0f, 1.0f,
        -60.0f,  13.75f, -140.0f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f
    };

    float sagduvarVertexleri[] = {
        60.0f, -13.75f,  0.0f,    1.0f, 0.0f, 0.0f,    0.0f, 0.0f,
        60.0f, -13.75f, -140.0f,   1.0f, 0.0f, 0.0f,    2.0f, 0.0f,
        60.0f,  13.75f, -140.0f,   1.0f, 0.0f, 0.0f,    2.0f, 1.0f,

        60.0f, -13.75f,  0.0f,    1.0f, 0.0f, 0.0f,    0.0f, 0.0f,
        60.0f,  13.75f, -140.0f,   1.0f, 0.0f, 0.0f,    2.0f, 1.0f,
        60.0f,  13.75f,  0.0f,    1.0f, 0.0f, 0.0f,    0.0f, 1.0f
    };

    float solduvarVertexleri[] = {
        -60.0f, -13.75f, -140.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        -60.0f, -13.75f,  0.0f,   -1.0f, 0.0f, 0.0f,   2.0f, 0.0f,
        -60.0f,  13.75f,  0.0f,   -1.0f, 0.0f, 0.0f,   2.0f, 1.0f,

        -60.0f, -13.75f, -140.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        -60.0f,  13.75f,  0.0f,   -1.0f, 0.0f, 0.0f,   2.0f, 1.0f,
        -60.0f,  13.75f, -140.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 1.0f
    };

    float tavanVertexleri[] = {
        -60.0f, 13.75f,  0.0f,     0.0f, -1.0f, 0.0f,   0.0f, 0.0f,
        60.0f, 13.75f,  0.0f,     0.0f, -1.0f, 0.0f,   2.0f, 0.0f,
        60.0f, 13.75f, -140.0f,    0.0f, -1.0f, 0.0f,   2.0f, 1.0f,

        -60.0f, 13.75f,  0.0f,     0.0f, -1.0f, 0.0f,   0.0f, 0.0f,
        60.0f, 13.75f, -140.0f,    0.0f, -1.0f, 0.0f,   2.0f, 1.0f,
        -60.0f, 13.75f, -140.0f,    0.0f, -1.0f, 0.0f,   0.0f, 1.0f
    };

    float zeminVertexleri[] = {
        -60.0f, -13.75f,  0.0f,  0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        60.0f, -13.75f,  0.0f,  0.0f, 1.0f, 0.0f,   2.0f, 0.0f,
        60.0f, -13.75f, -140.0f, 0.0f, 1.0f, 0.0f,   2.0f, 1.0f,

        -60.0f, -13.75f,  0.0f,  0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        60.0f, -13.75f, -140.0f, 0.0f, 1.0f, 0.0f,   2.0f, 1.0f,
        -60.0f, -13.75f, -140.0f, 0.0f, 1.0f, 0.0f,   0.0f, 1.0f
    };
    
    float onduvarVertexleri[] = {
        -60.0f, -13.75f, 0.0f,  0.0f, 0.0f, -1.0f,  0.0f, 0.0f,
        60.0f, -13.75f, 0.0f,  0.0f, 0.0f, -1.0f,  2.0f, 0.0f,
        60.0f,  13.75f, 0.0f,  0.0f, 0.0f, -1.0f,  2.0f, 1.0f,
        
        -60.0f, -13.75f, 0.0f,  0.0f, 0.0f, -1.0f,  0.0f, 0.0f,
        60.0f,  13.75f, 0.0f,  0.0f, 0.0f, -1.0f,  2.0f, 1.0f,
        -60.0f,  13.75f, 0.0f,  0.0f, 0.0f, -1.0f,  0.0f, 1.0f
    };
    
    // Her duvar için VAO ve VBO oluştur
    setupGeometry(m_roomVAOs[ARKA_DUVAR], m_roomVBOs[ARKA_DUVAR], arkaduvarVertexleri, sizeof(arkaduvarVertexleri));
    setupGeometry(m_roomVAOs[SAG_DUVAR], m_roomVBOs[SAG_DUVAR], sagduvarVertexleri, sizeof(sagduvarVertexleri));
    setupGeometry(m_roomVAOs[SOL_DUVAR], m_roomVBOs[SOL_DUVAR], solduvarVertexleri, sizeof(solduvarVertexleri));
    setupGeometry(m_roomVAOs[TAVAN], m_roomVBOs[TAVAN], tavanVertexleri, sizeof(tavanVertexleri));
    setupGeometry(m_roomVAOs[ZEMIN], m_roomVBOs[ZEMIN], zeminVertexleri, sizeof(zeminVertexleri));
    setupGeometry(m_roomVAOs[ON_DUVAR], m_roomVBOs[ON_DUVAR], onduvarVertexleri, sizeof(onduvarVertexleri));
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void GeometryRenderer::renderRoom(unsigned int shaderProgram, 
                                 unsigned int duvarAlbedo, unsigned int duvarNormal, unsigned int duvarRoughness, unsigned int duvarAO,
                                 unsigned int tavanAlbedo, unsigned int tavanNormal, unsigned int tavanRoughness,
                                 unsigned int zeminAlbedo, unsigned int zeminNormal, unsigned int zeminRoughness) {
    
    // Duvarları render et (aynı texture set)
    bindTextures(shaderProgram, duvarAlbedo, duvarNormal, duvarRoughness, duvarAO);
    renderWall(shaderProgram, ARKA_DUVAR);
    renderWall(shaderProgram, SAG_DUVAR);
    renderWall(shaderProgram, SOL_DUVAR);
    renderWall(shaderProgram, ON_DUVAR);
    
    // Tavan için farklı texture
    bindTextures(shaderProgram, tavanAlbedo, tavanNormal, tavanRoughness);
    renderWall(shaderProgram, TAVAN);
    
    // Zemin için farklı texture
    bindTextures(shaderProgram, zeminAlbedo, zeminNormal, zeminRoughness);
    renderWall(shaderProgram, ZEMIN);
    glBindVertexArray(0);
}
