\# 🚀 Smart Attendance System | STM32F407 Bare-Metal RFID Driver



A highly optimized, bare-metal C driver for interfacing the \*\*MFRC522 RFID module\*\* with the \*\*STM32F407 Discovery Board\*\*. This project skips heavy HAL libraries, focusing purely on direct register-level SPI communication, state-machine logic, and hardware-level peripheral control.



\## 🌟 Key Features

\* \*\*Bare-Metal SPI2 Driver:\*\* Custom SPI implementation with Software Slave Management (SSM).

\* \*\*Hardware CRC Calculation:\*\* Utilizes the MFRC522 internal coprocessor for CRC computations, saving critical MCU cycles.

\* \*\*Anti-Collision \& Tag Selection:\*\* Successfully reads 4-byte UIDs and prevents infinite read-loops when a card is held against the scanner.

\* \*\*Smart Polling Architecture:\*\* Uses modular state-machine logic to scan, validate, and halt tags (putting them to Sleep Mode).

\* \*\*Hardware Feedback System:\*\* Real-time LED status indicators for Boot (Orange),Successfully Card Read (Green) ,Authorized Access (Blue), and Denied Access (Red).



\## 🔌 Hardware Pinout (STM32F407 to MFRC522)



| MFRC522 Pin | STM32F407 Pin | Description |

| :--- | :--- | :--- |

| \*\*SDA (NSS)\*\* | `PB12` | SPI2 Chip Select (Software Controlled) |

| \*\*SCK\*\* | `PB13` | SPI2 Serial Clock |

| \*\*MOSI\*\* | `PB15` | SPI2 Master Out Slave In |

| \*\*MISO\*\* | `PB14` | SPI2 Master In Slave Out |

| \*\*RST\*\* | `PA3` | Hardware Reset Pin |

| \*\*3.3V\*\* | `3V3` | Power supply \*(DO NOT CONNECT TO 5V)\* |

| \*\*GND\*\* | `GND` | Common Ground |



\### User Interface Pins

\* \*\*System Trigger:\*\* `PA0` (Blue User Button)

\* \*\*Valid Card LED:\*\* `PD12` (Green)

\* \*\*Invalid Card LED:\*\* `PD14` (Red)

\* \*\*Module Found LED:\*\* `PD13` (Orange)



\## ⚙️ How It Works

1\. The system halts on boot and waits for the user button (`PA0`) to be pressed to ensure power stabilization.

2\. Checks MFRC522 firmware version (Orange LED flashes on successful detection).

3\. Polls the environment for RFID tags using the `PICC\_CMD\_REQA` command.

4\. On detection, it executes Anti-collision loops to read the exact UID.

5\. Matches the UID against the authorized database (e.g., `student1`).

6\. Grants Access (Green LED) or Denies Access (Red LED) and immediately puts the card to sleep (`PICC\_CMD\_HLTA`) to prevent debounce/re-reading.



\---

\*\*Author:\*\* Shivam Agrahari

\*B.Tech in Electronics and Communication Engineering (IoT) @ Madan Mohan Malaviya University of Technology (MMMUT)\*

