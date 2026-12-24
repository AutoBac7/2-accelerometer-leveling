2 Accelerometer levelling code.
Initially designed for a university project, the code is now publicly accessible and change able.
If on the rare chance this is used, reference my name for public use.

# Descriptor
The Project levels a plate using 2 servos and two accelerometers. The accelerometers
are used to calculate the off set from a level position. By compairing the gravitational
vector against the X, Y & Z axes. Using the off set the system then calculates and update
the servo positions to relevel the platform. The system does not process rotation around
the Z axis.
An LCD screen displays the current X & Y offset, a status message, as well as the servos
current angles.
Serial Communication is used to connected with a PC to start the system, a push button
also works to start the system

Accelerometer readings are smoothed using the latest two samples from each sensor.
The rolling average uses fixed-size storage and resets when the sensors are reinitialized.
The standalone smoothing regression test can be run with:

```sh
gcc -std=c99 -Wall -Wextra -Wpedantic -Werror Main/tests/test_accelerometer_smoother.c -o /tmp/test_accelerometer_smoother
/tmp/test_accelerometer_smoother
```

# Generic leveling controller

The hardware-independent implementation in `Generic/` provides a reusable,
sensor-agnostic leveling controller for multiple axes. It does not replace or
modify the existing AVR implementation in `Main/`.

- `levelling_controller.h/.c` implements bounded PI control, slew limiting,
  acceleration limiting, sensor health gating, and caller-defined actuator units.
- `levelling_math.h/.c` provides gravity-to-roll/pitch and signed-angle helpers.
- `Generic/tests/test_levelling_controller.c` contains a small host-side test.

Build and run the generic tests on a development machine:

```sh
make -C Generic test-leveling
```
