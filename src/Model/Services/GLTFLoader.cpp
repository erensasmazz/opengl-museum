#include "Model/Services/GLTFLoader.hpp"
#include "Model/Managers/SceneManager.hpp"
#include "View/UI/UIController.hpp"
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <stb_image.h>

bool GLTFMeshLoader::loadModel(const std::string& filepath) {
    // Model dosyasının bulunduğu klasörü kaydet (texture yolları için)
    size_t lastSlash = filepath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        m_baseDirectory = filepath.substr(0, lastSlash + 1);
    } else {
        m_baseDirectory = "";
    }

    tinygltf::TinyGLTF loader;
    std::string err;
    std::string extension = filepath.substr(filepath.find_last_of(".") + 1);
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
    
    bool ret;
    if (extension == "gltf") {
        ret = loader.LoadASCIIFromFile(&model, &err, nullptr, filepath);
    } else {
        ret = false;  // GLB artık desteklenmiyor
    }
    
    if (!ret || !err.empty()) return false;

    // Texture'ları yükle ve mesh verilerini temizle
    loadTextures();
    meshes.clear();
    
    int sceneIndex;
    if (model.defaultScene > -1) {
        sceneIndex = model.defaultScene;
    } else {
        sceneIndex = 0; 
    }
    const tinygltf::Scene& scene = model.scenes[sceneIndex];
    
    for (size_t i = 0; i < scene.nodes.size(); ++i) {
        processNodeRecursive(scene.nodes[i], glm::mat4(1.0f));
    }

    return true;
}

