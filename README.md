# Tasks_GDSC_Embedded_Systems

### Task 1
---

Done with a system of 5 optocouplers and 5 triacs. Each triac controls one of 5 Discrete speeds using a capacitor to induce a phase shift. The optocoupler is enabled by the microcontroller. 


![Circuit Diagram](Part1/Circuit_Diagram.png)

### Task 3
---

Done using adafruit's DHT sensor library. Opens up a simple webpage when connected to the wifi ESP_FreeLAN and visiting the IP address [192.168.4.1](http://192.168.4.1) . The webpage will show current tempature and humidity read from the DHT11, and also show the status of the DHT11 / data obtained.
   
The website does a simple AJAX call to the microcontroller every 5 seconds.

#### Additional Notices
---

The microcontroller expected to be used is a DHT11 with 3 pins (the one with an inbuilt pull up resistor). Incase the DHT11 obtained is without a pull-up resistor, the assembler is advised to add a <span style="color : red">5kΩ ~ 10kΩ</span> resistor between the data pin and the VIN pin of the DHT11 sensor.

The microcontroller can easily be powered by something like an old phone charger, and hence is omitted from the circuit diagram. 
