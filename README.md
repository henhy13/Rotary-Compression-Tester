# Rotary-Compression-Tester

This was made using an Arudino Nano, 200psi Pressure Transducer as well as hardware to fit it in the spark plugs socket.

Any arduino board with analog pin support and atmega328p microcontroller would suffice.

Instructions:

The pressure transducer is fairly simple to program and setup, as it is basically a potentiometer. There three wires on the transducer, GND, VCC (5V), and the analog output. Make sure the wires are long enough to reach out of the engine bay to your laptop / device.

It is recommended to use tefflon tape to seal the spark plug non fouler to the threads of the pressure transducer to ensure good sealing.

To test, compression, upload the code to the arduino IDE and it will await for a PSI reading (waiting for engine crank).

ALWAYS MAKE SURE THE ENGINE IS WARMED UP. COLD COMPRESSION NUMBERS WILL NOT GIVE YOU ANYTHING.

Remove the trailing (top) spark plugs and thread in the pressure transducer. 

Remove the EGI (30A) fuse in the long black fuse box on the side where the spark plugs are located. Usually the drivers side of passenger side in a RHD. This prevents fuel from flooding the housings.

Make sure your foot is fully on the throttle, pedal the metal when cranking.

Crank for about 5-10 seconds to get a consistent reading.

On the serial monitor of the IDE will display PSI readings for each three rotor faces. 

Here is what I got: I suspect a minor coolant seal failure in my front rotor housing. uh oh

<img width="659" height="391" alt="image" src="https://github.com/user-attachments/assets/a8cb901b-1438-4419-bb85-ba346725e020" />

<img width="1061" height="940" alt="image" src="https://github.com/user-attachments/assets/eba01f80-555b-440d-bb72-1371132fe222" />

The code can be updated to support two pressure transducers and a cleaner UI. I eventually plan to add support for an LCD screen and reduce the need for external device with Arduino IDE.
