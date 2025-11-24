# Voltage Memoryless
Alternative firmware for the Meng Qi Voltage Memory Eurorack module. 

For original manual and firmware, see https://www.mengqimusic.com/voltage-memory

## Manual mode
6 independent momentary and latching voltage toggles between 0V and +5V (max).
- Switch: activate mode when switch is down
- Knobs: control the positive value of the voltage toggle
- Leds: indicate the positive voltage when toggle is on
- Pads: manually flip the voltage toggles
  - Upper: latching 
  - Lower: momentary
- Inputs: triggers flip the toggle for the column below 
  - 1: column 3
  - λ: column 4
  - 2: column 5
- Outputs:
  - 1-6: voltage output for each toggle column
  - Gate: high when a pad is touched

Personal use cases:
- Centralized patch control hub
- Non-destructive patching with toggled voltages
- Manual gates, triggers (i.e. envelopes, lpg's etc)
- Module specific (trigger Teletype scripts, Just Friends envelopes/voices)

## Sequencer mode
6 step sequencer and fixed voltage keyboard.
- Switch: activate mode when switch is up
- Knobs: control the step voltage (0V to +2.5V)
- Leds: indicate the active step
- Pads: manually trigger voltage changes
    - Upper: manually set active step and variable / fixed voltage changes
    - Lower: fixed voltage changes
- Inputs: triggers flip the toggle for the column below
    - 1: backward step
    - λ: reset to first step
    - 2: forward step
- Outputs:
    - 1: variable knob voltage output defined by active step
    - 2: fixed voltage output last triggered lower pad*
    - 3: fixed voltage output last triggered pad*
    - 4: identical to 1
    - 5: identical to 2
    - 6: identical to 3
    - Gate: high when a pad is touched

Personal use cases:
- Unquantized step sequencer for modulation (output 1/4)
- Melodic step sequencer (usually through a quantizer) (output 1/4)
- Melodic keyboard (through a quantizer) (output 3/6, 2/5 for lower pads only)
- Module specific (Use Crow as quantizer to play Ansible defined scale or change Ansible preset)


### Possible future changes
- Use buttons
- Variable step sequence length (through buttons)
- Use arrays to store fixed voltages (scales?)
