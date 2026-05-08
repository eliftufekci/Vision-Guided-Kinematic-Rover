#define STBY_PIN 3   // Wakes up the motor driver when HIGH, puts it to sleep when LOW
#define RIGHT_PWM 5  // Controls the speed of the right motor (0-255)
#define LEFT_PWM 6   // Controls the speed of the left motor (0-255)
#define RIGHT_DIR 8  // Controls the direction of the right motor
#define LEFT_DIR 7   // Controls the direction of the left motor

void setup() {
  Serial.begin(9600);  // Serial connection between PC and ESP32
  
  pinMode(STBY_PIN, OUTPUT);
  pinMode(RIGHT_PWM, OUTPUT);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(RIGHT_DIR, OUTPUT);
  pinMode(LEFT_DIR, OUTPUT);

  digitalWrite(STBY_PIN, HIGH);  // Wake up the motor driver
  Serial.println("Motor Ready: F, B, L, R, S");
}

void move(int leftSpeed, int rightSpeed) {
  // HIGH: Forward, LOW: Backward
  digitalWrite(LEFT_DIR, leftSpeed >= 0 ? HIGH : LOW); 
  analogWrite(LEFT_PWM, abs(leftSpeed));

  digitalWrite(RIGHT_DIR, rightSpeed >= 0 ? HIGH : LOW);
  analogWrite(RIGHT_PWM, abs(rightSpeed));
}

void loop() {
  if (Serial.available()) {    // Check if there's incoming data from the ESP32 Serial
    char cmd = Serial.read();  // Read the command character

    digitalWrite(13, HIGH); // Debug LED ON when command is received
    delay(100);
    digitalWrite(13, LOW);
    
    switch(cmd) {
      case 'F': // Forward
        move(150, 150);
        Serial.println("Forward");
        break;
      
      case 'B': // Backward
        move(-150, -150);
        Serial.println("Backward");
        break;

      case 'L': // Left (Yerinde Dönüş)
        move(150, -150);
        Serial.println("Left");
        break;

      case 'R': // Right (Yerinde Dönüş)
        move(-150, 150);
        Serial.println("Right");
        break;

      case 'S': // Stop
        move(0, 0);
        Serial.println("Stop");
        break;
    }
  }
}