#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 

#define OLED_RESET     -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pin Tanımlamalarına HİÇ DOKUNMADIK (A1 ve A0 senin bıraktığın gibi)
const int pinX = A1;  
const int pinY = A0;  
const int pinSW = 2;  

// Göz merkezleri ve boyutları
const int eye1_centerX = 40;
const int eye2_centerX = 88;
const int eye_centerY = 32;
const int eye_radius = 20;    
const int pupil_radius = 6;  

void setup() {
  pinMode(pinSW, INPUT_PULLUP); 

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    for(;;); 
  }
  
  display.clearDisplay();
  display.display();
}

void loop() {
  // Joystick butonuna basıldı mı kontrol et (LOW = Basıldı)
  if (digitalRead(pinSW) == LOW) {
    
    // ---- 1. ADIM: GÖZÜ KAPAT (GÖZ KIRPMA ANİMASYONU) ----
    display.clearDisplay();
    display.drawLine(eye1_centerX - eye_radius, eye_centerY, eye1_centerX + eye_radius, eye_centerY, WHITE);
    display.drawLine(eye2_centerX - eye_radius, eye_centerY, eye2_centerX + eye_radius, eye_centerY, WHITE);
    display.display();
    
    delay(150); 
    
    while(digitalRead(pinSW) == LOW) {
      delay(10);
    }
  }

  // ---- 2. ADIM: NORMAL DURUM (GÖZLER AÇIK VE HAREKETLİ) ----
  int xVal = analogRead(pinX);
  int yVal = analogRead(pinY);

  // Pin ayarlarını değiştirmeden çaprazlığı ve tersliği çözen yeni haritalandırma:
  // X değerini Y eksenine (offsetY), Y değerini ise X eksenine (offsetX) yönlendirerek 
  // ve sınırları (8, -8) şeklinde ters çevirerek yazılımsal kalibrasyon sağladık.
  int offsetX = map(yVal, 0, 1023, 8, -8); 
  int offsetY = map(xVal, 0, 1023, -8, 8); 

  display.clearDisplay();

  // Göz beyazı dış çerçeveleri
  display.drawCircle(eye1_centerX, eye_centerY, eye_radius, WHITE);
  display.drawCircle(eye2_centerX, eye_centerY, eye_radius, WHITE);

  // Hareket eden iç gözbebekleri
  display.fillCircle(eye1_centerX + offsetX, eye_centerY + offsetY, pupil_radius, WHITE);
  display.fillCircle(eye2_centerX + offsetX, eye_centerY + offsetY, pupil_radius, WHITE);

  display.display(); 
  delay(10);        
}
