# Nano driving gesture controller

Upload to the driving Nano. MPU6050 uses A4/A5. HC-05 uses D2/D3 at 9600 baud. It sends the compatible messages `F150`, `B120`, `L180`, `R180`, or `S0` with a newline every 100 ms.

The MPU6050 orientation shown on the driving glove uses its X-axis for forward/backward tilt and its Y-axis for left/right steering:

- X above `+2.0 m/s^2`: forward
- X below `-2.0 m/s^2`: backward
- Y above `+2.0 m/s^2`: right
- Y below `-2.0 m/s^2`: left
- Both axes inside the threshold: stop

