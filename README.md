# Virtual Museum Simulation

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B17-blue" alt="C++17"/>
  <img src="https://img.shields.io/badge/Graphics-OpenGL%203.3-green" alt="OpenGL"/>
  <img src="https://img.shields.io/badge/Architecture-MVVM-orange" alt="MVVM"/>
  <img src="https://img.shields.io/badge/Principles-SOLID-purple" alt="SOLID"/>
  <img src="https://img.shields.io/badge/Build-CMake-red" alt="CMake"/>
</p>

## 🎬 Demo Video

Projemizin canlı çalışma halini aşağıdaki demo videosunda görebilirsiniz. Video, müze ortamında robot etkileşimi, dinamik ışıklandırma sistemi, gerçek zamanlı render özellikleri ve kullanıcı arayüzünün nasıl çalıştığını detaylı olarak göstermektedir.

[![Demo Video](https://img.shields.io/badge/▶️%20Demo%20Video-İzlemek%20İçin%20Tıklayın-red?style=for-the-badge&logo=youtube&logoColor=white)](https://youtu.be/kYB7B3OfvCc)

### 📹 Videoda Gösterilen Özellikler:
- 🏛️ **Gerçekçi Müze Ortamı**: PBR tabanlı render sistemi ve spot ışıklandırma
- 🤖 **Robot Rehber Sistemi**: Manuel kontrol ve robot kol animasyonları  
- 🎮 **Interaktif Kontroller**: First/Third person kamera geçişleri ve smooth hareket
- 🔍 **Model Tarama**: Robot kolunun eserleri tarama animasyonları
- 📊 **Real-time UI**: ImGui tabanlı kontrol paneli ve eser bilgileri
- 💡 **Dinamik Işıklandırma**: Spot ışıklar ve sahne aydınlatması
- 🎨 **Texture Sistemi**: Yüksek kaliteli materyal renderları ve PBR mapping

<br>

## 📁 Model ve Tasarım Dosyaları

[![Google Drive](https://img.shields.io/badge/📁%20Model%20Arşivi%20(ZIP)-Buraya%20Tıklayın-blue?style=for-the-badge&logo=google-drive&logoColor=white)](https://drive.google.com/file/d/1T0OMJHouSm7fmsdyTdTXOgNMqau-4E9f/view?usp=drivesdk)

### 🧰 İçerik Açıklaması

> 📦 **ZIP Arşivi İçeriği**  
> Bu arşiv, projede kullanılan tüm modellerin Blender ile **tamamen manuel olarak** oluşturulduğunu belgeleyen içerikleri barındırır. **Herhangi bir yapay zeka aracı kullanılmamıştır.**

- 💾 `.blend` dosyaları – Blender’da elle modellenmiş robot kolu, müze objeleri, heykeller vb.  
- 🎨 `Textures/` klasörü – Her model için manuel olarak hazırlanmış doku (texture) dosyaları  
- 🖼️ `Screenshots/` klasörü – Modelleme sürecinde Blender üzerinden alınmış ekran görüntüleri  
  - Sculpting, UV mapping, texture painting ve shader düzenleme aşamaları  
  - Her aşama, modelin AI değil **insan eliyle** oluşturulduğuna açık bir kanıttır  

> 🔒 Bu içerikler, modelleme sürecinin gerçekliğini ve emek yoğun üretim yöntemlerini açıkça ortaya koymaktadır.

 
## 📄 Dokümantasyon ve Teslim Dosyaları

`docs/` klasörü yalnızca bir `.gitkeep` içermekle kalmaz; aynı zamanda proje teslimi için hazırlanmış **tüm önemli dökümanları ve diyagramları** barındırır:

- 📄 **Delivery_Report.docx / .pdf** — Projenin final raporu, açıklamaları ve işleyişi  
- 🧩 **ClassDiagram.png** — Sınıf yapısını gösteren UML diyagramı  
- 🧠 **SoftwareArchitectDiagram.png** — Yazılım mimarisi yapısını tanımlar  
- 🔄 **WorkFlowDiagram.png** — Geliştirme süreci ve ekip içi iş akışını gösterir  

> ✅ Bu klasör, sadece boş klasör koruma amacıyla değil; **projenin tüm mantıksal yapısını, tasarım kararlarını ve final rapor içeriğini** sunar.

## 📋 Proje Açıklaması

VirtualMuseum, OpenGL 3.3 ve C++17 kullanılarak geliştirilmiş interaktif 3D müze simülasyonudur. Proje, **MVVM (Model-View-ViewModel)** mimari deseni ve **SOLID principles** kullanılarak organize edilmiş, spot ışıklandırma sistemi ve robot etkileşimi içeren kapsamlı bir grafik uygulamasıdır.

## 🏗️ Mimari Yapı (MVVM + SOLID)

Proje, modern yazılım geliştirme prensipleri doğrultusunda **MVVM (Model-View-ViewModel)** mimarisine ve **SOLID prensiplerine** göre strukturize edilmiştir:

### 🎯 SOLID Principles Implementation

#### **S** - Single Responsibility Principle (Tek Sorumluluk İlkesi)
- **`Camera`**: Yalnızca kamera transformasyonları ve pozisyon kontrolü
- **`Robot`**: Sadece robot hareketi ve navigasyon mantığı
- **`Renderer`**: Yalnızca OpenGL render işlemleri
- **`TextureManager`**: Sadece texture yükleme ve yönetimi
- **`UIController`**: Yalnızca kullanıcı arayüzü kontrolü

#### **O** - Open/Closed Principle (Açık/Kapalı İlkesi)
- **`MuseumObject`**: Base class olarak genişlemeye açık, değişikliğe kapalı
- **`Shader`**: Yeni shader tiplerinin eklenmesine izin veren esnek yapı
- **`ResourceManager`**: Yeni kaynak tiplerini destekleyen modüler tasarım

#### **L** - Liskov Substitution Principle (Liskov Yerine Geçme İlkesi)
- **Object hierarchy**: Tüm müze nesneleri `MuseumObject` türevleri olarak değiştirilebilir
- **Renderer components**: Farklı render bileşenleri tutarlı interface kullanır

#### **I** - Interface Segregation Principle (Arayüz Ayrıştırma İlkesi)
- **Modular interfaces**: Her sınıf yalnızca ihtiyaç duyduğu metotları expose eder
- **Specialized managers**: TextureManager, ResourceManager ayrı sorumluluklar
- **Clean dependencies**: Gereksiz bağımlılıklar elimine edilmiş

#### **D** - Dependency Inversion Principle (Bağımlılığı Tersine Çevirme İlkesi)
- **Abstraction-based design**: Somut sınıflar yerine soyutlamalara bağımlılık
- **Dependency injection**: Yüksek seviye modüller alt seviye detaylara bağımlı değil
- **Loose coupling**: Sınıflar arası gevşek bağlantı

### 📁 Klasör Yapısı

```
src/
├── Model/                    # Veri ve İş Mantığı Katmanı
│   ├── Data/                 # Veri Modelleri
│   │   ├── Camera.cpp        # Kamera kontrolü ve transformasyonları
│   │   ├── MuseumObject.cpp  # Müze nesneleri temel sınıfı
│   │   ├── Robot.cpp         # Robot hareket ve kontrol sistemi
│   │   └── RobotArm.cpp      # Robot kol animasyonları
│   ├── Services/             # İş Mantığı Servisleri
│   │   ├── GLTFLoader.cpp    # GLTF model yükleme servisi
│   │   ├── ResourceManager.cpp # Kaynak yönetimi
│   │   └── TextureManager.cpp # Texture yönetimi
│   └── Managers/             # Yönetici Sınıfları
│       ├── SceneManager.cpp  # Sahne ve nesne yönetimi
│       └── Light.cpp         # Spot ışıklandırma sistemi
├── View/                     # Sunum Katmanı
│   ├── UI/                   # Kullanıcı Arayüzü
│   │   └── UIController.cpp  # ImGui tabanlı kontrol paneli
│   └── Rendering/            # Render Sistemi
│       ├── Renderer.cpp      # Ana render motoru
│       ├── GeometryRenderer.cpp # Geometri render sistemi
│       └── shader.cpp        # Shader programları
└── ViewModel/                # Sunum Mantığı
    └── MuseumSimulation.cpp  # Ana uygulama döngüsü ve koordinasyon
```

## 🔧 Teknoloji Yığını

### Temel Teknolojiler
- **C++17**: Modern C++ standartları
- **OpenGL 3.3 Core Profile**: Grafik rendering
- **GLFW**: Pencere ve input yönetimi
- **GLAD**: OpenGL fonksiyon yükleme

### Kütüphaneler
- **GLM**: Matematik işlemleri ve transformasyonlar
- **ImGui**: Gerçek zamanlı kullanıcı arayüzü
- **TinyGLTF**: GLTF format desteği
- **STB**: Texture yükleme

## 🎮 Kontroller ve Özellikler

### 🖱️ Kamera Kontrolleri
- **Fare**: Kamera yönünü değiştirme (First Person View)
- **W, A, S, D**: İleri, sol, geri, sağ hareket
- **Space**: Yukarı hareket
- **Ctrl**: Aşağı hareket
- **R**: Kameradan robota / robottan kameraya görünüm değiştirme
- **Mouse Scroll**: Yakınlaştırma/Uzaklaştırma

### 🤖 Robot Kontrolleri
- **W, A, S, D**: Robot hareket kontrolleri (3rd person modda)
- **Fare**: Robot yön kontrolü (3rd person modda)
- **Robot Kol**: Nesneleri tarama animasyonu
- **↑, ↓ (Ok tuşları)**: Robot kol hareket kontrolü
- **ESC**: Panel kapatma / mod çıkışı

### 💡 Işıklandırma Sistemi
- **Spot Işıklar**: 5 adet spot ışık ile müze aydınlatması
- **Dinamik Işık**: Eserlere özel pozisyonlandırılmış aydınlatma
- **PBR Lighting**: Fiziksel tabanlı ışık hesaplamaları

### 🖥️ Kullanıcı Arayüzü
- **Real-time Performance Monitor**: FPS ve sistem bilgileri
- **Robot Control Panel**: Robot hareket ve mod kontrolleri
- **Scanning System**: Eser yakınındayken tarama paneli
- **Object Information**: Seçilen eser bilgileri ve detayları
- **Interactive Panels**: ESC ve Enter tuşları ile panel kontrolü

## 🚀 Kurulum ve Çalıştırma

### Gereksinimler
- **Compiler**: GCC 9+ veya Clang 10+ (C++17 desteği)
- **CMake**: 3.20 veya üzeri
- **OpenGL**: 3.3 veya üzeri destekli grafik kartı
- **İşletim Sistemi**: Linux (Ubuntu 20.04+), Windows 10+, macOS 10.15+

### Bağımlılıklar (Ubuntu)
```bash
sudo apt update
sudo apt install cmake build-essential libglfw3-dev libglm-dev
```

### Derleme ve Çalıştırma
```bash
# Repository'yi klonlayın
git clone [repository-url]
cd VirtualMuseum

# Otomatik build ve çalıştırma
./run
```

### Manuel Derleme
```bash
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
cd ..
./bin/VirtualMuseum
```
## ⚠️ Sık Karşılaşılan Hata ve Çözümü

**Hata:**
![Hata](https://github.com/user-attachments/assets/4278094f-a1a7-4a4e-8af0-35be3ffc8f4d)
```
./run: satır 5: cmake: komut yok
make: *** Hedef belirtilmemiş ve makefile dosyası bulunamadı. Durdu.
```

**Çözüm:**
Bu hatayı alıyorsanız, sisteminizde CMake ve bazı temel geliştirme kütüphaneleri eksik demektir. Aşağıdaki komutu terminalde çalıştırarak eksik bağımlılıkları yükleyebilirsiniz:
```bash
sudo apt-get install -y build-essential cmake libglfw3-dev libgl1-mesa-dev
```
Kurulumdan sonra tekrar `./run` komutunu çalıştırabilirsiniz.


## 🎯 Öne Çıkan Özellikler

### 🏛️ Gerçekçi Müze Ortamı
- **Spot Işıklandırma**: 5 adet spot ışık ile optimize edilmiş aydınlatma
- **PBR Materyal Sistemi**: Physically Based Rendering desteği
- **Sınırlandırılmış Hareket**: Müze duvarları içinde kısıtlı kamera hareketi

### 🤖 Gelişmiş Robot Simülasyonu
- **Manuel Kontrol**: WASD ve fare ile robot kontrolü
- **3rd Person Kamera**: Robot görüş açısından müze gezintisi
- **Robot Kol Animasyonu**: Yukarı/aşağı ok tuşları ile kol kontrolü
- **Çarpışma Algılama**: Eserlerle real-time collision detection
- **Yakınlık Algılama**: Eserlere yaklaşınca otomatik tarama paneli

### 🎨 Render Özellikleri
- **Modern OpenGL**: 3.3 Core Profile kullanımı
- **GLTF Model Desteği**: TinyGLTF kütüphanesi ile model yükleme
- **PBR Shader Pipeline**: Albedo, Normal, Roughness, AO mapping
- **Optimized Rendering**: Efficient draw call management


## 🗂️ Dosya Formatları

### Desteklenen 3D Formatlar
- **.gltf**: Ana model formatı (JSON tabanlı)
- **Binary veriler**: .bin dosyaları ile mesh geometrisi

### Texture Formatları
- **.jpg/.jpeg**: Sıkıştırılmış texture'lar (ana format)
- **.png**: Alpha channel desteği ile
- **PBR Maps**: Albedo, Normal, Roughness, AO texture desteği

## 🎨 Özel İçerik ve Varlıklar

### 🖼️ Texture'lar ve Materyaller
Bu projede kullanılan **Tüm texture'lar ekibimiz tarafından özgün olarak oluşturulmuştur**. Her bir yüzey materyali, müze ortamının gerçekçiliğini artırmak amacıyla özenle tasarlanmış ve optimize edilmiştir.

#### Texture Konumları:
```
assets/textures/
├── duvar_albedo.jpg          # Duvar ana renk texture'ı
├── duvar_normal.jpg          # Duvar normal mapping
├── duvar_roughness.jpg       # Duvar pürüzlülük haritası
├── duvar_ao.jpg              # Duvar ambient occlusion
├── tavan_albedo.jpg          # Tavan ana renk texture'ı
├── tavan_normal.jpg          # Tavan normal mapping
├── tavan_roughness.jpg       # Tavan pürüzlülük haritası
├── zemin_albedo.jpg          # Zemin ana renk texture'ı
├── zemin_normal.jpg          # Zemin normal mapping
└── zemin_roughness.jpg       # Zemin pürüzlülük haritası

assets/models/*/
├── model_texture.jpg         # Ana model texture'ı
├── Baketo.jpg               # Özel bronz materyal texture'ı
└── *.jpg                    # Diğer texture dosyaları
```

### 🏺 3D Modeller ve Müze Eserleri
Projede sergilenen **Tüm müze eserleri ve 3D modeller ekibimiz tarafından özgün olarak tasarlanmış ve modellenmiştir**. Her bir eser, tarihi ve kültürel değerlerini yansıtacak şekilde detaylı bir çalışma ile oluşturulmuştur.

#### Model Konumları ve Açıklamaları:
```
assets/models/
├── KirikLahit/               # Roma Dönemi Kırık Lahit
│   ├── LAHIT.gltf           # Ana GLTF model dosyası
│   ├── LAHIT.bin            # Binary mesh verileri
│   └── model_texture.jpg    # Özel texture seti
├── Erkek_Adam_Heykeli/       # Roma Dönemi Erkek Heykeli
│   ├── erkekheykeli.gltf    # Ana GLTF model dosyası
│   ├── erkekheykeli.bin     # Binary mesh verileri
│   └── Baketo.jpg           # Bronz materyal texture'ı
├── Tarhunda/                 # Hitit Tanrı Heykeli
│   ├── Tarhunda.gltf        # Ana GLTF model dosyası
│   ├── Tarhunda.bin         # Binary mesh verileri
│   └── model_texture.jpg    # Taş materyal texture'ı
├── TamLahit/                 # Roma Dönemi Tam Lahit
│   ├── TamLahit.gltf        # Ana GLTF model dosyası
│   ├── TamLahit.bin         # Binary mesh verileri
│   └── model_texture.jpg    # Mermer materyal texture'ı
├── tombstone/                # Roma Dönemi Mezar Taşı
│   ├── Tombstone.gltf       # Ana GLTF model dosyası
│   ├── Tombstone.bin        # Binary mesh verileri
│   └── model_texture.jpg    # Taş materyal texture'ı
└── robot/                    # Müze Rehber Robotu
    ├── LittleRobot.gltf     # Ana GLTF model dosyası
    ├── LittleRobot.bin      # Binary mesh verileri
    └── robot_texture.jpg    # Metal materyal texture'ı
```

#### Tasarım Özellikleri:
- **GLTF Format**: Modern, optimize edilmiş model formatı
- **Binary Mesh Data**: Hızlı yükleme için optimize edilmiş geometri
- **PBR Materyal Sistemi**: Physically Based Rendering için optimize edilmiş materyaller
- **Özel Texture'lar**: Her model için özelleştirilmiş texture setleri
- **Optimized Geometri**: Performans ve kalite dengesi gözetilerek modellenmiştir
- **Tarihi Doğruluk**: Her eser kendi döneminin sanat ve mimari özelliklerini yansıtır

### 🎭 Telif Hakları ve Özgünlük
- Tüm 3D modeller **%100 özgün** tasarım ve modellemedir
- Texture'lar **sıfırdan oluşturulmuş** ve proje için özelleştirilmiştir
- Hiçbir hazır varlık veya üçüncü parti kaynak kullanılmamıştır
- **Akademik kullanım** ve **Eğitim amaçlı** geliştirilmiştir

## 🔬 Geliştici Notları

### Code Quality
- **Modern C++**: RAII, Smart Pointers, Move Semantics
- **Design Patterns**: MVVM, Factory, Observer
- **Clean Code**: Gereksiz kod ve import'lar temizlendi
- **Memory Management**: Automatic resource cleanup

### Performance Optimizations
- **Streamlined Rendering**: Sadece gerekli draw call'lar
- **Efficient Model Loading**: GLTF format ile optimize yükleme
- **Memory Usage**: Kullanılmayan değişkenler ve fonksiyonlar kaldırıldı

## 👥 Geliştiriciler

1. **Geliştirici**: İbrahim Ümit TAŞ - 2021555061
   - **Üniversite**: Çukurova Üniversitesi
   - **Bölüm**: Bilgisayar Mühendisliği
   - **Proje Türü**: Computer Graphics Assignment

2. **Geliştirici**: Emre KARAMAN - 2021555034
   - **Üniversite**: Çukurova Üniversitesi
   - **Bölüm**: Bilgisayar Mühendisliği
   - **Proje Türü**: Computer Graphics Assignment

3. **Geliştirici**: Eren ŞAŞMAZ - 2021555058
   - **Üniversite**: Çukurova Üniversitesi
   - **Bölüm**: Bilgisayar Mühendisliği
   - **Proje Türü**: Computer Graphics Assignment

---

<p align="center">
  <strong>Modern C++ ile geliştirilmiş, MVVM mimarisi kullanan profesyonel Virtual Museum simülasyonu</strong>
</p>