Primitive GLTFMeshLoader::processPrimitive(const tinygltf::Primitive& primitive, const glm::mat4& transform) const {
    Primitive currentPrimitive = {};
    glGenVertexArrays(1, &currentPrimitive.vao);
    glBindVertexArray(currentPrimitive.vao);

    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> texCoords;
    std::vector<glm::vec3> tangents;
    std::vector<glm::vec3> bitangents;
    std::vector<unsigned int> indices;

    const bool isRobotModel = (m_baseDirectory.find("robot") != std::string::npos);

    auto getBufferData = [&](const std::string& attributeName) -> const float* {
        if (!primitive.attributes.count(attributeName)) return nullptr;
        const auto& accessor = model.accessors[primitive.attributes.at(attributeName)];
        const auto& bufferView = model.bufferViews[accessor.bufferView];
        const auto& buffer = model.buffers[bufferView.buffer];
        return reinterpret_cast<const float*>(&(buffer.data[bufferView.byteOffset + accessor.byteOffset]));
    };

    auto processVertexAttribute = [&](const std::string& attrName, auto& container, int componentCount) -> bool {
        const float* bufferData = getBufferData(attrName);
        if (!bufferData) return false;
        
        const auto& accessor = model.accessors[primitive.attributes.at(attrName)];
        container.resize(accessor.count);
        
        for (size_t i = 0; i < accessor.count; ++i) {
            if constexpr (std::is_same_v<typename std::decay_t<decltype(container)>::value_type, glm::vec3>) {
                container[i] = glm::vec3(bufferData[i * componentCount], bufferData[i * componentCount + 1], bufferData[i * componentCount + 2]);
                if (isRobotModel && attrName == "POSITION") {
                    glm::vec4 transformedPos = transform * glm::vec4(container[i], 1.0f);
                    container[i] = glm::vec3(transformedPos);
                } else if (isRobotModel && attrName == "NORMAL") {
                    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(transform)));
                    container[i] = glm::normalize(normalMatrix * container[i]);
                }
            } else if constexpr (std::is_same_v<typename std::decay_t<decltype(container)>::value_type, glm::vec2>) {
                container[i] = glm::vec2(bufferData[i * componentCount], bufferData[i * componentCount + 1]);
            }
        }
        return true;
    };

    // Temel vertex attribute'larını yükle
    processVertexAttribute("POSITION", positions, 3);
    processVertexAttribute("NORMAL", normals, 3);
    processVertexAttribute("TEXCOORD_0", texCoords, 2);
    
    // Tangent varsa bitangent'i de hesapla (normal mapping için gerekli)
    if (processVertexAttribute("TANGENT", tangents, 4)) {
        bitangents.resize(tangents.size());
        const float* bufferData = getBufferData("TANGENT");
        for (size_t i = 0; i < tangents.size(); ++i) {
            float w = bufferData[i * 4 + 3];  // Tangent'in w bileşeni (handedness)
            if (i < normals.size()) {
                bitangents[i] = glm::cross(normals[i], tangents[i]) * w;
            } else {
                bitangents[i] = glm::vec3(0.0f);
            }
        }
    }

    // Index buffer işleme (farklı veri türlerini destekle: byte, short, int)
    if (primitive.indices >= 0) {
        const tinygltf::Accessor& accessor = model.accessors[primitive.indices];
        const tinygltf::BufferView& bufferView = model.bufferViews[accessor.bufferView];
        const tinygltf::Buffer& buffer = model.buffers[bufferView.buffer];

        currentPrimitive.indexCount = accessor.count;
        indices.resize(accessor.count);
        
        const unsigned char* bufferData = &(buffer.data[bufferView.byteOffset + accessor.byteOffset]);
        
        // Index veri türüne göre okuma (memory efficiency için farklı boyutlar)
        switch (accessor.componentType) {
            case TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE:
                currentPrimitive.indexType = GL_UNSIGNED_BYTE;
                for (size_t i = 0; i < accessor.count; ++i) {
                    indices[i] = static_cast<unsigned int>(bufferData[i]);
                }
                break;
            case TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT:
                currentPrimitive.indexType = GL_UNSIGNED_SHORT;
                for (size_t i = 0; i < accessor.count; ++i) {
                    indices[i] = static_cast<unsigned int>(reinterpret_cast<const unsigned short*>(bufferData)[i]);
                }
                break;
            case TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT:
            default:
                currentPrimitive.indexType = GL_UNSIGNED_INT;
                for (size_t i = 0; i < accessor.count; ++i) {
                    indices[i] = reinterpret_cast<const unsigned int*>(bufferData)[i];
                }
                break;
        }

        // OpenGL index buffer oluştur
        glGenBuffers(1, &currentPrimitive.ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, currentPrimitive.ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    }

    // VBO oluşturma helper lambda (kod tekrarını önler)
    auto createVBO = [&](const void* data, size_t size, GLuint attribIndex, GLint components) {
        GLuint vbo;
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, components, GL_FLOAT, GL_FALSE, 0, (void*)0);
        currentPrimitive.vbos.push_back(vbo);
    };

    // Vertex attribute'lar için VBO'ları oluştur (shader location'larına uygun)
    if (!positions.empty()) createVBO(positions.data(), positions.size() * sizeof(glm::vec3), 0, 3);    // Pozisyon
    if (!normals.empty()) createVBO(normals.data(), normals.size() * sizeof(glm::vec3), 1, 3);       // Normal
    if (!texCoords.empty()) createVBO(texCoords.data(), texCoords.size() * sizeof(glm::vec2), 2, 2);  // Texture koordinat
    if (!tangents.empty()) createVBO(tangents.data(), tangents.size() * sizeof(glm::vec3), 3, 3);     // Tangent
    if (!bitangents.empty()) createVBO(bitangents.data(), bitangents.size() * sizeof(glm::vec3), 4, 3); // Bitangent

    glBindVertexArray(0);
    currentPrimitive.materialIdx = primitive.material;
    currentPrimitive.vertexCount = positions.size();
    return currentPrimitive;
}

void GLTFMeshLoader::loadTextures() {
    // GLTF dosyasındaki texture'ları yükle
    for (size_t i = 0; i < model.textures.size(); ++i) {
        const auto& tex = model.textures[i];
        if (tex.source >= 0 && tex.source < model.images.size()) {
            GLuint textureID = loadTextureImage(tex.source);
            glTextureMap[i] = textureID;
        }
    }
    
    // Özel model texture mapping'leri (hardcoded model-texture eşleştirmeleri)
    static const std::map<std::string, std::string> MODEL_TEXTURES = {
        {"KirikLahit", "model_texture.jpg"},
        {"Tarhunda", "model_texture.jpg"},
        {"TamLahit", "model_texture.jpg"},
        {"tombstone", "model_texture.jpg"},
        {"Erkek_Adam_Heykeli", "model_texture.jpg"}
    };
    
    for (const auto& [modelName, textureName] : MODEL_TEXTURES) {
        if (m_baseDirectory.find(modelName) != std::string::npos) {
            GLuint textureID = createTextureFromFile(m_baseDirectory + textureName);
            if (textureID > 0) {
                glTextureMap[99] = textureID;  // Special index for custom textures
            }
            break;
        }
    }
}

