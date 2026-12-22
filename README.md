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