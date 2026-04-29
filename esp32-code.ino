#include <WiFi.h>
#include <WiFiUdp.h>
#include "esp_camera.h"

const char* ssid = "Elegoo-Robot-CV";
const char* password = "elegoo-password";

WiFiUDP udp;
unsigned int localPort = 8888;

// Elegoo V4.0 (AI Thinker Pinout) - Kesinleşmiş Pinler
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

void setup() {
  Serial.begin(9600);
  delay(1000); // Sistemin oturması için kısa bir bekleme

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  
  // KRİTİK AYAR: 20MHz yerine 10MHz yaparak hatayı bypass ediyoruz
  config.xclk_freq_hz = 10000000; 
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA; 
  config.jpeg_quality = 12;
  config.fb_count = 1;

  // Kamera Başlatma
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("\nKamera hatasi (0x%x). Lutfen kabloyu kontrol et!\n", err);
    // Hata olsa bile Wi-Fi başlasın ki ağı görebilelim
  } else {
    Serial.println("\nKamera Basariyla Baslatildi!");
  }

  // Wi-Fi başlatma (Kamera hatası olsa da çalışacak şekilde dışarı aldım)
  Serial.println("Wi-Fi agi kuruluyor...");
  WiFi.softAP(ssid, password);
  udp.begin(localPort);
  
  Serial.print("Sistem Hazir! IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    char packetBuffer[255];
    int len = udp.read(packetBuffer, 255);
    if (len > 0) {
      packetBuffer[len] = 0;
      Serial.print(packetBuffer[0]); // Uno'ya komutu gönder
    }
  }
}