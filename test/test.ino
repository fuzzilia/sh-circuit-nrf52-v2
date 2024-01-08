#include <Wire.h>

void setup() {
  // put your setup code here, to run once:
  // pinMode(PC2, OUTPUT);
  Serial.begin(9600);
  Wire.begin();
}

byte data[12] = {0x00};
void loop() {
  Wire.requestFrom(0x19, 12);
  // for (int i = 0; i < 12; ++i) {
  //   data[i] = Wire.read();
  //   Serial.println(data[i]);
  // }
  while (Wire.available()) {
    byte val = Wire.read();
    Serial.println(val);
  }
  Serial.print("ここまで\n");
  // put your main code here, to run repeatedly:
  // val = analogRead(PA2);
  // digitalWrite(PC2, val > 800 ? LOW : HIGH);
  delay(3000);
}
