/*
  _    __      ____                      __  ___
  | |  / /___  / / /_____ _____ ____     /  |/  /__  ____ ___  ____  _______  __
  | | / / __ \/ / __/ __ `/ __ `/ _ \   / /|_/ / _ \/ __ `__ \/ __ \/ ___/ / / /
  | |/ / /_/ / / /_/ /_/ / /_/ /  __/  / /  / /  __/ / / / / / /_/ / /  / /_/ /
  |___/\____/_/\__/\__,_/\__, /\___/  /_/  /_/\___/_/ /_/ /_/\____/0_/   \__, /
                      /____/                                         /____/
   __  ___              ____    _ __  ___         _
  /  |/  /__ ___  ___ _/ __ \  (_)  |/  /_ _____ (_)___
  / /|_/ / -_) _ \/ _ `/ /_/ / / / /|_/ / // (_-</ / __/
  /_/  /_/\__/_//_/\_, /\___\_\/_/_/  /_/\_,_/___/_/\__/
                /___/
*/
#include "mpr121.h"
#include "Adafruit_MCP4725.h"
#include <Wire.h>
#include <EEPROM.h>
#define DEBOUNCE_TIME 50

Adafruit_MCP4725 dac0;
Adafruit_MCP4725 dac1;
Adafruit_MCP4725 dac2;
Adafruit_MCP4725 dac3;
Adafruit_MCP4725 dac4;
Adafruit_MCP4725 dac5;

const byte gatepin = 16, inPin = 17, switchpin = 15;
const byte buttonpin[4] = {
  12, 8, 4, 14
};
const int potPin[6] = {
  A0, A1, A2, A3, A4, A5
};
const byte pwmpin[6] = {
  13, 11, 10, 9, 6, 5
};
const byte padnumbermap[12] = {
//  0, 6, 1, 7, 2, 8, 3, 9, 4, 10, 5, 11
  6, 0, 7, 1, 8, 2, 9, 3, 10, 4, 11, 5
};

// sensor values
boolean buttonstate[4], switchstate = 0, touchStates[12], inputGate = 0;
int potValue[6];

// values for output operations
int midValue[6], sampledValue[6], outValue[6];

// memory operation
int tempMem[504];
int addr[6] = {
  0, 1, 2, 3, 4, 5
};
byte currentPreset = 0;
byte padNumber = 0;

// mode switching / one time action toggles
boolean intoManualMode = 0, intoSeqMode = 0, gate = 0;
volatile boolean padTouched, inputOneTriggered, inputLambdaTriggered, inputTwoTriggered;

// manual mode
boolean editing = 0;

// subMode2
byte gateLenPot = 50;
int gateLen = 20;

// timing
unsigned long currentMillis = 0, prevMillis = 0, gateMillis = 0;
void setup() {
  pinMode(inPin, INPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(buttonpin[i], INPUT_PULLUP);
  }
  pinMode(switchpin, INPUT_PULLUP);
  pinMode(7, INPUT_PULLUP);
  pinMode(gatepin, OUTPUT);

  Wire.begin();
  Serial.end();
  //Serial.begin(9600);
  mpr121_setup();
  dac0.begin(0x60);
  dac1.begin(0x61);
  dac2.begin(0x62);
  dac3.begin(0x63);
  dac4.begin(0x64);
  dac5.begin(0x65);
  TWBR = 12; // 400 khz

  for (int i = 0; i < 504; i++) {
    byte lo = EEPROM.read(i * 2);
    byte hi = EEPROM.read(i * 2 + 1);
    tempMem[i] = (hi << 8) | lo;
  }

  for (int i = 0; i < 6; i++) {
    addr[i] = currentPreset * 6 + i;
    midValue[i] = tempMem[addr[i]];
    outValue[i] = tempMem[addr[i]];
  }

  // write to dacs
  dac0.setVoltage(outValue[0], false);
  dac1.setVoltage(outValue[1], false);
  dac2.setVoltage(outValue[2], false);
  dac3.setVoltage(outValue[3], false);
  dac4.setVoltage(outValue[4], false);
  dac5.setVoltage(outValue[5], false);

  attachInterrupt(digitalPinToInterrupt(0), triggerInputTwo, RISING);
  attachInterrupt(digitalPinToInterrupt(1), triggerInputLambda, RISING);
  attachInterrupt(digitalPinToInterrupt(7), touchPad, FALLING);
}

void triggerInputLambda() {
  inputLambdaTriggered = 1;
}

void triggerInputTwo() {
  inputTwoTriggered = 1;
}

void touchPad() {
  padTouched = 1;
}

void loop() {
  currentMillis = millis();

  for (int i = 0; i < 4; i++) { // button state read
    buttonstate[i] = !digitalRead(buttonpin[i]);
  }
  switchstate = !digitalRead(switchpin); // switch state read

  for (int i = 0; i < 6; i++) {
    potValue[i] = analogRead(potPin[i]) << 2;
  }
  inputGate = digitalRead(inPin); // read value from gate inputs

  if (true) {
    byte tmp = 0;
    for (int i = 0; i < 12; i++) {
      tmp += touchStates[i];
    }
    if (tmp == 0) {
      digitalWrite(gatepin, 0);
    }
  }
  else {
    if (gate) { // gate operation
      if (currentMillis - gateMillis > gateLen) {
        digitalWrite(gatepin, 0);
        gate = 0;
      }
    }
  }

  if (switchstate == 0) {
    intoSeqMode = 0;
    manualmode();
  }
  else {
    intoManualMode = 0;
    seqmode();
  }
}
