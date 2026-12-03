# 🖥️ RTDTC_CAL TOOL - User Manual V1.1
![Tool Interface Preview](img/screenshot.png)

## 📃 Table of Contents
1. [Purpose](#purpose)
2. [New in v1.1](#Whats New in V1.1)
3. [System Requirements](#system-requirements)
4. [Installation](#installation)
5. [Tool Overview](#tool-overview)
6. [Workflow Documentation](#workflow-documentation)
7. [Command Protocol](#command-protocol)
8. [Troubleshooting](#troubleshooting)
9. [FAQ](#faq)
10. [Support](#Support)

## ❓ Purpose
This tool is designed for:
- Calibration of industrial thermocouple interfaces and PLCs
- Reading analog values from PLCs and machinery
- Configuring gain/offset parameters for thermocouple types
- Monitoring Cold Junction Temperature (CJT)
- Supporting up to 16 channels with bank switching

## 🔥 New in V1.1
##### Major Enhancements:
- **1. Extended Product Support**
    - 2A4TC (Original) - 16 channels
    - 2TC (New) - 2 channels with dual CJT sensors
    - 6TC (New) - 6 channels with dual CJT sensors

- **2. Enhanced CJT Monitoring**
    - CJT1: Primary cold junction sensor
    - CJT2: Secondary cold junction sensor (2TC/6TC only)
    - CJT Difference: Real-time difference between CJT1 and CJT2

- **3. Improved Communication Reliability**
    - Enhanced response handling - Fixed incomplete data reception
    - Better timeout management - Increased stability
    - Robust error recovery - Automatic retry mechanisms

- **4. Dynamic UI Adaptation**
    - Auto-show/hide CJT panels based on detected device
    - Smart channel enabling - Only relevant channels displayed
    - Product-specific layouts - Optimized for each device type

## 🔨 System Requirements
- **Hardware**: 
  - Supported devices: 2A4TC, 2TC, 6TC interface modules
  - [XXXXXX] connection cable
- **Software**:
  - Windows 10/11 or Linux
  - Qt6 runtime libraries

## ⬇️ Installation
```bash
git clone [ http://61.216.95.31:8888/utility/rtdtc_cal.git ]
cd Release/Qt6_mingw6.7
./RTDTC_Tool.exe
```

## 🛠️ Tool Overview
##### Main Components
- **1. Connection Panel:**
    - Device attachment/detachment
    - COM port configuration
    - **NEW:** Auto-detection of 2A4TC/2TC/6TC devices

- **2. Calibration Module:**
    - Offset/gain adjustment
    - 7 calibration types support
    - Bulk/all-channel operations
    
- **3. Monitoring Dashboard:**
    - Real-time ADC values (raw/calibrated)
    - **NEW:** CJT1, CJT2, and CJT Difference displays
    - Channel status indicators

## 💼 Workflow Documentation
##### Standard Calibration Procedure

- 1. Device Attachment:
```sh
    SEND: CMD=0x05, Func=0x00, Ch=0, Data=[05 00 00 05]
    RECV: [AA 19 08 02] (ACK with device info)
    RECV: [AA 19 02 02] (ACK with device info - 2TC)     # NEW
    RECV: [AA 19 03 06] (ACK with device info - 6TC)     # NEW
```
- 2. Calibration Status Check:
```sh
    SEND: CMD=0x0d, Func=0x00, Ch=0, Data=[0D 01 03 00 FF FF 0F]
    RECV: [AA 00 FF 03] (Calibration allowed status)
```
- 3. Value Reading (Enhanced):
```sh
    # Original CJT1 readings
    SEND: CMD=0x08, Func=0x00, Ch=0, Data=[08 08 01 00 11]  # CJT1 Raw
    SEND: CMD=0x08, Func=0x01, Ch=0, Data=[08 08 01 01 12]  # CJT1 Cal

    # NEW CJT2 readings (2TC/6TC only)
    SEND: CMD=0x08, Func=0x06, Ch=0, Data=[08 08 01 06 17]  # CJT2 Raw
    SEND: CMD=0x08, Func=0x07, Ch=0, Data=[08 08 01 07 18]  # CJT2 Cal
    SEND: CMD=0x08, Func=0x08, Ch=0, Data=[08 08 01 08 19]  # CJT Difference
```
- 4. Calibration Write:
```sh
    SEND: CMD=0x0d, Func=0x03, Ch=1, Data=[0D 15 03 03 FF 01 40 00 68]
    RECV: [AA 00...] (ACK with updated values)
```

## ⏭️ Command Protocol
#### Core Command Structure
| Offset | Field          | Size | Description               | Example (Attach)     |
|--------|----------------|------|---------------------------|----------------------|
| 0      | `CMDCODE`      | 1    | Command byte              | `0x05`               |
| 1      | `SEQUENCE`     | 1    | Dynamic sequence number   | `0x00`               |
| 2      | `PAYLOADLEN`   | 1    | Payload length (0-32)     | `0x00` (no payload)  |
| 3      | `PAYLOAD`      | N    | Optional data             | -                    |
| N+3    | `CHKSUM`       | 1    | Sum of all previous bytes | `0x05` (`0x05+0x00`) |

**Notes**:  
- All values in hexadecimal.
- Checksum = `SUM(BYTE_0 + BYTE_1 + ... + BYTE_N)`.

#### Supported Commands
- **1. 0x05 - Attach**
    - Initializes connection
    - Returns device capabilities
    - **NEW:** Detects 2TC (0x02) and 6TC (0x03) products

- **2. 0x08 - ADC Read**
    - Options:
        - 0x00: CJT Raw
        - 0x01: CJT Calibrated
        - 0x02: CH0-CH7 Raw
        - 0x03: CH0-CH7 Calibrated
        - 0x04: CH8-CH15 Raw
        - 0x05: CH8-CH15 Calibrated
        - **NEW** 0x06: CJT2 Raw (2TC/6TC only)
        - **NEW** 0x07: CJT2 Calibrated (2TC/6TC only)
        - **NEW** 0x08: CJT1/CJT2 Difference (2TC/6TC only)

- **3. 0x0D - Calibration**
    - Function Types:
        - 0x00: Status Read
        - 0x01: Offset Read
        - 0x02: Gain Read
        - 0x03: Value Write

## 🔁 Troubleshooting
|             Symptom               |                Solution                 |
|-----------------------------------|-----------------------------------------|
| `NACK (0x55) responses`           | Verify checksums and sequence numbers   |
| `Incomplete data`                 | Check payload length declarations       | 
| `Channel misalignment`            | Confirm bank selection (0-7 vs 8-15)    | 
| `Attach command failed`           | V1.1-Improved timeout and retry logic   |
| `Partial response [AA] only`      | V1.1 - Complete message buffering       |

#### New Connection Issues Resolution
- **Problem: "Attach failed: Response too short"**
- **Solution in v2.0:**
    - Enhanced serial communication stabilit
    - Better response data collection
    - Increased timeout tolerances
    - Automatic retry with backoff

## 🤔 FAQ
* Q: How many channels are supported?
    - **A:** 
        - Up to 16 channels with bank switching (CH0-CH7 and CH8-CH15).
        - 2TC: 2 channels with dual CJT sensors
        - 6TC: 6 channels with dual CJT sensors

* Q: What thermocouple types are supported?
    - **A:** J,K,T,E,N,B,R,S with appropriate gain factors (G=32/64/128).

* Q: What's the difference between CJT1 and CJT2?
    - **A:** 
        - CJT1: Primary cold junction reference (all devices)
        - CJT2: Secondary reference for temperature comparison (2TC/6TC only)
        - CJT Difference: Absolute difference between CJT1 and CJT2 readings

* Q:  How do I know which device is connected?
    - **A:** The tool auto-detects and displays:
        - Product name (2A4TC/2TC/6TC)
        - Channel count
        - OS version
        - Shows/hides CJT2 panels automatically

* Q:   Why are some CJT panels hidden?
    - **A:** CJT2 and CJT Difference panels are only visible for 2TC and 6TC devices.

## 🔄 Version History
#### v1.1 (Current)
    - ✅ Added 2TC and 6TC device support
    - ✅ Enhanced CJT monitoring with dual sensors
    - ✅ Improved communication reliability
    - ✅ Dynamic UI adaptation
    - ✅ Fixed response buffering issues
#### v1.0 (Legacy)
    - 2A4TC device support only
    - Single CJT monitoring
    - Basic communication protocol

## 📞 Support
* For additional assistance:
    - Email: newmail@xyz.com
    - Contact: XXXXX XXXXX
    - NEW: Refer to troubleshooting section for common v2.0 issues


