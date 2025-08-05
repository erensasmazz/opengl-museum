#include "ViewModel/MuseumSimulation.hpp"
#include "Model/Data/Camera.hpp"
#include <glm/glm.hpp>

int main(int argc, char* argv[]) {
    // Ana simülasyon nesnesini oluştur
    MuseumSimulation simulation;
    
    // Pencere ve OpenGL sistemi başlatma (1024x768 çözünürlük)
    if (!simulation.init(1024, 768, "Virtual Museum Simulation")) {
        return -1;  // Başlatma başarısız olursa programdan çık
    }
    
    // Kamerayı başlangıç pozisyonuna yerleştir
    if (simulation.getCamera()) {
        simulation.getCamera()->setPosition(glm::vec3(0.0f, 2.0f, 5.0f));
    }
    
    // Ana simülasyon döngüsünü başlat (program burada kalır)
    simulation.run();
    
    return 0;
} 