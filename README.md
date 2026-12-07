# GSM-Based OTP Security System

An ARM7 (LPC2148) door security system that sends a one-time password (OTP) to the owner's mobile phone through a GSM modem. The door opens only when the correct OTP is entered.

## How it works

1. On power-up the system shows `SECURITY SYSTEM` / `GSM STARTING...` on the LCD and initialises the GSM modem (`AT`, `ATE0`, `AT+CMGF=1`).
2. The door is closed and the LCD shows `DOOR CLOSED` / `PRESS SWITCH`.
3. When the switch is pressed, a random OTP is generated and sent by SMS (`AT+CMGS`) to the stored phone number (`Your OTP is ....`).
4. The user types the 4-digit OTP on the keypad (shown as `****`).
5. If it matches, the LCD shows `OTP CORRECT`, the motor opens the door (`DOOR OPEN`), then closes it again (`DOOR CLOSING`).
6. If it does not match, the LCD shows `WRONG OTP` and the door stays locked.

## Hardware

| Component | Purpose |
|-----------|---------|
| LPC2148 (ARM7TDMI-S) | Main microcontroller |
| GSM modem (SIM800/SIM900 type) | Sends the OTP SMS, connected to UART0 |
| 16x2 LCD | Shows status messages |
| 4x3 / 4x4 keypad | OTP entry |
| Push switch | Starts the OTP request |
| DC motor + driver (L293D) | Opens and closes the door |
| 12 V / 5 V supply | Powers the board and modem |

## Files

| File | Description |
|------|-------------|
| `gsm-security.hex` | Compiled firmware to flash onto the LPC2148 |
| `gsm-security.uvproj` | Keil uVision project |
| `block-diagram.png` | System block diagram |
| `flowchart.png` | Program flowchart |

## Block diagram

![Block Diagram](block-diagram.png)

## Flowchart

![Flowchart](flowchart.png)

## Build and flash

1. Open `gsm-security.uvproj` in Keil uVision (target device: LPC2148, 12 MHz crystal).
2. Add your source file(s) to the project (the project expects `main.c`).
3. Build the project. "Create HEX file" is already enabled.
4. Flash `gsm-security.hex` using Flash Magic (UART ISP) or a JTAG programmer.

## Configuration

The phone number that receives the OTP is stored in the firmware as `+91XXXXXXXXXX`. Change it in the source and rebuild.

## Notes

- Keep the SIM active with SMS balance and good network signal.
- Use a separate, stable power supply for the GSM modem (it draws current spikes up to 2 A).
