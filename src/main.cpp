#include <Arduino.h>
#include "Program.h"

Program program;

void setup() {
  Serial.begin(115200);
  program.setup();
}

void loop() {
  program.tick();
}
