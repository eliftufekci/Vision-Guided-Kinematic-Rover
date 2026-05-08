// ESP32 Dev Module
// PSRAM Enabled
// Partition Scheme: Huge APP

#include <WiFi.h>
#include <WiFiUdp.h>
#include "esp_camera.h"
#include "esp_http_server.h"

const char* ssid = "Elegoo-Robot-CV";
const char* password = "elegoo-password";
WiFiUDP udp;                   // UDP object
unsigned int localPort = 8888; // UDP port

// Arduino ile iletişim için Serial2 pinleri (Elegoo V4.0 orijinal)
#define RXD2 33 // RX pin
#define TXD2 4  // TX pin

#define PWDN_GPIO_NUM     -1   // Power Down pin, -1 kullanılmıyor demek
#define RESET_GPIO_NUM    15   // Reset pin
#define XCLK_GPIO_NUM     27   // Clock signal pin
#define SIOD_GPIO_NUM     22    
#define SIOC_GPIO_NUM     23   

#define Y9_GPIO_NUM       19   // Camera data pins Y9-Y2
#define Y8_GPIO_NUM       36   
#define Y7_GPIO_NUM       18
#define Y6_GPIO_NUM       39
#define Y5_GPIO_NUM        5
#define Y4_GPIO_NUM       34
#define Y3_GPIO_NUM       35
#define Y2_GPIO_NUM       32   
#define VSYNC_GPIO_NUM    25   // Tells when a new frame starts
#define HREF_GPIO_NUM     26   // Tells when a new line starts
#define PCLK_GPIO_NUM     21   // Tells when a new pixel is read

httpd_handle_t stream_httpd = NULL;   // Web server handle for streaming

// MJPEG stream handler
esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t *fb = NULL;  // frame buffer
  esp_err_t res = ESP_OK;
  char part_buf[64];

  res = httpd_resp_set_type(req, "multipart/x-mixed-replace;boundary=frame");  // MJPEG stream
  if (res != ESP_OK) return res;

  while (true) {
    fb = esp_camera_fb_get();  // Receive a frame from the camera
    if (!fb) { res = ESP_FAIL; break; }

    size_t hlen = snprintf(part_buf, sizeof(part_buf),
      "--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", fb->len);

    res = httpd_resp_send_chunk(req, part_buf, hlen);
    if (res == ESP_OK)
      res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);
    if (res == ESP_OK)
      res = httpd_resp_send_chunk(req, "\r\n", 2);

    esp_camera_fb_return(fb); // clear RAM
    if (res != ESP_OK) break;
  }
  return res;
}

void startStreamServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 81;  // server port for streaming
  // http://192.168.4.1:81/stream

  httpd_uri_t stream_uri = {
    .uri       = "/stream",
    .method    = HTTP_GET,
    .handler   = stream_handler,
    .user_ctx  = NULL
  };

  if (httpd_start(&stream_httpd, &config) == ESP_OK)
    httpd_register_uri_handler(stream_httpd, &stream_uri);
}

void setup() {
  Serial.begin(9600);  // For PC Debugging
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);  // For Arduino Communication (RX, TX)

  delay(1000);

  camera_config_t config;                   // Camera configuration object
  config.ledc_channel = LEDC_CHANNEL_0;     // Clock channel for camera XCLK
  config.ledc_timer   = LEDC_TIMER_0;        
  config.pin_d0 = Y2_GPIO_NUM;              // Camera data pins, Example: Camera D0 -> ESP32 Y2
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk  = XCLK_GPIO_NUM;
  config.pin_pclk  = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href  = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn  = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;           // Clock frequency for camera XCLK
  config.pixel_format = PIXFORMAT_JPEG;     // Output format for camera frames
  config.frame_size   = FRAMESIZE_QVGA;     // Frame size (320x240)
  config.jpeg_quality = 12;
  config.fb_count     = 1;                  // Number of frame buffers (1 is enough for streaming)
  config.fb_location  = CAMERA_FB_IN_PSRAM; // Store frame buffers in PSRAM


  esp_err_t err = esp_camera_init(&config); // Start camera 
  if (err != ESP_OK) {
    Serial.printf("Camera Error: 0x%x\n", err);
  } else {
    Serial.println("Camera OK");
  }

  WiFi.softAP(ssid, password);  // Start WiFi Access Point, PC will connect to this network
  udp.begin(localPort);

  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  startStreamServer();          // Start the Camera Stream Server
  Serial.println("Stream: http://192.168.4.1:81/stream");
}

void loop() {
  int packetSize = udp.parsePacket();       // Check for incoming UDP packets
  if (packetSize) {
    char packetBuffer[255];
    int len = udp.read(packetBuffer, 255);  // Read the packet into buffer
    if (len > 0) {
      packetBuffer[len] = 0;
      Serial2.print(packetBuffer[0]);
      Serial.print("Gonderildi: ");
      Serial.println(packetBuffer[0]);
    }
  }
}