GLuint GLTFMeshLoader::createTextureFromFile(const std::string& filepath) {
    int width, height, nrChannels;
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &nrChannels, 0);
    
    if (!data) return 0;
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    
    GLenum format = GL_RGB;
    if (nrChannels == 1) format = GL_RED;
    else if (nrChannels == 3) format = GL_RGB;
    else if (nrChannels == 4) format = GL_RGBA;

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    stbi_image_free(data);
    return textureID;
}

GLuint GLTFMeshLoader::loadTextureImage(int imageIdx) {
    if (imageIdx < 0 || imageIdx >= static_cast<int>(model.images.size())) return 0;

    const auto& image = model.images[imageIdx];
    GLuint textureID;
    glGenTextures(1, &textureID);

    if (!image.image.empty()) {
        GLenum format;
        if (image.component == 3) {
            format = GL_RGB;
        } else {
            format = GL_RGBA;
        }
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, image.width, image.height, 0, format, GL_UNSIGNED_BYTE, image.image.data());
        glGenerateMipmap(GL_TEXTURE_2D);
        return textureID;
    } else if (!image.uri.empty()) {
        glDeleteTextures(1, &textureID);
        return createTextureFromFile(m_baseDirectory + image.uri);
    }
    
    glDeleteTextures(1, &textureID);
    return 0;
}

void GLTFMeshLoader::render(GLuint shaderProgram) const {
    const bool isRobotModel = (m_baseDirectory.find("robot") != std::string::npos);
    float robotArmRotation = 0.0f;
    
    // Robot kol animasyonu için gerekli veriler al
    if (isRobotModel && m_sceneManager) {
        auto robot = m_sceneManager->getRobot();
        RobotArm* robotArm = nullptr;
        if (robot) {
            robotArm = robot->getRobotArm();
        }
        if (robotArm) {
            bool isScanningActive = false;
            auto uiController = m_sceneManager->getUIController();
            if (uiController) isScanningActive = uiController->isScanning();
            
            // Tarama durumu değişince robot kol animasyonunu güncelle
            if (isScanningActive != robotArm->isScanningMode()) {
                robotArm->setScanningMode(isScanningActive);
                if (isScanningActive) robotArm->resetScanningAnimation();
            }
            robotArmRotation = robotArm->getRotationAngle();
        }
    }
    
    // Shader uniform location'ları cache'le (performance için)
    static struct {
        GLint modelLoc = -1, texture1Loc = -1, albedoMapLoc = -1;
        GLint normalMapLoc = -1, roughnessMapLoc = -1, aoMapLoc = -1;
        GLuint lastShaderProgram = 0;
    } uniforms;
    
    // Shader değişirse uniform location'ları yeniden al
    if (uniforms.lastShaderProgram != shaderProgram) {
        uniforms.modelLoc = glGetUniformLocation(shaderProgram, "model");
        uniforms.texture1Loc = glGetUniformLocation(shaderProgram, "texture1");
        uniforms.albedoMapLoc = glGetUniformLocation(shaderProgram, "albedoMap");
        uniforms.normalMapLoc = glGetUniformLocation(shaderProgram, "normalMap");
        uniforms.roughnessMapLoc = glGetUniformLocation(shaderProgram, "roughnessMap");
        uniforms.aoMapLoc = glGetUniformLocation(shaderProgram, "aoMap");
        uniforms.lastShaderProgram = shaderProgram;
    }
    
    int meshIndex = 0;
    
    // Render helper lambda fonksiyonları
    auto renderPrimitive = [&](const Primitive& primitive) {
        glBindVertexArray(primitive.vao);
        if (primitive.indexCount > 0) {
            glDrawElements(GL_TRIANGLES, primitive.indexCount, primitive.indexType, (void*)0);
        } else {
            glDrawArrays(GL_TRIANGLES, 0, primitive.vertexCount);
        }
        glBindVertexArray(0);
    };
    
    auto bindTexture = [&](GLenum textureUnit, GLuint textureID, GLint uniformLoc) {
        glActiveTexture(textureUnit);
        glBindTexture(GL_TEXTURE_2D, textureID);
        if (uniformLoc != -1) glUniform1i(uniformLoc, textureUnit - GL_TEXTURE0);
    };
    
    for (const auto& mesh : meshes) {
        for (const auto& primitive : mesh.primitives) {
            // Robot kol animasyonu - sadece 2. mesh (robot kolu) için
            if (isRobotModel && meshIndex == 1 && std::abs(robotArmRotation) > 0.1f) {
                static const glm::vec3 ROBOT_ARM_PIVOT(1.66025f, 0.562616f, -0.272517f);  // Pivot noktası
                
                // Kol animasyon matrisi hesapla (pivot etrafında rotasyon)
                glm::mat4 armAnimMatrix = glm::translate(glm::mat4(1.0f), ROBOT_ARM_PIVOT) *
                                        glm::rotate(glm::mat4(1.0f), glm::radians(robotArmRotation), glm::vec3(1.0f, 0.0f, 0.0f)) *
                                        glm::translate(glm::mat4(1.0f), -ROBOT_ARM_PIVOT);
                
                if (uniforms.modelLoc != -1) {
                    // Mevcut model matrisini al ve animasyon uygula
                    GLfloat currentModel[16];
                    glGetUniformfv(shaderProgram, uniforms.modelLoc, currentModel);
                    glm::mat4 currentModelMatrix = glm::make_mat4(currentModel);
                    
                    glm::mat4 animatedModel = currentModelMatrix * armAnimMatrix;
                    glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(animatedModel));
                    
                    renderPrimitive(primitive);
                    
                    // Orijinal model matrisini geri yükle
                    glUniformMatrix4fv(uniforms.modelLoc, 1, GL_FALSE, glm::value_ptr(currentModelMatrix));
                } else {
                    renderPrimitive(primitive);
                }
            } else {
                // Normal render (materyal ile)
                if (primitive.materialIdx >= 0) {
                    const auto& material = model.materials[primitive.materialIdx];
                    
                    // Albedo texture belirleme (öncelik sırası: custom -> PBR -> default)
                    GLuint albedoTexture;
                    if (glTextureMap.count(99)) {
                        albedoTexture = glTextureMap.at(99);  // Custom texture
                    } else if (material.pbrMetallicRoughness.baseColorTexture.index >= 0) {
                        albedoTexture = glTextureMap.at(material.pbrMetallicRoughness.baseColorTexture.index);
                    } else if (!glTextureMap.empty()) {
                        albedoTexture = glTextureMap.begin()->second;  // Fallback
                    } else {
                        albedoTexture = 0;
                    }
                    
                    // Texture binding (multiple texture units)
                    bindTexture(GL_TEXTURE0, albedoTexture, uniforms.texture1Loc);
                    if (uniforms.albedoMapLoc != -1) glUniform1i(uniforms.albedoMapLoc, 0);

                    if (material.normalTexture.index >= 0) {
                        bindTexture(GL_TEXTURE1, glTextureMap.at(material.normalTexture.index), uniforms.normalMapLoc);
                    }

                    if (material.pbrMetallicRoughness.metallicRoughnessTexture.index >= 0) {
                        bindTexture(GL_TEXTURE2, glTextureMap.at(material.pbrMetallicRoughness.metallicRoughnessTexture.index), uniforms.roughnessMapLoc);
                    }

                    // Ambient Occlusion texture
                    GLuint aoTexture;
                    if (glTextureMap.count(2)) {
                        aoTexture = glTextureMap.at(2);
                    } else {
                        aoTexture = 0;
                    }
                    bindTexture(GL_TEXTURE3, aoTexture, uniforms.aoMapLoc);
                }

                renderPrimitive(primitive);
            }
        }
        
        meshIndex++;
    }
}

