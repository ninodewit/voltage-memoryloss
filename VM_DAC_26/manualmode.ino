volatile boolean triggerTwo, triggerLambda, triggerOne, padPressure;
boolean padStates[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

void manualmode() {
  if (intoManualMode == 0) {
    Serial.println("intoManualMode");

    attachInterrupt(digitalPinToInterrupt(0), toggleTwo, RISING); //2
    attachInterrupt(digitalPinToInterrupt(1), toggleLambda, RISING); //lambda
    attachInterrupt(digitalPinToInterrupt(7), readPadPressure, FALLING);

    intoManualMode = 1;
  }

  if (triggerTwo) {
    triggerTwo = 0;
    padStates[10] = 1 - padStates[10];
  }
  if (triggerLambda) {
    triggerLambda = 0;
    padStates[9] = 1 - padStates[9];
  }
  if (triggerOne == 0 && inGate == 0) {
    triggerOne = 1;
  }
  if (triggerOne == 1 && inGate == 1) {
    triggerOne = 0;
    padStates[8] = 1 - padStates[8];
  }

  if (padPressure) {
    padPressure = 0;
    getTouchDataManualMode();
  }

  for (int i = 0; i < 6; i++) {
    int voltage = (padStates[i] != padStates[i + 6]) * potValue[i];
    switch(i) {
      case 0: dac0.setVoltage(voltage, false); break;
      case 1: dac1.setVoltage(voltage, false); break;
      case 2: dac2.setVoltage(voltage, false); break;
      case 3: dac3.setVoltage(voltage, false); break;
      case 4: dac4.setVoltage(voltage, false); break;
      case 5: dac5.setVoltage(voltage, false); break;
    }
    analogWrite(pwmpin[i], voltage * 0.06); //255
  }
}

void toggleTwo() {
  triggerTwo = 1;
}

void toggleLambda() {
  triggerLambda = 1;
}

void readPadPressure() {
  padPressure = 1;
}

void getTouchDataManualMode() {
  //read the touch state from the MPR121
  Wire.requestFrom(0x5A, 2);

  byte LSB = Wire.read();
  byte MSB = Wire.read();

  uint16_t touched = ((MSB << 8) | LSB); //16bits that make up the touch states

  for (int i = 0; i < 12; i++) { // Check what electrodes were pressed

    if (touched & (1 << i)) {
      if (touchStates[i] == 0) {
        //pin i was just touched
        digitalWrite(gatepin, 1);
        gate = 1;
        gateMillis = currentMillis;

        byte padNumber = padnumbermap[i];
        if (padNumber > 5) {
          padStates[padNumber] = 1 - padStates[padNumber];
        } else {
          padStates[padNumber] = 1;
        }
      }
      touchStates[i] = 1;
    } else {
      if (touchStates[i] == 1) {
        //pin i is no longer being touched
        byte padNumber = padnumbermap[i];
        if (padNumber < 6) {
          padStates[padNumber] = 0;
        }
      }
      touchStates[i] = 0;
    }

  }
  
}
