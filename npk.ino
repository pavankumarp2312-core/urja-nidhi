#include <HardwareSerial.h>

#define RX_PIN 16
#define TX_PIN 17
#define RE_DE 5

HardwareSerial RS485Serial(2);

// ✅ Correct commands (your original sensor format)
const uint8_t nitro[] = {0x01, 0x03, 0x00, 0x1E, 0x00, 0x01, 0xE4, 0x0C};
const uint8_t phos[]  = {0x01, 0x03, 0x00, 0x1F, 0x00, 0x01, 0xB5, 0xCC};
const uint8_t pota[]  = {0x01, 0x03, 0x00, 0x20, 0x00, 0x01, 0x85, 0xC0};

byte response[7];

void setup() {
  Serial.begin(115200);

  // ⚠️ IMPORTANT: your sensor likely 4800 baud
  RS485Serial.begin(4800, SERIAL_8N1, RX_PIN, TX_PIN);

  pinMode(RE_DE, OUTPUT);
  digitalWrite(RE_DE, LOW);

  Serial.println("NPK Sensor Ready...");
}

int readSensor(const uint8_t* cmd) {

  while (RS485Serial.available()) RS485Serial.read();

  digitalWrite(RE_DE, HIGH);
  delay(10);

  RS485Serial.write(cmd, 8);
  RS485Serial.flush();

  digitalWrite(RE_DE, LOW);
  delay(150);

  int i = 0;
  unsigned long start = millis();

  while (i < 7 && (millis() - start) < 1000) {
    if (RS485Serial.available()) {
      response[i++] = RS485Serial.read();
    }
  }

  if (i == 7) {
    int value = (response[3] << 8) | response[4];
    return value;
  }

  return -1;
}

void loop() {

  int N = readSensor(nitro);
  delay(300);

  int P = readSensor(phos);
  delay(300);

  int K = readSensor(pota);
  delay(300);

  Serial.print("N: "); Serial.print(N);
  Serial.print("  P: "); Serial.print(P);
  Serial.print("  K: "); Serial.println(K);

  delay(2000);
}