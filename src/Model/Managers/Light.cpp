#include "Model/Managers/Light.hpp"
#include <glm/gtc/matrix_transform.hpp>

std::vector<Light> createMuseumLights() {
    std::vector<Light> lights;
    
    float xCoord = 59.5f;
    float zCoord = -139.0f;
    
    glm::vec3 museumCenter(0.0f, -5.0f, -70.0f);
    
    glm::vec3 lightPos1 = glm::vec3(-xCoord, 13.5f, -1.0f);
    glm::vec3 direction1 = glm::normalize(museumCenter - lightPos1);
    lights.push_back(Light::createSpot(
        lightPos1,
        direction1,
        glm::vec3(0.18f, 0.17f, 0.12f),
        55.0f,
        70.0f,
        0.05f
    ));
    
    glm::vec3 lightPos2 = glm::vec3(xCoord, 13.5f, -1.0f);
    glm::vec3 direction2 = glm::normalize(museumCenter - lightPos2);
    lights.push_back(Light::createSpot(
        lightPos2,
        direction2,
        glm::vec3(0.18f, 0.17f, 0.12f),
        55.0f,
        70.0f,
        0.05f
    ));
    
    glm::vec3 lightPos3 = glm::vec3(-xCoord, 13.5f, zCoord);
    glm::vec3 direction3 = glm::normalize(museumCenter - lightPos3);
    lights.push_back(Light::createSpot(
        lightPos3,
        direction3,
        glm::vec3(0.32f, 0.30f, 0.22f),
        55.0f,
        70.0f,
        0.05f
    ));
    
    glm::vec3 lightPos4 = glm::vec3(xCoord, 13.5f, zCoord);
    glm::vec3 direction4 = glm::normalize(museumCenter - lightPos4);
    lights.push_back(Light::createSpot(
        lightPos4,
        direction4,
        glm::vec3(0.32f, 0.30f, 0.22f),
        55.0f,
        70.0f,
        0.05f
    ));
    
    // Main light for entrance area
    glm::vec3 entranceTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 entranceLightPos = glm::vec3(0.0f, 5.0f, 10.0f);
    glm::vec3 entranceDirection = glm::normalize(entranceTarget - entranceLightPos);
    lights.push_back(Light::createSpot(
        entranceLightPos,
        entranceDirection,
        glm::vec3(0.45f, 0.42f, 0.35f),
        60.0f,
        75.0f,
        0.3f
    ));
   
    return lights;
}
