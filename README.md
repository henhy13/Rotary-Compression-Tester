# Rotary-Compression-Tester

Hardware Used:
Arudino Nano
200psi Pressure Transducer 
14 mm Spark Plug Non Fouler (long reach + gasket seat recommended)

Introduction:

The pressure transducer is fairly simple to program and setup, as it is basically a potentiometer. 
There three wires on the transducer, GND, VCC (5V), and the analog output. Make sure the wires are long enough to reach out of the engine bay to your laptop / device.

It is recommended to use tefflon tape to seal the spark plug non fouler to the threads of the pressure transducer to ensure good sealing.

Is it heavily recommended that compression is tested on a warm engine. 

Instructions:

Remove the trailing (top) spark plugs and thread in the pressure transducer. 

Remove the EGI (30A) fuse in the long black fuse box on the side where the spark plugs are located. This prevents fuel from flooding the housings.

Make sure your foot is fully on the throttle when cranking.

Upload the code to the arduino IDE and it will await for a PSI reading.

Crank for about 5-10 seconds to get a consistent reading @250 RPM.

On the serial monitor of the IDE will display PSI readings for each three rotor faces. 

The results of my run: Everything seems healthy.

<img width="659" height="391" alt="image" src="https://github.com/user-attachments/assets/a8cb901b-1438-4419-bb85-ba346725e020" />

<img width="1061" height="940" alt="image" src="https://github.com/user-attachments/assets/eba01f80-555b-440d-bb72-1371132fe222" />

The code can be updated to support two pressure transducers and a cleaner UI. I eventually plan to add support for an LCD screen and reduce the need for external device with Arduino IDE.
