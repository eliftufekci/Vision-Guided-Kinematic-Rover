// DRV8835 Gerçek Pin Haritası
#define STBY_PIN 3   // Sürücüyü uyandıran pin (V4.0 için kritik)
#define RIGHT_PWM 5
#define LEFT_PWM 6
#define RIGHT_DIR 8
#define LEFT_DIR 7

void setup() {
  Serial.begin(9600);
  
  pinMode(STBY_PIN, OUTPUT);
  pinMode(RIGHT_PWM, OUTPUT);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(RIGHT_DIR, OUTPUT);
  pinMode(LEFT_DIR, OUTPUT);

  // SÜRÜCÜYÜ UYANDIR 
  digitalWrite(STBY_PIN, HIGH); 
  Serial.println("Motor Testi Hazir: F, B, L, R, S");
}

void move(int leftSpeed, int rightSpeed) {
  // HIGH: İleri, LOW: Geri
  digitalWrite(LEFT_DIR, leftSpeed >= 0 ? HIGH : LOW); 
  analogWrite(LEFT_PWM, abs(leftSpeed));

  // SAĞ MOTOR
  digitalWrite(RIGHT_DIR, rightSpeed >= 0 ? HIGH : LOW);
  analogWrite(RIGHT_PWM, abs(rightSpeed));
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();

    // Veri gelirse Pin 13'teki LED'i 100ms yak (Görsel Debug)
    digitalWrite(13, HIGH);
    delay(100);
    digitalWrite(13, LOW);
    
    switch(cmd) {
      case 'F': // Forward
        move(150, 150);
        Serial.println("Ileri");
        break;
      
      case 'B': // Backward
        move(-150, -150);
        Serial.println("Geri");
        break;

      case 'L': // Left (Yerinde Dönüş)
        move(150, -150);
        Serial.println("Sol");
        break;

      case 'R': // Right (Yerinde Dönüş)
        move(-150, 150);
        Serial.println("Sag");
        break;

      case 'S': // Stop
        move(0, 0);
        Serial.println("Dur");
        break;
    }
  }
}