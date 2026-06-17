# NeuroGrip

A fully 3D-printed, EMG-controlled robotic hand.

## Goal

- Model and fabricate a fully 3D printed robotic hand
- The hand must be capable of individual finger movement as to adapt around complex objects
- Control must not involve the movement of the user's hand
- Prove feasibility of low-cost myoelectric (EMG) prosthetic control

## Build

- SolidWorks for CAD, Bambu Studio and a Bambu Lab P1S for production
- Each finger is driven by one continuous-rotation MG90D servo through an antagonistic dual nylon tendon drive, so one rotation direction flexes and the other extends, with zero return springs
- Servos are powered and commanded through a PWM driver board
- An EMG module detects muscular voltage, passes a noise-rejection algorithm on an Arduino UNO R3, and the classification output drives the PWM board

## The Call That Mattered

Two critical calls made this project able to adhere to its low-cost requirements: the noise-rejection algorithm and the switch to continuous-rotation servos.

1. Clinical myoelectric sensors are expensive because muscular voltage is so small that they need to decipher real data from noise. The cheap sensors used here have a very high sampling rate but no noise filtering, so a rolling average accompanied by a threshold value is used to determine whether the muscle is contracted or relaxed.
2. Standard positional servos cap at 180-270 degrees, so fully flexing a finger would need a large spool that breaks the compact forearm form factor. Continuous-rotation servos pull arbitrary tendon length in a small package, and each finger drives to stall against the object so the fingers conform independently to irregular shapes. The servo then switches off and holds through tendon and gear friction, with stall current under 3 A for under half a second.

## Result

- Zero misclassifications across 30 trials (a successful trial is defined as a hand clench when the muscle is contracted, with the opposite also holding true)
- Hand assembly completed without any hardware fasteners (joints are press fit with filament)
- Grip capability enhanced by the dual tendon design

## Next

- Implement wrist actuation and lateral finger actuation
- Replace the R3, EMG module, and PWM driver with a custom PCB, allowing the electronics to be driven inside the arm enclosure
- Add current sensing to prevent servo burnout under stall, or move to stepper motors

## Repo Contents

- [`firmware/neurogrip/`](firmware/neurogrip) — final working firmware (EMG threshold detection, antagonistic tendon drive control with tension easing)
- [`firmware/archive/`](firmware/archive) — earlier development iterations, kept for reference:
  - `01_initial_draft` — first pass at the control logic
  - `02_button_debug` — manual button-driven servo/tendon testing
  - `03_emg_calibration` — raw EMG read-out used to calibrate the contraction threshold
- [`docs/reference-links.md`](docs/reference-links.md) — external references used during development

## Skills Used

SolidWorks, C++, Arduino, Electromyography, Bambu Studio, 3MF, DFM
