volatile boolean touched = 0, next = 0, reset = 0, prev = 0;
byte top = 6, bottom = 0, seqLength = 6, degree = 68; //68
float factor = 0.5;

void seqmode() {

  if (intoSeqMode == 0) {
    Serial.println("intoSeqMode");

    attachInterrupt(digitalPinToInterrupt(0), nextStep, RISING); //2
    attachInterrupt(digitalPinToInterrupt(1), resetStep, RISING); //lambda
    attachInterrupt(digitalPinToInterrupt(7), readTouchInputs, FALLING);

    writeSeqLED();
    
    intoSeqMode = 1;
  }

  if (touched) {
    touched = 0;
    getTouchDataSeqMode();
  }

  if (true) {
    if (next) {
      next = 0;
      top = (top + 1) % seqLength + 6;
    }
    if (reset) {
      reset = 0;
      top = 6;
    }
    if (prev == 0 && inGate == 0) {
      prev = 1;
    }
    if (prev == 1 && inGate == 1) {
      prev = 0;
      top = (top - 1) % 6 + 6;
    }

//    gate = 1;
//    gateMillis = currentMillis;

    writeSeqLED();
  }

  dac0.setVoltage(potValue[top % 6] * factor, false);
  dac3.setVoltage(potValue[top % 6] * factor, false);
}

void readTouchInputs() {
  touched = 1;
}

void nextStep() {
  next = 1;
}

void resetStep() {
  reset = 1;
}

void getTouchDataSeqMode() {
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

        padNumber = padnumbermap[i];

        if (padNumber > 5) {
          top = padNumber;
        } else {
          bottom = padNumber;
          dac1.setVoltage(padNumber * degree, false);
          dac4.setVoltage(padNumber * degree, false);
        }
        dac2.setVoltage(padNumber * degree, false);
        dac5.setVoltage(padNumber * degree, false);

        writeSeqLED();
      }
      touchStates[i] = 1;
    }
    else {
      if (touchStates[i] == 1) {
        //pin i is no longer being touched
      }
      touchStates[i] = 0;
    }
  }
}

void writeSeqLED() {
  for (int i = 0; i < 6; i++) {
    if (i == top % 6) {
      analogWrite(pwmpin[i], 255);
//    } else if (i == bottom) {
//      analogWrite(pwmpin[i], 7);
    } else {
      analogWrite(pwmpin[i], 0);
    }
  }
}
