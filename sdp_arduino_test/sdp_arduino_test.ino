/*
#include <SoftwareSerial.h>

// Arduino Uno:
// D2 = SoftwareSerial RX, unused
// D3 = SoftwareSerial TX -> resistor divider -> STM32 PB11
SoftwareSerial stm(2, 3);

const uint8_t pwmValues[] = {100};
const size_t pwmCount = sizeof(pwmValues) / sizeof(pwmValues[0]);

// 16-byte packet:
// [0..1]   Header
// [2..4]   Motor enable commands
// [5..7]   Motor PWM commands
// [8..13]  Six servo commands
// [14]     PA12 GPIO command
// [15]     Checksum
uint8_t packet[16] = {
  0xAA, 0x55,

  1, 1, 1,       // Brake, steering, accelerator EN HIGH

  100, 100, 100, // Motor PWM neutral

  0, 0, 0, 0, 0, 0, // Six valid servo commands

  1,             // PA12 GPIO HIGH

  0              // Checksum
};

void updateChecksum() {
  uint16_t sum = 0;

  // Sum bytes 2 through 14.
  for (uint8_t i = 2; i <= 14; i++) {
    sum += packet[i];
  }

  packet[15] = (uint8_t)(sum & 0xFF);
}

void sendPacket() {
  updateChecksum();
  stm.write(packet, sizeof(packet));
}

void setup() {
  Serial.begin(115200);

  // STM32 USART3 must also be set to 9600 baud.
  stm.begin(9600);

  Serial.println("STM32 full output test");
  Serial.println("All motor EN outputs HIGH");
  Serial.println("PA12 GPIO HIGH");
  Serial.println("Servo 6 PWM active on PA3");
}

void loop() {
  for (size_t i = 0; i < pwmCount; i++) {
    uint8_t pwm = pwmValues[i];

    // Motor enable outputs HIGH.
    packet[2] = 1; // Brake EN
    packet[3] = 1; // Steering EN
    packet[4] = 1; // Accelerator EN

    // Motor PWM neutral.
    packet[5] = pwm; // Brake
    packet[6] = pwm; // Steering
    packet[7] = pwm; // Accelerator

    // Six valid servo commands.
    // Servo 6 is packet[13] and outputs PWM on PA3.
    packet[8]  = 0;
    packet[9]  = 0;
    packet[10] = 0;
    packet[11] = 0;
    packet[12] = 0;
    packet[13] = 0;

    // PA12 GPIO HIGH.
    packet[14] = 1;

    Serial.println("Sending: EN HIGH, PA12 HIGH, servo PWM active");

    unsigned long startTime = millis();

    while (millis() - startTime < 2000) {
      sendPacket();
      delay(40);
    }
  }
}
*/