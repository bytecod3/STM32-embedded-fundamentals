## Features


## Connection of MAX-31865 module
The module Interfaces to MCU via SPI with the folowing pins:

1. CLK -> SPICLK
2. SDO -> MISO
3. SDI -> MOSI
4. CS -> SPI SS
5. RDY -> Used if using interrupts
6. GND -> GND
7. VIN -> 3V3

Temperature sensor is connected as follows:  
I used a 3-wire PT1000 temperature sensor here.
1. F+ -> 
2. RTD+ ->
3. RTD- ->
4. F- ->

### Connection of 3-Wire RTD
1. Cut the solder bridge 2/4
2. Solder the bridge 2/4 - 3

Solder the points below:

![](./3wiresolder.png)

The IC connection is as shown here:

![](./3wireconnection.png)

