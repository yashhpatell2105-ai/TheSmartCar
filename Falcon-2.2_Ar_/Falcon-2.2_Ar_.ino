// 🔹 Ultrasonic Pins
const int trigPin = 10;
const int echoPin = 9;

long duration;
int distance;

// 🔹 Motor Pins (L298N)
int m1 = 3;
int m2 = 4;
int m3 = 6;
int m4 = 7;

void setup() {
  Serial.begin(9600);

  pinMode(m1, OUTPUT);
  pinMode(m2, OUTPUT);
  pinMode(m3, OUTPUT);
  pinMode(m4, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {

  // ✅ Measure distance';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // ✅ Obstacle logic
  if (distance <= 30 && distance > 0) {
    stopMotors();
    delay(300);

    // Turn right
   
  }
  else {
    forward();
  }

  delay(100);
}

// 🔹 Motor functions
void forward() {
  digitalWrite(m1, HIGH);
  digitalWrite(m2, LOW);
  digitalWrite(m4, LOW);
  digitalWrite(m3, HIGH);
}

void right() {
  digitalWrite(m1, HIGH);
  digitalWrite(m2, LOW);
  digitalWrite(m4, HIGH);
  digitalWrite(m3, LOW);
}

void stopMotors() {
  digitalWrite(m1, LOW);
  digitalWrite(m2, LOW);
  digitalWrite(m3, LOW);
  digitalWrite(m4, LOW);
}
