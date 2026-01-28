<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# **Curiosity Nano Out-of-the-Box Code Using the PIC32CM6408PL10048 Microcontroller With MCC Harmony**

The PIC32CM PL10 Curiosity Nano Out-of-Box (OOB) code example is useful for evaluating the PIC32CM PL10 family of microcontrollers. It shows core device functionality — including GPIO control, capacitive touch, mechanical switch input, and UART communication — using intuitive demonstrations that run immediately when the board is powered, and has been generated and developed using both VS Code and MPLAB® X IDE.

The OOB firmware includes **three selectable programs**, each highlighting a key peripheral or feature set of the PIC32CM-PL10 device. The system boots into **Program 1** by default, and users can switch between programs using simple character commands over UART.

- **Program 1:** LED blink demonstration (1-second interval, default behavior)
- **Program 2:** User-adjustable LED blink speed controlled via touch button or mechanical switch
- **Program 3:** UART-based 8-bit incrementing counter transmission triggered by button presses

Program selection is performed through the UART terminal by sending the inputs 1, 2, or 3. The input ‘0’ displays the program selection menu and resets all peripherals and variables to their default states.

## Related Documentation
- [PIC32CM-PL10 Product Page](https://www.microchip.com/en-us/product/PIC32CM6408PL10048)
- [PIC32CM6408PL10048 Data sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/PIC32CM6408PL10-028-032-048-064-DataSheet-DS40002667.pdf)
- [PIC32CM-PL10 Code Examples on Microchip Discover](https://mplab-discover.microchip.com/v2?dsl=pic32cm6408pl10048)

## Software Used
- [MPLAB® Tools for VS Code®](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code) v1.2.0 or newer
- [MPLAB® X IDE](http://www.microchip.com/mplab/mplab-x-ide) v6.25 or newer 
- [MPLAB® XC32](http://www.microchip.com/mplab/compilers) v5.00 or a newer
- [MPLAB® Code Configurator (MCC)](https://www.microchip.com/mplab/mplab-code-configurator) v5.6.3 or newer 
- [Microchip PIC32CM-PL Series Device Support](packs.download.microchip.com/) v1.0.313 or newer 
- [MPLAB® Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer)
- CSP v3.25.0
- MCC Core v5.8.3

## Hardware Used
- [PIC32CM6408PL10048 Curiosity Nano Evaluation Kit (EV10P22A)](https://www.microchip.com/Developmenttools/ProductDetails/EV10P22A)

## Block Diagram
<p align="center">
  <img width=auto height=auto src="images/blkdiagram.png">
  <br>Figure 1: Block Diagram<br>
</p>

## Setup
All peripheral and clock configurations for this example are generated using MPLAB® Code Configurator (MCC) inside Visual Studio Code for the PIC32CM6408PL10 microcontroller. The peripheral configuration is as per the table below.

|Sr. No.| Peripheral | Configuration | Usage |
|--|--|--|--|
| 1 | Clock Control |Clock Source - HFINTOSC<br>Frequency - 24 MHz<br>Divider - 1<br>Clock Tuning - Enabled<br>GCLK0 Channel 8 – Enabled (SERCOM1)<br>GCLK0 Channel 9 - Enabled (TC0/TC1)<br>APBCMASK - 0x0C8CU| System Clock |
| 2 | SERCOM1 |Mode - USART with Internal Clock<br>Data Order - LSB First<br>IBON - Enabled<br>Frame Format - Standard USART<br>Sampling Rate - 16x<br>Baud Rate - 115200<br>Character Size - 8 bits<br>Stop Bits - 1<br>Parity - None |Used for sending and receiving data from terminal |
| 3 | SysTick |Counter Enable - Disabled (during setup)<br>Current Value - 0<br>Reload Value - 23999<br>Interrupt Enable - Yes<br>Clock Source - CPU Clock<br>Tick Counter - 0<br>Callback Function - NULL |Used for calculating time for LED blinking |
| 4 | TC0 | Module Reset - Yes<br>Counter Mode - 32-bit<br>Prescaler - 1 (no division)<br>Prescaler Sync - Prescaler clock<br>Timer Period - 1,199,999<br>Interrupt Enable - Overflow| Used for switch debouncing mechanism|
| 5 | Touch Library |Acquisition Module Init - Yes<br>Signal Memory Assignment – Yes<br>Sensor Node Enable - For each node (0 to DEF_NUM_CHANNELS-1)<br>Sensor Node Calibration  For each node (0 to DEF_NUM_CHANNELS-1)<br>Sensor Key Init - For each key (0 to DEF_NUM_SENSORS-1) | For Touch Sensing|

## Demo Overview
**Program 1: Basic LED Blinking**<br>
Program 1 provides a simple LED blink at a 1‑second interval. This program executes automatically on power‑up. Users may explicitly reselect it by sending **1** over UART. On selection, the terminal displays:

***"Program - 1 is Selected. Program - 1 is LED Blinking at 1 second...!!"***

<p align="center">
  <img width="auto" height="auto" src="images/Program1.gif">
  <br>Figure 2: Program 1<br>
</p>

**Program 2: LED Speed Control via Switch and Touch Button**<br>
Program 2 allows real-time LED blink speed adjustments between **1 s (default speed)**, **500 ms (on-board switch)** and **100 ms (on-board touch button)** using either the on-board capacitive touch button or the mechanical switch. The program is activated by sending **2** via UART. The terminal displays:

***"Program - 2 is Selected. Program - 2 is LED Blinking speed variation...!!"***<br>
***“Monitoring mechanical switch & touch button. Press the switch/touch button to toggle blink rate...”***

<p align="center">
  <img width="auto" height="auto" src="images/Program2.gif">
  <br>Figure 3: Program 2<br>
</p>

**Program 3: UART Counter Transmission**<br>
Program 3 transmits an 8-bit counter value over UART. The counter continuously increments as long as the mechanical switch remains pressed, and resets to zero when the switch is released. The program is activated by sending **3**. The terminal displays:

***"Program - 3 is Selected. Ramp graph will be displayed when the mechanical switch is pressed."***

This data can be viewed in real time using MPLAB Data Visualizer.

**NOTE**: Make sure the Newline character selection is None and not CR+LF in Output setting on right side of Data Visualizer.


<p align="center">
  <img width=auto height=auto src="images/noteImage.png">
  <br>Figure 4: Newline Character<br>
</p>

## Operation
Follow the steps below to run the OOB firmware, switch between programs and interact with the device.

1. Powering the Board
- Connect the PIC32CM-PL10 Curiosity Nano to your PC using a USB type-C cable
- The board automatically powers ON and executes Program 1
2. Opening the UART Terminal
- Launch MPLAB Data Visualizer
- Locate the COM port corresponding to the Curiosity Nano
- Set baud rate = 115200
- Open the terminal
- Below the window capture, it displays the default output

<p align="center">
  <img width=auto height=auto src="images/defaultWindow.png">
  <br>Figure 5: Default Window<br>
</p>

3. For selecting a Program, use the following inputs in the UART terminal:
- Press 1 to Run LED blink (1s)

<p align="center">
  <img width=auto height=auto src="images/option1select.png">
  <br>Figure 6: Option-1 Selection Window<br>
</p>

- Press 2 to Enable blink speed control via switch (0.5s)/touch button (0.1s)

<p align="center">
  <img width=auto height=auto src="images/option2select.png">
  <br>Figure 7: Option-2 Selection Window<br>
</p>

- Press 3 to Enable UART counter transmission

<p align="center">
  <img width=auto height=auto src="images/option3select.png">
  <br>Figure 8: Option-3 Selection Window<br>
</p>

Close the terminal window to observe the ramp signal on the Time plot window, as it might print unknown characters on the terminal window, equivalent to the variable value.

-  Press 0 to reset everything and display the default message

<p align="center">
  <img width=auto height=auto src="images/option0select.png">
  <br>Figure 9: Option-0 Selection Window<br>
</p>

- Any invalid key prints the menu again

<p align="center">
  <img width=auto height=auto src="images/invalidInput.png">
  <br>Figure 10: Invalid Selection Window<br>
</p>

4. Interacting with Each Program<br>

Program 1<br>
- Observe the on-board LED blinking every 1 second<br>

Program 2<br>
- Tap the touch button or press the mechanical switch to cycle through speeds:<br>
1 second (default)<br>
500 ms (switch)<br>
100 ms (touch)<br>

Program 3<br>
- Press the on-board mechanical switch to send counter values over UART<br>
- Press and hold to generate a ramp sequence<br>
- Use a Time Plot in Data Visualizer to view counter progression<br>

## Using MPLAB Data Visualizer
1. Launch MPLAB Data Visualizer.

<p align="center">
  <img width=auto height=auto src="images/dvWindow.png">
  <br>Figure 11: Data Visualizer Window<br>
</p>

2. Open the Variable Streamer (left sidebar) and click New.

<p align="center">
  <img width=auto height=auto src="images/varStreamer.png">
  <br>Figure 12: Variable Streamer Tab<br>
</p>

3. Add a variable as shown in the example configuration.
- Add Name for the variable
- Select Framing mode as One’s Complement
- Start of Frame as 0x03
- Add a new variable (RAMP_VALUE)

<p align="center">
  <img width=auto height=auto src="images/varConfig.png">
  <br>Figure 13: Variable Configuration Window<br>
</p>

4. Select the PIC32CM6408PL10 Curiosity Nano COM Port as the data source.

<p align="center">
  <img width=auto height=auto src="images/portSelection.png">
  <br>Figure 14: COM Port Selection Window<br>
</p>

5. Set the baud rate to 115200.

<p align="center">
  <img width=auto height=auto src="images/baudSetting.png">
  <br>Figure 15: Baud Rate Selection Window<br>
</p>

6. Click the Time Plot icon next to the variable to visualize real-time data.

<p align="center">
  <img width=auto height=auto src="images/timePlot.png">
  <br>Figure 16: Time Plot Window<br>
</p>

## Summary
The PIC32CM-PL10 Curiosity Nano Out-of-Box Example offers a quick, interactive introduction to the PIC32CM6408PL10 device and its peripherals. This demonstration enables users to explore fundamental capabilities such as GPIO control, touch sensing, UART communication, and user interaction through both mechanical and capacitive inputs. It serves as an ideal starting point for new developers, showcasing the versatility and simplicity of the Curiosity Nano platform.



