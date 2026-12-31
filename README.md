# ARM-Based Real-Time Digital Automotive Instrument Cluster

An embedded automotive monitoring project built around two **NXP LPC2129 ARM7 microcontroller nodes** communicating over the **Controller Area Network (CAN)**. Node A collects vehicle-related sensor and switch inputs and transmits the packed status data. Node B receives the CAN frame, extracts the values, displays them over UART, and drives indicator LEDs.

## Project overview

The project is divided into two independent firmware nodes:

### Node A – Sensor and input node (CAN transmitter)

Node A reads the inputs, prepares a CAN data frame, and transmits it to Node B.

- **Engine temperature:** LM35 analog temperature sensor, read through the LPC2129 ADC.
- **Speed input:** Analog speed-sensor representation, read through the ADC and scaled to a 0–100 range in the current firmware.
- **Fuel/distance input:** Ultrasonic sensor measurement.
- **Vehicle controls:** External-interrupt inputs for headlight, indicator, and central-lock status.
- **Debug output:** UART0 serial messages at 9600 baud.
- **CAN role:** Transmitter using standard identifier `0x100` and a data length code (DLC) of `5`.

### Node B – Display and output node (CAN receiver)

Node B waits for a CAN frame from Node A, checks the identifier and frame details, unpacks the received values, and updates its outputs.

- Receives CAN messages with identifier `0x100`.
- Extracts temperature, speed, fuel, headlight, indicator, and central-lock fields from the received data.
- Drives output LEDs to represent the three vehicle-control states.
- Prints the received values through UART0 at 9600 baud.

## CAN communication

The current firmware uses **CAN1 at 125 kbps**. Node A transmits a standard data frame; Node B receives and decodes it.

| CAN field | Current configuration |
|---|---|
| CAN controller | CAN1 |
| Bit rate | 125 kbps |
| Frame format | Standard (11-bit identifier) |
| Identifier | `0x100` |
| Frame type | Data frame (RTR = 0) |
| DLC | `5` |
| Transmitter | Node A |
| Receiver | Node B |

### Payload layout

Node A packs the application values into `byteA` as follows. The current implementation sends `byteB` as zero.

| `byteA` bits | Data |
|---|---|
| 7–0 | Temperature value (8-bit field) |
| 15–8 | Speed value (8-bit field) |
| 23–16 | Ultrasonic sensor value (8-bit field) |
| 24 | Headlight status |
| 25 | Indicator status |
| 26 | Central-lock status |
| 31–27 | Unused |

Node B extracts these fields using bit masks and shifts. The three status fields are represented as `0` or `1`.

## Hardware and software

### Hardware

- NXP LPC2129 microcontroller boards (two nodes)
- CAN interface/transceiver hardware compatible with the board
- LM35 temperature sensor
- Analog speed input/potentiometer (used as the speed-sensor input in the firmware)
- Ultrasonic sensor
- Switch inputs for headlight, indicator, and central-lock controls
- LEDs for output/status indication
- UART-to-USB/serial connection for debugging

### Software and peripherals

- Keil µVision 5
- Embedded C
- LPC2129 device header (`lpc21xx.h`)
- GPIO
- ADC
- UART0
- Timer0-based delay/measurement routines
- External interrupts (EINT)
- CAN1

## Repository structure

Keep the two node firmware projects separate so that their transmitter and receiver responsibilities remain clear. A suggested layout is:

```text
ARM-Based-Digital-Automotive-Instrument-Cluster/
├── NodeA/
│   ├── main.c
│   ├── can_driver.c
│   ├── adc_driver.c
│   ├── uart_driver.c
│   ├── delay.c
│   ├── interrupt.c
│   └── header.h
├── NodeB/
│   ├── main.c
│   ├── can_driver.c
│   ├── uart_driver.c
│   ├── delay.c
│   └── header.h
└── README.md
```


## Build and run

1. Open the Node A firmware project in Keil µVision 5 and select the LPC2129 target/device.
2. Add the Node A source and header files to the project, then build the firmware.
3. Open the Node B firmware project, add its source and header files, and build it separately.
4. Connect the CAN interfaces of both nodes using a compatible CAN transceiver/network. Ensure both nodes use the same CAN bit rate and that the bus is correctly terminated.
5. Program Node A and Node B onto their respective boards.
6. Open the UART0 serial terminals for both nodes at **9600 baud** and the serial configuration expected by the firmware.
7. Change the sensor inputs and vehicle-control switches on Node A and observe the transmitted values and corresponding outputs on Node B.

## Important implementation notes

- Node A is the **CAN transmitter** and uses `can1_tx()` to submit frames to the CAN controller's transmit buffer.
- Node B is the **CAN receiver** and uses `can1_rx()` to read received frames and release the receive buffer.
- Both nodes must use matching CAN timing and agree on the message identifier and payload layout.
- The speed input is currently scaled to a 0–100 value; this is an application-level representation, not a calibrated vehicle speed measurement.
- The ultrasonic routine and sensor conversion formulas should be calibrated and validated against the actual sensors and board clock before interpreting the displayed values as real-world measurements.

## Future improvements

- Add sensor calibration and filtering for stable readings.
- Validate ultrasonic timing and convert the measurement into a clearly defined fuel-level estimate.
- Add CAN receive/transmit error handling and timeout handling.
- Add message validation and a defined payload specification shared by both nodes.
- Improve display formatting and add fault/status indication.

## Project objective

To demonstrate a two-node embedded automotive monitoring architecture using sensor acquisition, external interrupts, UART debugging, and CAN-based communication between LPC2129 microcontrollers.
