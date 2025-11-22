byte top = 6, bottom = 0, seqLength = 6, degree = 68;
float factor = 0.5;

void seqmode() {

  if (intoSeqMode == 0) {
    Serial.println("intoSeqMode");
    writeSeqLED();
    intoSeqMode = 1;
  }

  if (padTouched) {
    padTouched = 0;
    getTouchDataSeqMode();
  }

  if (inputTwoTriggered) {
    inputTwoTriggered = 0;
    top = (top + 1) % seqLength + 6;
  }
  if (inputLambdaTriggered) {
    inputLambdaTriggered = 0;
    top = 6;
  }
  if (inputOneTriggered == 0 && inputGate == 0) {
    inputOneTriggered = 1;
  }
  if (inputOneTriggered == 1 && inputGate == 1) {
    inputOneTriggered = 0;
    top = (top - 1) % 6 + 6;
  }

  writeSeqLED();

  dac0.setVoltage(potValue[top % 6] * factor, false);
  dac3.setVoltage(potValue[top % 6] * factor, false);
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
//     } else if (i == bottom) {
//       analogWrite(pwmpin[i], 7);
    } else {
      analogWrite(pwmpin[i], 0);
    }
  }
}
