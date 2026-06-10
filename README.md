Joystick ile Kontrol Edilen OLED Gözler

Bu proje, bir **Arduino Uno R3**, bir **Joystick Modülü** ve bir **0.96" I2C SSD1306 OLED ekran** kullanarak, joystick hareketlerine gerçek zamanlı tepki veren interaktif bir göz animasyonu oluşturur.

Gözler, joystick'in hareketine göre hareket eder ve joystick üzerindeki buton kullanıldığında bir "göz kırpma" animasyonu tetiklenir.

## 🚀 Özellikler
* **Gerçek Zamanlı Takip:** Joystick hareketlerine anında tepki veren gözbebekleri.
* **Göz Kırpma Animasyonu:** Butona basıldığında tetiklenen interaktif göz kırpma efekti.
* **Yazılımsal Kalibrasyon:** Özel pin konfigürasyonu (A0/A1) için optimize edilmiş çaprazlık ve yön düzeltmesi.

## 🛠 Gereksinimler
* Arduino Uno R3
* 0.96" I2C SSD1306 OLED Ekran
* Joystick Modülü
* Breadboard
* Jumper Kablolar (Erkek-Erkek, Erkek-Dişi)

## 🔌 Bağlantı Şeması

| Bileşen | Pin | Arduino Uno R3 |
| :--- | :--- | :--- |
| **Joystick** | VCC | 5V |
| **Joystick** | GND | GND |
| **Joystick** | VRx | **A1** |
| **Joystick** | VRy | **A0** |
| **Joystick** | SW | 2 |
| **OLED** | VCC | 5V |
| **OLED** | GND | GND |
| **OLED** | SDA | A4 |
| **OLED** | SCL | A5 |

> **Not:** Breadboard üzerinde güç hattı (5V ve GND) dağıtımı yaparak bağlantılarınızı daha düzenli hale getirebilirsiniz.

## 📚 Kütüphaneler
Projeyi derlemek için Arduino IDE "Kütüphane Yöneticisi" üzerinden aşağıdaki kütüphanelerin yüklü olduğundan emin olun:
1. **Adafruit SSD1306**
2. **Adafruit GFX Library**

## 💻 Yazılımsal Kalibrasyon
Kod içerisinde `pinX = A1` ve `pinY = A0` olarak tanımlanmıştır. Donanımsal bağlantı ile kod uyumunu sağlamak için `map()` fonksiyonları ile yön düzeltmesi yapılmıştır:
```cpp
// X ve Y eksenlerini donanıma göre tersleyerek/haritalandırarak 
// gözün doğal hareket etmesini sağlıyoruz.
int offsetX = map(yVal, 0, 1023, 8, -8); 
int offsetY = map(xVal, 0, 1023, -8, 8);
