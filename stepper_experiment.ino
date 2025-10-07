#include <Stepper.h>

// 28BYJ-48 stepper motor has approximately 2048 steps per revolution
#define STEPS_PER_REV 2048
#define STEPS_PER_DEG (STEPS_PER_REV / 360.0)

// Connect IN1–IN4 to pins 8, 9, 10, 11
Stepper stepper(STEPS_PER_REV, 8, 10, 9, 11);

void setup() {
  Serial.begin(9600);
  stepper.setSpeed(10); // RPM
  Serial.println("Enter degrees to rotate (positive = CW, negative = CCW):");
}

void loop() {
  // Check if user entered a value
  if (Serial.available() > 0) {
    int degrees = Serial.parseInt();  // read integer input from Serial Monitor

    if (degrees != 0) {
      long stepsToMove = degrees * STEPS_PER_DEG;
      Serial.print("Rotating ");
      Serial.print(degrees);
      Serial.println(" degrees...");

      // perform rotation
      stepper.step(stepsToMove);

      Serial.println("Rotation complete.");
      Serial.println("Enter next angle:");
    }

    // clear any leftover data in Serial buffer
    while (Serial.available() > 0) {
      Serial.read();
    }
  }
}
