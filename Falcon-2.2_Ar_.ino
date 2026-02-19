const int trigPin = 10;
const int echoPin = 9;
long duration;
int distance;
bool obstacleHandled = false;

void setup() {
  Serial.begin(9600);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.println(distance);

  // 🔴 Emergency obstacle stop + reverse 0.1 second
  if (distance < 30)
  {
    digitalWrite(12, HIGH); // ✅ buzzer ON only for obstacle

    if (!obstacleHandled)
    {
      obstacleHandled = true;

      // reverse for 100 milliseconds
      digitalWrite(3, LOW);
      digitalWrite(4, HIGH);
      digitalWrite(6, LOW);
      digitalWrite(7, HIGH);
      delay(100);

      // then STOP
      digitalWrite(3, LOW);
      digitalWrite(4, LOW);
      digitalWrite(6, LOW);
      digitalWrite(7, LOW);
    }

    // ✅ only reverse gesture allowed when obstacle is there
    if (Serial.available())
    {
      char c = Serial.read();
      if (c == '4')
      {
        digitalWrite(3, LOW);
        digitalWrite(4, HIGH);
        digitalWrite(6, LOW);
        digitalWrite(7, HIGH);
        digitalWrite(12, HIGH); // buzzer ON during reverse
      }
      // all other gestures blocked - car stays stopped
    }
    return;
  }

  // ✅ obstacle cleared
  obstacleHandled = false;
  digitalWrite(12, LOW); // ✅ buzzer OFF when no obstacle

  if (Serial.available()) {
    char c = Serial.read();

    if (distance >= 30 && c == '0')
    {
      digitalWrite(3, LOW);
      digitalWrite(4, LOW);
      digitalWrite(6, LOW);
      digitalWrite(7, LOW);
      digitalWrite(12, LOW);
    }

    if (distance >= 30 && c == '1')
    {
      digitalWrite(3, HIGH);
      digitalWrite(4, LOW);
      digitalWrite(6, HIGH);
      digitalWrite(7, LOW);
      digitalWrite(12, LOW);
    }

    if (distance >= 30 && c == '2')
    {
      digitalWrite(3, HIGH);
      digitalWrite(4, LOW);
      digitalWrite(6, LOW);
      digitalWrite(7, HIGH);
      digitalWrite(12, LOW);
    }

    if (distance >= 30 && c == '3')
    {
      digitalWrite(3, LOW);
      digitalWrite(4, HIGH);
      digitalWrite(6, HIGH);
      digitalWrite(7, LOW);
      digitalWrite(12, LOW);
    }

    if (c == '4')
    {
      digitalWrite(3, LOW);
      digitalWrite(4, HIGH);
      digitalWrite(6, LOW);
      digitalWrite(7, HIGH);
      digitalWrite(12, HIGH); // buzzer ON during reverse gesture
    }

    if (distance >= 30 && c == '5')
    {
      digitalWrite(3, LOW);
      digitalWrite(4, LOW);
      digitalWrite(6, LOW);
      digitalWrite(7, LOW);
      digitalWrite(12, LOW);
    }
  }
}