void GLTFMeshLoader::cleanup() {
    for (const auto& mesh : meshes) {
        for (const auto& primitive : mesh.primitives) {
            glDeleteVertexArrays(1, &primitive.vao);
            glDeleteBuffers(primitive.vbos.size(), primitive.vbos.data());
            if (primitive.ebo != 0) {
                glDeleteBuffers(1, &primitive.ebo);
            }
        }
    }
    meshes.clear();

    for (const auto& pair : glTextureMap) {
        glDeleteTextures(1, &pair.second);
    }
    glTextureMap.clear();
}

void GLTFMeshLoader::processNodeRecursive(int nodeIdx, const glm::mat4& parentTransform) {
    if (nodeIdx < 0 || nodeIdx >= model.nodes.size()) return;

    const auto& node = model.nodes[nodeIdx];
    glm::mat4 globalTransform = parentTransform * calculateNodeTransform(node);

    // Bu node'da mesh varsa işle
    if (node.mesh >= 0) {
        const auto& mesh = model.meshes[node.mesh];
        Mesh currentMesh;

        for (const auto& primitive : mesh.primitives) {
            currentMesh.primitives.push_back(processPrimitive(primitive, globalTransform));
        }
        meshes.push_back(currentMesh);
    }

    // Child node'ları recursive olarak işle
    for (size_t i = 0; i < node.children.size(); ++i) {
        processNodeRecursive(node.children[i], globalTransform);
    }
}

