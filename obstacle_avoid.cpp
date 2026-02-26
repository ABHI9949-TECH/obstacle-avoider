// -------- IR Sensor Pins --------
int irFront = 9;  // connect IR sensor output to pin 9

// -------- L293D Pins --------
int IN1 = 5;
int IN2 = 6;
int IN3 = 7;
int IN4 = 8;
int ENA = 3;
int ENB = 11;

void setup() {

  Serial.begin(9600);

  pinMode(irFront, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  analogWrite(ENA, 200);
  analogWrite(ENB, 200);

  moveForward();
  Serial.println("Moving Forward");
}

void loop() {

  bool obstacleFront = digitalRead(irFront) == HIGH; // HIGH = obstacle

  Serial.print("Front Obstacle: ");
  Serial.println(obstacleFront ? "YES" : "NO");

  // -------- If obstacle in front --------
  if (obstacleFront) {

    Serial.println("Object Detected in Front");

    stopVehicle();
    Serial.println("Stopped Vehicle");
    delay(2000);

    // Re-check before turning
    obstacleFront = digitalRead(irFront) == HIGH;

    if (!obstacleFront) {
      Serial.println("Path Cleared - Moving Forward");
      moveForward();
      return;
    }

    // -------- Try LEFT --------
    Serial.println("Turning LEFT");
    turnLeft();
    delay(1500);

    stopVehicle();
    delay(500);

    obstacleFront = digitalRead(irFront) == HIGH;

    if (!obstacleFront) {
      Serial.println("Left Side Clear - Moving Forward");
      moveForward();
      return;
    }

    // -------- Try RIGHT --------
    Serial.println("OBSTACLE DETECTED ON LEFT SIDE");
    Serial.println("Turning RIGHT");
    turnRight();
    delay(3000);  // compensate previous left turn

    stopVehicle();
    delay(500);

    obstacleFront = digitalRead(irFront) == HIGH;

    if (!obstacleFront) {
      Serial.println("Right Side Clear - Moving Forward");
      moveForward();
    }
    else {
      Serial.println("All Ways Blocked - Waiting...");
      stopVehicle();
      delay(2000);
      // Loop will check again automatically
    }
  }
  else {
    Serial.println("MOVING FORWARD");
    moveForward();   // Normal forward
  }

  delay(500);
}

// -------- Motor Functions --------
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopVehicle() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}