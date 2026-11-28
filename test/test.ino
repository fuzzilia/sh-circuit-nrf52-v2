#include <Wire.h>

// Register layout from program/main.c:
// [0] = 0x0F, [1..7] = SW1..SW7 (1: pressed, 0: released),
// [8..9] = horizontal, [10..11] = vertical (high byte first).
constexpr uint8_t kAddress = 0x19;
constexpr uint8_t kPacketSize = 12;
constexpr unsigned long kPollIntervalMs = 50;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(100000);

  // Allow time to open the USB serial monitor, without waiting forever.
  const unsigned long startedAt = millis();
  while (!Serial && millis() - startedAt < 3000) {
    delay(10);
  }
  Serial.println("Input test: SW1..SW7 ON=pressed OFF=released; X/Y=raw ADC");
}

bool readInputs(uint8_t *data) {
  // The current CH32 firmware starts each read at offset 0.
  const size_t received = Wire.requestFrom(kAddress, kPacketSize);
  if (received != kPacketSize || Wire.available() != kPacketSize) {
    Serial.print("I2C ERROR: address 0x19, received ");
    Serial.print(received);
    Serial.println("/12 bytes. Check power, GND, SDA/SCL and CH32 firmware.");
    while (Wire.available()) {
      Wire.read();
    }
    return false;
  }

  for (uint8_t i = 0; i < kPacketSize; ++i) {
    const int value = Wire.read();
    if (value < 0) {
      Serial.println("I2C ERROR: receive buffer empty; sample discarded.");
      return false;
    }
    data[i] = static_cast<uint8_t>(value);
  }

  if (data[0] != 0x0F) {
    Serial.print("I2C ERROR: expected header 0x0F, got 0x");
    Serial.println(data[0], HEX);
    return false;
  }
  for (uint8_t i = 1; i <= 7; ++i) {
    if (data[i] > 1) {
      Serial.println("I2C ERROR: invalid button data; sample discarded.");
      return false;
    }
  }
  return true;
}

void loop() {
  uint8_t data[kPacketSize];
  if (!readInputs(data)) {
    delay(500);
    return;
  }

  // Reassemble each pair of bytes before displaying the stick position.
  const uint16_t stickX = (static_cast<uint16_t>(data[8]) << 8) | data[9];
  const uint16_t stickY = (static_cast<uint16_t>(data[10]) << 8) | data[11];

  for (uint8_t i = 1; i <= 7; ++i) {
    Serial.print("SW");
    Serial.print(i);
    Serial.print('=');
    Serial.print(data[i] == 1 ? "ON" : "OFF");
    Serial.print(' ');
  }
  Serial.print("| X=");
  Serial.print(stickX);
  Serial.print(" Y=");
  Serial.println(stickY);
  delay(kPollIntervalMs);
}