AABB GLTFMeshLoader::calculateAABB() const {
    // Cache'lenmiş AABB varsa onu kullan (performance optimizasyonu)
    if (m_cachedAABB.isValid()) {
        return m_cachedAABB;
    }
    
    AABB result;
    
    if (model.scenes.empty()) return result;
    
    // Sahne seçimi
    int sceneIndex;
    if (model.defaultScene > -1) {
        sceneIndex = model.defaultScene;
    } else {
        sceneIndex = 0;
    }
    const tinygltf::Scene& scene = model.scenes[sceneIndex];
    
    // Her root node için AABB hesapla
    for (size_t i = 0; i < scene.nodes.size(); ++i) {
        calculateAABBRecursive(scene.nodes[i], glm::mat4(1.0f), result);
    }
    
    // Sonucu cache'le
    m_cachedAABB = result;
    
    return result;
}

AABB GLTFMeshLoader::calculateTransformedAABB(const glm::mat4& transform) const {
    AABB localAABB = calculateAABB();
    
    if (!localAABB.isValid()) {
        return localAABB;
    }
    
    // AABB corner'larını transform et (basit yaklaşım)
    glm::vec4 transformedMin = transform * glm::vec4(localAABB.min, 1.0f);
    glm::vec4 transformedMax = transform * glm::vec4(localAABB.max, 1.0f);
    
    AABB result;
    result.min = glm::min(glm::vec3(transformedMin), glm::vec3(transformedMax));
    result.max = glm::max(glm::vec3(transformedMin), glm::vec3(transformedMax));
    
    return result;
}

void GLTFMeshLoader::calculateAABBRecursive(int nodeIdx, const glm::mat4& transform, AABB& aabb) const {
    if (nodeIdx < 0 || nodeIdx >= model.nodes.size()) return;

    const auto& node = model.nodes[nodeIdx];
    glm::mat4 globalTransform = transform * calculateNodeTransform(node);

    if (node.mesh >= 0) {
        updateAABBFromMesh(node.mesh, globalTransform, aabb);
    }

    for (size_t i = 0; i < node.children.size(); ++i) {
        calculateAABBRecursive(node.children[i], globalTransform, aabb);
    }
}

glm::mat4 GLTFMeshLoader::calculateNodeTransform(const tinygltf::Node& node) const {
    glm::mat4 localTransform = glm::mat4(1.0f);

    // GLTF node transformation: matrix veya TRS (Translation, Rotation, Scale)
    if (node.matrix.size() == 16) {
        // Direkt matrix varsa kullan
        localTransform = glm::make_mat4(node.matrix.data());
    } else {
        // TRS bileşenlerinden matrix oluştur (sıra önemli: T * R * S)
        if (node.translation.size() == 3) {
            localTransform = glm::translate(localTransform, glm::vec3(node.translation[0], node.translation[1], node.translation[2]));
        }
        if (node.rotation.size() == 4) {
            glm::quat q = glm::make_quat(node.rotation.data());
            localTransform *= glm::mat4_cast(q);
        }
        if (node.scale.size() == 3) {
            localTransform = glm::scale(localTransform, glm::vec3(node.scale[0], node.scale[1], node.scale[2]));
        }
    }

    return localTransform;
}

void GLTFMeshLoader::updateAABBFromMesh(int meshIdx, const glm::mat4& transform, AABB& aabb) const {
    if (meshIdx < 0 || meshIdx >= model.meshes.size()) return;

    const auto& mesh = model.meshes[meshIdx];
    for (const auto& primitive : mesh.primitives) {
        if (!primitive.attributes.count("POSITION")) continue;

        const auto& accessor = model.accessors[primitive.attributes.at("POSITION")];
        const auto& bufferView = model.bufferViews[accessor.bufferView];
        const auto& buffer = model.buffers[bufferView.buffer];
        const float* bufferData = reinterpret_cast<const float*>(&(buffer.data[bufferView.byteOffset + accessor.byteOffset]));

        for (size_t i = 0; i < accessor.count; ++i) {
            glm::vec3 position(bufferData[i * 3], bufferData[i * 3 + 1], bufferData[i * 3 + 2]);
            glm::vec3 worldPos = glm::vec3(transform * glm::vec4(position, 1.0f));
            aabb.min = glm::min(aabb.min, worldPos);
            aabb.max = glm::max(aabb.max, worldPos);
        }
    }
} 