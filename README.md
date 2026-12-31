# Digital Automotive Instrument Cluster (CAN Bus)

An embedded systems project implementing a **Digital Automotive Instrument Cluster** using two **LPC2129 (ARM7TDMI-S)** microcontrollers communicating over a **CAN (Controller Area Network)** bus. Developed as part of the embedded systems training at **Vector India**.

## 🏗️ System Architecture

The system is divided into two nodes connected via a twisted-pair CAN bus:

* **Node A (Data Acquisition & Transmitter):** Reads analog sensor data (via ADC) and digital switch inputs (via GPIO/Interrupts), packages the data into CAN frames, and transmits them over the CAN bus.

* **Node B (Display & Receiver):** Receives the CAN frames from Node A and displays the real-time dashboard parameters via UART (every `100ms`).

```
[Speed Sensor]       ---\
[Engine Temp Sensor] ----\
[Fuel Level Sensor]  -----\
                           ---> [ Node A (LPC2129) ] <====(Twisted Cable CAN-BUS)====> [ Node B (LPC2129) ] ---> UART Display
[HL SW]              -----/
[INDI SW]            ----/
[CEN SW]             ---/

```

### Sample Output (Node B Display)

```
ENGI TEMP: 30 C
FUEL LEVEL: 70%
SPEED: 45 kmph
HL: 0   INDI: 0  CN: 1

Repeat for every 100ms

```

## 🛠️ Hardware & Software Requirements

### Hardware

* **Microcontroller:** 2x NXP LPC2129 (ARM7) Development Boards (Vector India)

* **CAN Transceiver:** MCP2551 (or onboard transceiver)

* **Sensors (Simulated/Actual):**

  * Speed Sensor (Potentiometer / ADC input)

  * Engine Temperature Sensor (LM35 / Potentiometer)

  * Fuel Level Sensor (Potentiometer / ADC input)

* **Switches:**

  * `HL SW` – Headlight Switch

  * `INDI SW` – Indicator Switch

  * `CEN SW` – Center Lock / Hazard Switch

* **Communication:** Twisted-pair cable for CAN_H and CAN_L, USB-to-UART converter (for Node B PC terminal display)

### Software

* **IDE / Compiler:** Keil µVision (ARM Compiler)

* **Flashing Tool:** Flash Magic

* **Serial Terminal:** PuTTY / Tera Term (for viewing Node B output)

## 📂 Repository Structure

### Node A (Transmitter)

Located in `NodeA/`:

* `main nodeA.c` – Main application loop for reading sensors/switches and triggering CAN transmissions.

* `nodeA can_driver.c` – CAN controller initialization and frame transmission driver.

* `adc_driver.c` – ADC driver for reading Speed, Engine Temp, and Fuel Level.

* `NodeA Interrupt.c` – External interrupt handling for switches (`HL`, `INDI`, `CEN`).

* `uart_driver.c` – UART driver for debugging.

* `delay.c` – Hardware timer delay routines.

* `nodeA header.h` – Function prototypes, macros, and CAN message structures.

### Node B (Receiver)

Located in `NodeB/`:

* `nodeB main.c` – Main application loop for receiving CAN data and updating the output every 100ms.

* `nodeB can_driver.c` – CAN controller initialization and frame reception driver.

* `nodeB uart_driver.c` – UART driver to send formatted cluster data to the serial monitor.

* `nodeB delay.c` – Hardware timer delay routines.

* `nodeB header.h` – Function prototypes, macros, and CAN message structures.

## ⚠️ Important Code Fix: Node A CAN Driver

In the original `nodeA can_driver` source code, the CAN module was mistakenly configured for **receiving** instead of **transmitting**. Before compiling and flashing Node A, make sure the following LPC2129 CAN register configurations are updated:

1. **Pin Select (`PINSEL1`):** Ensure `RD1` (Receiver) and `TD1` (Transmitter) or `RD2`/`TD2` are properly set for the CAN controller you are using (e.g., for CAN2 on LPC2129: `PINSEL1 |= 0x00014000;`).

2. **CAN Transmit Function (`can_tx`):**

   * Wait until the Transmit Buffer 1 is available:

     ```
     while (!(C2GSR & (1 << 3))); // Check TCS (Transmit Complete Status) or TBS1 (bit 2)
     
     ```

   * Load the Message ID (`C2TID1`), Data Length Code (`C2TFI1`), and Data Bytes (`C2TDA1`, `C2TDB1`).

   * **Trigger Transmission (instead of Receive Buffer release):**

     ```
     C2CMR = (1 << 0) | (1 << 5); // Set TR (Transmission Request) & STB1 (Select Tx Buffer 1)
     
     ```

   *(Note: Ensure you are **not** setting `RRB` (Release Receive Buffer, bit 2) in the Node A transmit function.)*

3. **Acceptance Filter (`AFMR`):** Since Node A is strictly transmitting, you can bypass the acceptance filter using `AFMR = 0x02;` (or disable it) if not receiving ACKs/frames.

## 🚀 How to Run

1. **Fix & Compile Node A:**

   * Convert the `.pdf` source files to `.c`/`.h` files (if not already done) and create a Keil project for **LPC2129**.

   * Apply the `nodeA can_driver` transmission fix mentioned above.

   * Build to generate the `.hex` file and flash it to the first LPC2129 board using **Flash Magic**.

2. **Compile Node B:**

   * Create a separate Keil project for **Node B**, build the `.hex` file, and flash it to the second LPC2129 board.

3. **Connect the Hardware:**

   * Wire `CAN_H` to `CAN_H` and `CAN_L` to `CAN_L` between both boards using a twisted pair cable.

   * Connect Node B's UART0 to your PC and open **Tera Term / PuTTY** at the configured baud rate (e.g., `9600` bps).

4. **Test:**

   * Vary the potentiometers (Speed, Temp, Fuel) and toggle the switches on Node A.

   * Observe the live updates on Node B's serial terminal every 100ms.

## 👥 Acknowledgements

* Developed at **Vector India** as part of the Embedded Systems course.
