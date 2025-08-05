#include "MuseumObject.hpp"

MuseumObject::MuseumObject(std::string name, glm::vec3 position, float scale)
    : m_name(std::move(name)),
      m_position(position),
      m_scale(scale)
{ }

MuseumObject::~MuseumObject() = default;

const glm::vec3& MuseumObject::getPosition() const {
    return m_position;
}

float MuseumObject::getScale() const {
    return m_scale;
}

void MuseumObject::setPosition(const glm::vec3& pos) {
    m_position = pos;
}

void MuseumObject::setScale(float s) {
    m_scale = s;
}

void MuseumObject::setScale(const glm::vec3& s) {
    // 3D scale vektöründen tek bir değer hesapla (ortalama)
    m_scale = (s.x + s.y + s.z) / 3.0f;
}

void MuseumObject::setModelPath(const std::string& path) {
    m_modelPath = path;
}

const std::string& MuseumObject::getModelPath() const {
    return m_modelPath;
}

void MuseumObject::setModel(const Model& m) {
    m_model = m;
}

void MuseumObject::setBounds(const BoundingBox& b) {
    m_bounds = b;
}

void MuseumObject::setMessage(const std::string& msg) {
    m_message = msg;
}
