# 🖥️RTDTC_CAL Tool - Code Documentation v1.1

## ➡️ Table of Contents
1. [Project Overview](##project-overview)
2. [New in V1.1](##new in V1.1)
3. [Code Architecture](##code-architecture)
4. [Core Functionality](##core-functionality)
5. [Command Protocol Implementation](##command-protocol-implementation)
6. [Key Functions Explained](##key-functions-explained)
7. [Log Flow Analysis](##log-flow-analysis)
8. [Data Structures](##data-structures)
9. [Error Handling](##error-handling)

## ⏭️ Project Overview
Industrial-grade tool for calibrating and monitoring thermocouple interfaces and PLCs with:
- 16-channel support (bank-switched)
- 7 calibration types (J/K/T/E/N/B/R/S)
- Cold Junction Temperature (CJT) monitoring
- Serial communication (38400 baud)

## 🆕 New in V1.1
#### Major Code Enhancements
- 1. **Extended Device Support**
```cpp
    // NEW: Product type constants
    const quint8 PRODUCT_2A4TC = 0x08;
    const quint8 PRODUCT_2TC = 0x02;    // NEW
    const quint8 PRODUCT_6TC = 0x03;    // NEW
```
- 2. **Enhanced CJT Monitoring System**
    - CJT1: Primary cold junction sensor
    - CJT2: Secondary sensor (2TC/6TC only)
    - CJT Difference: Real-time comparison

- 3. **Improved Communication Reliability**
    - Fixed response buffering issues
    - Enhanced timeout management
    - Robust error recovery mechanisms

## ✅ Code Architecture
```mermaid
classDiagram
    class MainWindow {
        -QSerialPort* serial_
        -quint8 sequenceNumber_
        -quint8 totalChannels_
        -quint8 productType_           // NEW: Device type tracking
        -bool calPermissions_[7]
        -bool testMode_                // Enhanced simulation
        +onAttachClicked()
        +sendCommand()
        +processADCResponse()
        +updateADCValues()
        +waitForResponse()             // ENHANCED: Robust comms
    }
    
    MainWindow --> QSerialPort: Manages
    MainWindow --> QTimer: Uses
```
## 🛠️Core Functionality
- 1. **Serial Communication**
        - Baud Rate: 38400 (8-bit, Even parity, 1 stop bit)
        - **NEW**: Robust response buffering
        - Command Types:
        ```cpp
            const quint8 CALIBRATION_CMD = 0x0D;
            const quint8 ATTACH_CMD = 0x05;
            const quint8 ADC_READ_CMD = 0x08;
        ```
- 2. **Calibration Management**
        - 7 calibration types with permission flags:
        ```cpp
            bool calPermissions_[7];  // Index 0-6 for CJT_OFFSET to GAIN128_GAIN
        ```
- 3. **Channel Handling**
        - Dynamic UI adaptation for 1-16 channels:
        ```cpp
            void enableChannelWidgets(quint8 count);
            // NEW: Auto-show/hide CJT2 panels based on productType_
        ```
## 🔨 Command Protocol Implementation
#### Packet Structure
```cpp
    void sendCommand(quint8 cmd, quint8 funcType, quint8 channel, const QByteArray &payload) {
        // Header
        packet.append(cmd);             // Command byte
        packet.append(sequenceNumber_++); // Auto-incrementing sequence
        
        // Payload handling
        if (cmd == CALIBRATION_CMD) {
            packet.append(0x03);       // Fixed payload length
            packet.append(funcType);    // Function type
            // Channel-specific logic...
        }
        // NEW: Support for extended ADC function types
        else if (cmd == ADC_READ_CMD) {
            packet.append(0x01);
            packet.append(funcType);    // Now supports 0-8
        }
        packet.append(calculateChecksum(packet));
    }
```
#### Checksum Calculation
```cpp
    quint8 calculateChecksum(const QByteArray &packet) {
        quint16 sum = 0;
        for (char byte : packet) sum += static_cast<quint8>(byte);
        return sum & 0xFF;
    }
```
## 🔑 Key Functions Explained
#### 1. Device Attachment (onAttachClicked())
![Device Attachment Diagram](img/onAttach.png)

#### 2. ADC Value Polling (updateADCValues())
- **NEW: Extended reading phases for 2TC/6TC:**
* Cycles through reading phases:
    - CJT Raw → CJT Calibrated
    - CH0-7 Raw → CH0-7 Calibrated
    - CH8-15 Raw → CH8-15 Calibrated
    - NEW phases (2TC/6TC):
    - 0: CJT1 Raw → 1: CJT1 Cal → 2: CJT2 Raw → 3: CJT2 Cal 
    - 4: CJT Diff → 5: CH0-7 Raw → 6: CH0-7 Cal → 7: CH8-15 Raw → 8: CH8-15 Cal

#### 3. Calibration Processing (processCalReadResponse())
* Handles 18-byte responses with thermocouple-specific gain factors:
    ```cpp
        static const QMap<QString, quint8> kGainFactors = {
            {"J", 32}, {"K", 32}, {"T", 128}, /*...*/ 
        };
    ```

## ⚙️ Log Flow Analysis
#### Typical Startup Sequence
```sh
    # 2A4TC Device
    1. [ATTACH] 05 00 00 05 → AA 19 08 04 (ACK, 4 channels)
    2. [CAL STATUS] 0D 01 03 00 FF FF 0F → AA 00 FF 03 
    3. [ADC POLL] 08 06 01 00 0F → AA 00 07 C5 (CJT1=1989)

    # NEW: 2TC Device  
    1. [ATTACH] 05 00 00 05 → AA 19 02 02 (ACK, 2TC, 2 channels)
    2. [CAL STATUS] 0D 01 03 00 FF FF 0F → AA 00 FF 03
    3. [ADC POLL] 08 06 01 06 15 → AA 00 0A 47 (CJT2=2631)  # NEW

    # NEW: 6TC Device
    1. [ATTACH] 05 00 00 05 → AA 19 03 06 (ACK, 6TC, 6 channels)  
    2. [CAL STATUS] 0D 01 03 00 FF FF 0F → AA 00 FF 03
    3. [ADC POLL] 08 06 01 08 17 → AA 00 00 69 (CJT Diff=105)  # NEW
```

#### Calibration Write Flow
```sh
    1. [WRITE] 0D 15 03 03 FF 01 40 00 68 → AA 00... (ACK)
    2. [AUTO-READ] 0D 16 03 01 01 FF 28 → AA 00 03 D9... (Offset values)
    # NEW: Device-specific UI updates
```
#### Error Case
```sh
    #BEFORE(V1.0):
    [PROBLEM] "RECV: [AA]" → "Attach failed: Response too short"
    [PROBLEM] "RECV: [1B 03 06]" → "Attach failed: Response too short"  
    #AFTER(V1.1):
    [FIXED] "RECV: [AA 1B 03 06]" → "Processing Attach Response: [AA 1B 03 06]"
    [SUCCESS] Product=6TC, Channels=6, OS=2.7
```
## 📃 Data Structures

|       Variable          |	 Type    |	           Description                          |
|-------------------------|----------|--------------------------------------------------|
|```sequenceNumber_```    |quint8	 | Auto-incrementing command counter                |
|```calPermissions_```	  |bool[7]   | Calibration type enable flags                    |
|```totalChannels_```	  |quint8    | Detected channel count (1-16)                    |
|```productType_```	      |quint8    | Device type (0x08=2A4TC, 0x02=2TC, 0x03=6TC)     |
|```testMode_```	      |bool      | Enhanced simulation mode                         |

## ‼️Error Handling
#### Common Scenarios
- **1.NACK Responses:**
```cpp
    if (response[0] == 0x55) {
        qWarning() << "Operation failed (NACK)";
        // NEW: Enhanced retry logic for v2.0
    }
```
- **2. Timeout Handling:**
```cpp
    // ENHANCED: Better timeout with complete response collection
    if (!serial_->waitForReadyRead(1500)) {  // Increased timeout
        showStatusMessage("Timeout waiting for response");
        // NEW: Diagnostic information
        qDebug() << "Partial data received:" << formatHex(response);
    }
```
#### Validation Checks
- Payload size ≤ 32 bytes
- Valid function types (0x00-0x06)
- Channel number bounds (0-15)
- NEW: Product type validation (0x02, 0x03, 0x08)
- NEW: Complete response verification

#### 📊 Version Compatibility: v1.1 maintains full backward compatibility while adding robust communication fixes and extended device support.

*** Documentation generated from code version: 1.1 ***