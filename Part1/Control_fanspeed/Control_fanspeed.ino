#include <DHT.h>

// =========== Definitions =========
#define DHTPIN D8
#define DHTTYPE DHT11
const int Speed5 = D0;
const int Speed4 = D1;
const int Speed3 = D2;
const int Speed2 = D3;
const int Speed1 = D4;

DHT dht(DHTPIN, DHTTYPE);

// ---------------------------------

int getFanSpeed(float temperature, float humidity) {
  static int currentSpeed = 0;  // remembers last fan speed
  int targetSpeed = currentSpeed;

  // Temperature thresholds for each step
  const int tempLow[] = { 0, 22, 26, 30, 33, 36 };
  const int tempHigh[] = { 24, 28, 32, 35, 38, 100 };

  // Humidity adjustment thresholds
  const int HUM_DOWN[] = { 0, 55, 55, 55, 70, 70 };
  const int HUM_UP[] = { 0, 60, 60, 60, 75, 75 };

  // ---- Step decision based on previous speed ----
  if (temperature > tempHigh[currentSpeed]) targetSpeed++;
  else if (temperature < tempLow[currentSpeed]) targetSpeed--;

  if (targetSpeed > 5) targetSpeed = 5;
  if (targetSpeed < 0) targetSpeed = 0;

  // ---------- Humidity adjustment  ----------
  if (targetSpeed == currentSpeed) {
    if (humidity > HUM_UP[targetSpeed]) targetSpeed++;
    else if (humidity < HUM_DOWN[targetSpeed]) targetSpeed--;
  }
  // Clamp 0–5
  if (targetSpeed > 5) targetSpeed = 5;
  if (targetSpeed < 0) targetSpeed = 0;

  currentSpeed = targetSpeed;
  return currentSpeed;
}

/// @brief Runs once when powered 
void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(Speed1, OUTPUT);
  pinMode(Speed2, OUTPUT);
  pinMode(Speed3, OUTPUT);
  pinMode(Speed4, OUTPUT);
  pinMode(Speed5, OUTPUT);
}

void loop() {
  delay(3000);  // allowing DHT11 latency
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();
  int speed = getFanSpeed(temp, humidity);
  switch (speed) {
    case 0:
      digitalWrite(Speed1, LOW);
      digitalWrite(Speed2, LOW);
      digitalWrite(Speed3, LOW);
      digitalWrite(Speed4, LOW);
      digitalWrite(Speed5, LOW);
      break;
    case 1:
      digitalWrite(Speed1, HIGH);
      digitalWrite(Speed2, LOW);
      digitalWrite(Speed3, LOW);
      digitalWrite(Speed4, LOW);
      digitalWrite(Speed5, LOW);
      break;
    case 2:
      digitalWrite(Speed1, LOW);
      digitalWrite(Speed2, HIGH);
      digitalWrite(Speed3, LOW);
      digitalWrite(Speed4, LOW);
      digitalWrite(Speed5, LOW);
      break;
    case 3:
      digitalWrite(Speed1, LOW);
      digitalWrite(Speed2, LOW);
      digitalWrite(Speed3, HIGH);
      digitalWrite(Speed4, LOW);
      digitalWrite(Speed5, LOW);
      break;
    case 4:
      digitalWrite(Speed1, LOW);
      digitalWrite(Speed2, LOW);
      digitalWrite(Speed3, LOW);
      digitalWrite(Speed4, HIGH);
      digitalWrite(Speed5, LOW);
      break;
    case 5:
      digitalWrite(Speed1, LOW);
      digitalWrite(Speed2, LOW);
      digitalWrite(Speed3, LOW);
      digitalWrite(Speed4, LOW);
      digitalWrite(Speed5, HIGH);
      break;
  }
}
