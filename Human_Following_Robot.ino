// ====================== CONFIG (change these if needed) ======================
#define IR_THRESHOLD_CM 35   // IR sensors react only if ultrasonic distance <= this (cm)
#define FOLLOW_MIN_CM 35     // min distance (inclusive) to consider "follow forward"
#define FOLLOW_MAX_CM 45     // max distance (exclusive) to consider "follow forward"
#define ECHO_TIMEOUT_US 30000 // timeout for pulseIn (30 ms ~ max ~5 m)
// ===========================================================================

// L293D Motor Driver Pins (Your wiring table)
#define IN1 D7   // Motor A Left
#define IN2 D8
#define IN3 D5   // Motor B Right
#define IN4 D6

// Ultrasonic Sensor Pins
#define TRIG D3
#define ECHO D4   // MUST use voltage divider if MCU is 3.3V

// IR Sensor Pins
#define IR_LEFT D1
#define IR_RIGHT D2

void setup() {
  Serial.begin(9600);

  // Motor Pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Ultrasonic Pins
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // IR Sensor Pins
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  stopMotors();
  Serial.println("Robot Ready...");
}

// ===================== MOTOR FUNCTIONS ======================
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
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

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ======================= ULTRASONIC ==========================
long getDistance() {
  // Send trigger pulse
  digitalWrite(TRIG, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Wait for echo with timeout to avoid blocking forever
  long duration = pulseIn(ECHO, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    // no echo received within timeout; return sentinel
    return 999;
  }

  // convert to cm (speed of sound ~0.034 cm/us)
  long distance = duration * 0.034 / 2;
  return distance; // distance in cm
}

// ============================ LOOP ===========================
void loop() {
  // Read IR sensors (active low: 0 = object detected)
  int leftIR = digitalRead(IR_LEFT);
  int rightIR = digitalRead(IR_RIGHT);

  // Read Ultrasonic sensor
  long dist = getDistance();

  // Debug prints
  Serial.print("LIR:"); Serial.print(leftIR);
  Serial.print(" RIR:"); Serial.print(rightIR);
  Serial.print(" Distance: ");

  if (dist == 999) {
    Serial.print("no-echo");
  } else {
    Serial.print(dist);
    Serial.print(" cm");
  }
  Serial.println();

  // ----------------- IR SAFETY + DISTANCE GATED REACTIONS -----------------
  // IR reactions are only considered if ultrasonic distance <= IR_THRESHOLD_CM
  // IR logic priority: BOTH -> STOP, then LEFT->turnRight, RIGHT->turnLeft

  if (leftIR == 0 && rightIR == 0 && dist <= IR_THRESHOLD_CM) {
    Serial.println("Both IR triggered & dist <= 15cm -> STOP");
    stopMotors();
    delay(300);
    return;
  }

  if (leftIR == 0 && dist <= IR_THRESHOLD_CM) {
    Serial.println("Left IR triggered & dist <= 15cm -> TURN RIGHT");
    turnRight();
    delay(200);
    return;
  }

  if (rightIR == 0 && dist <= IR_THRESHOLD_CM) {
    Serial.println("Right IR triggered & dist <= 15cm -> TURN LEFT");
    turnLeft();
    delay(200);
    return;
  }

  // If IR triggered but dist > IR_THRESHOLD_CM, IR is ignored and we fall through.

  // ---------------------- ULTRASONIC FOLLOW LOGIC -------------------------
  // Behavior:
  // - dist == 999 (no echo) -> stop for safety
  // - dist < FOLLOW_MIN_CM -> STOP (too close)
  // - FOLLOW_MIN_CM <= dist < FOLLOW_MAX_CM -> FORWARD (ideal follow band)
  // - dist >= FOLLOW_MAX_CM -> FORWARD (human far; approach)

  if (dist == 999) {
    Serial.println("No echo - stopping for safety");
    stopMotors();
  }
  else if (dist < FOLLOW_MIN_CM) {
    Serial.println("Too close (<15cm) - STOP");
    stopMotors();
  }
  else if (dist >= FOLLOW_MIN_CM && dist < FOLLOW_MAX_CM) {
    Serial.println("Within follow band (>=35cm and <45cm) - FORWARD");
    forward();
  }
  else { // dist >= FOLLOW_MAX_CM
    Serial.println("Object far (>=45cm) - FORWARD to approach");
    forward();
  }

  delay(50);
}