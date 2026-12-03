#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSerialPortInfo>
#include <QMessageBox>
#include <QTimer>
#include <QThread>
// #include <QPushButton>
// #include <QRandomGenerator>

const quint8 CALIBRATION_CMD = 0x0D;
const quint8 ATTACH_CMD = 0x05;
const quint8 ADC_READ_CMD = 0x08;

// NEW: Product type constants
const quint8 PRODUCT_2A4TC = 0x08;
const quint8 PRODUCT_2TC = 0x02;
const quint8 PRODUCT_6TC = 0x03;

//test
//quint16 cjtBaseValue = QRandomGenerator::global()->bounded(2000, 3000);

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , serial_(new QSerialPort(this))
    , totalChannels_(0)
    //, testMode_(false)
    , attachRetryCount_(0)
    , lastCommand_(0xFF)
    , lastFuncType_(0xFF)
    , sequenceNumber_(0)
    , productType_(0x00)
{
    ui->setupUi(this);

    adcTimer_ = new QTimer(this);
    enableChannelWidgets(8);
    connect(adcTimer_, &QTimer::timeout, this, &MainWindow::updateADCValues);
    connect(ui->btnAttach, &QPushButton::clicked, this, &MainWindow::onAttachClicked);

    // Connect calibration buttons
    const QList<QPushButton*> calButtons = {
        ui->btnCJTOffset, ui->btnCJTGain32Offset, ui->btnTCGain32,
        ui->btnCJTGain64Offset, ui->btnTCGain64,
        ui->btnCJTGain128Offset, ui->btnTCGain128
    };
    for (auto btn : calButtons) {
        connect(btn, &QPushButton::clicked, this, &MainWindow::onCalibrationButtonClicked);
    }

    // Populate COM ports
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        ui->comboPort->addItem(info.portName());
    }

    // Initialize calibration permissions
    for (quint8 i = 0; i < 7; ++i) {
        calPermissions_[i] = false;
    }

    // NEW: Initially hide CJT2 and CJT3 group boxes
    ui->groupBoxCJT2->setVisible(false);
    ui->groupBoxCJT3->setVisible(false);

    // // //=============================================================================================
    // testButton_ = new QPushButton("Enable Test Mode", this);
    // testButton_->setCheckable(true);
    // connect(testButton_, &QPushButton::toggled, [this](bool checked) {
    //     testMode_ = checked;
    //     testButton_->setText(checked ? "Disable Mode" : "Enable Mode");
    //     if (checked) simulateDeviceResponses();
    // });
    // ui->statusBar->addPermanentWidget(testButton_);

    // QPushButton* simButtonStatusBtn = new QPushButton("SIM: Button Status", this);
    // connect(simButtonStatusBtn, &QPushButton::clicked, this, &MainWindow::simulateButtonStatus);
    // ui->statusBar->addPermanentWidget(simButtonStatusBtn);

    // QPushButton* simOffsetGainBtn = new QPushButton("SIM: Offset/Gain", this);
    // connect(simOffsetGainBtn, &QPushButton::clicked, this, &MainWindow::simulateOffsetGainValues);
    // ui->statusBar->addPermanentWidget(simOffsetGainBtn);

    // // NEW: Add CJT comparison test button
    // QPushButton* simCJTTestBtn = new QPushButton("SIM: CJT Test", this);
    // connect(simCJTTestBtn, &QPushButton::clicked, this, &MainWindow::simulateCJTComparisonTest);
    // ui->statusBar->addPermanentWidget(simCJTTestBtn);

    // // //================================================================================================
}

void MainWindow::onAttachClicked()
{
    QString portName = ui->comboPort->currentText();
    if (portName.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a COM port.");
        return;
    }

    serial_->close();
    serial_->setPortName(portName);
    serial_->setBaudRate(QSerialPort::Baud38400);
    serial_->setParity(QSerialPort::EvenParity);
    serial_->setDataBits(QSerialPort::Data8);
    serial_->setStopBits(QSerialPort::OneStop);

    if (!serial_->open(QIODevice::ReadWrite)) {
        QMessageBox::critical(this, "Error", "Failed to open COM port.");
        return;
    }

    serial_->clear();
    QThread::msleep(200);

    serialBuffer_.clear();
    attachRetryCount_ = 0;
    bool attachSuccess = false;

    while (attachRetryCount_ < 3 && !attachSuccess) {
        sendAttachCommand();

        if (waitForResponse(1500)) {
            attachSuccess = true;
        }
        attachRetryCount_++;
    }
    if (!attachSuccess) {
        QMessageBox::critical(this, "Error", "Attach failed after 3 attempts."
                                             "Received: " + formatHex(serial_->readAll()));
        serial_->close();
        return;
    }

    sendCalibrationStatusCommand();
    waitForResponse(1000);

    for (int ch = 0; ch < totalChannels_; ch++) {
        // Read offsets
        sendCalReadCommand(0x01, ch);
        if (waitForResponse(500)) {
            processCalReadResponse(serial_->readAll());
        }

        // Read gains
        sendCalReadCommand(0x02, ch);
        if (waitForResponse(500)) {
            processCalReadResponse(serial_->readAll());
        }
    }
    adcTimer_->start(500);
}

bool MainWindow::waitForResponse(int timeout)
{
    if (serial_->waitForReadyRead(timeout)) {
        QThread::msleep(100);

        QByteArray response = serial_->readAll();
        while (serial_->waitForReadyRead(50)) {
            response += serial_->readAll();
        }

        logReceivedData(response);

        switch (lastCommand_) {
        case ATTACH_CMD:
            return processAttachResponse(response);
        case CALIBRATION_CMD:
            if (lastFuncType_ == 0x00) {
                processCalibrationStatusResponse(response);
            } else {
                processCalReadResponse(response);
            }
            return true;
        case ADC_READ_CMD:
            processADCResponse(response);
            return true;
        default:
            return false;
        }
    }
    return false;
}

void MainWindow::readAllCalibrationValues()
{
    for (int ch = 0; ch < totalChannels_; ch++) {

        // Offset Read
        sendCalReadCommand(0x01, ch);
        if (waitForResponse(500)) {
            QByteArray response = serial_->readAll();
            qDebug() << "Offset Response:" << formatHex(response);
            processCalReadResponse(response);
        }

        // Gain Read
        sendCalReadCommand(0x02, ch);
        if (waitForResponse(500)) {
            QByteArray response = serial_->readAll();
            qDebug() << "Gain Response:" << formatHex(response);
            processCalReadResponse(response);
        }
    }
}

void MainWindow::onCalibrationButtonClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn || !serial_->isOpen()) return;

    static const QHash<QString, quint8> kCalTypes = {
        {"btnCJTOffset", 0x00}, {"btnCJTGain32Offset", 0x01},
        {"btnTCGain32", 0x02}, {"btnCJTGain64Offset", 0x03},
        {"btnTCGain64", 0x04}, {"btnCJTGain128Offset", 0x05},
        {"btnTCGain128", 0x06}
    };

    quint8 calType = kCalTypes.value(btn->objectName(), 0xFF);
    if (calType == 0xFF) return;

    quint16 calValue = 0;
    if (calType == 0x00) calValue = 0x7FFF;
    else if (calType % 2 == 1) calValue = 0x4000;
    else calValue = 0x8000;

    sendCalWriteCommand(calType, calValue);

    if (waitForResponse(1000)) {
        QByteArray response = serial_->readAll();
        if (response.isEmpty() || static_cast<quint8>(response[0]) != 0xAA) {
            if (!response.isEmpty() && static_cast<quint8>(response[0]) == 0x55) {
                qWarning() << "Calibration failed (NACK)";
                return;
            }
        }

        sendCalibrationStatusCommand();
        waitForResponse(300);

        for (int ch = 0; ch < totalChannels_; ch++) {
            sendCalReadCommand(0x01, ch); waitForResponse(300);  // Offsets
            sendCalReadCommand(0x02, ch); waitForResponse(300);  // Gains
        }
        updateADCValues();
    }
}


void MainWindow::sendCommand(quint8 cmd, quint8 funcType, quint8 channel, const QByteArray &payload)
{
    // // //==========================================================================
    // if (testMode_) {
    //     qDebug() << "[TEST] Command:" << QString("0x%1").arg(cmd, 2, 16, QChar('0'));
    //     return;
    // }
    // // //==========================================================================

    if (payload.size() > 32) {
        qCritical() << "Payload exceeds maximum size (32 bytes)";
        return;
    }

    lastCommand_ = cmd;
    lastFuncType_ = funcType;

    QByteArray packet;
    packet.append(static_cast<char>(cmd));
    packet.append(sequenceNumber_++);

    // CALIBRATION COMMAND (0x0D)
    if (cmd == CALIBRATION_CMD) {
        packet.append(static_cast<char>(0x03));

        if (funcType > 0x06) {
            qCritical() << "Invalid calibration function type";                 // Validate function types
            return;
        }
        packet.append(static_cast<char>(funcType));

        // Handle channel based on function type
        if (funcType == 0x00 || funcType == 0x03) {
            packet.append(static_cast<char>(0xFF));
        } else {
            packet.append(static_cast<char>(channel + 1));
        }

        packet.append(funcType == 0x03 ? static_cast<char>(channel) : static_cast<char>(0xFF));
    }
    // ATTACH COMMAND (0x05)
    else if (cmd == ATTACH_CMD) {
        packet.append(static_cast<char>(0x00));
    }
    // ADC READ (0x08)- UPDATED: Support new function types 6,7,8
    else if (cmd == ADC_READ_CMD) {
        packet.append(static_cast<char>(0x01));
        packet.append(static_cast<char>(funcType));
    }

    if (!payload.isEmpty()) {
        packet.append(payload);
    }

    packet.append(calculateChecksum(packet));
    serial_->write(packet);
    logSentData(packet, cmd, funcType, channel);
}

void MainWindow::sendAttachCommand()
{
    sendCommand(0x05);                                                                          // CMD_#05
}

void MainWindow::sendCalibrationStatusCommand()
{
    sendCommand(CALIBRATION_CMD, 0x00);                                                         // CMD_0x0D, FUNC TYPE_0x00
}

void MainWindow::sendCalReadCommand(quint8 funcType, quint8 channel)
{
    lastChannel_ = channel;
    sendCommand(CALIBRATION_CMD, funcType, channel);                                            // CMD_0x0D
}


void MainWindow::sendCalWriteCommand(quint8 calType, quint16 value)
{
    Q_UNUSED(value);
    // Validate calibration type
    if (calType > 0x06) {
        qWarning() << "Invalid calibration type:" << calType;
        return;
    }

    QByteArray packet;
    packet.append(static_cast<char>(CALIBRATION_CMD));  // 0x0D
    packet.append(sequenceNumber_++);                   // Sequence
    packet.append(static_cast<char>(0x03));             // Payload length
    packet.append(static_cast<char>(0x03));             // Function type (write)
    packet.append(static_cast<char>(0xFF));             // All channels
    packet.append(static_cast<char>(calType));          // Calibration type
    packet.append(calculateChecksum(packet));           // Checksum

    serial_->write(packet);
    logSentData(packet, CALIBRATION_CMD, 0x03, 0xFF);                                     // FUNC TYPE_0x03
}

void MainWindow::sendADCReadCommand(quint8 readType)
{
    sendCommand(0x08, readType);                                                                // CMD_#08
}

quint8 MainWindow::calculateChecksum(const QByteArray &packet)
{
    quint16 sum = 0;
    for (char byte : packet)
        sum += static_cast<quint8>(byte);
    return sum & 0xFF;
}


bool MainWindow::processAttachResponse(const QByteArray &data)
{
    qDebug() << "Processing Attach Response:" << formatHex(data);

    if (data.size() < 4) {
        qWarning() << "Attach failed: Response too short";
        return false;
    }

    if (static_cast<quint8>(data[0]) != 0xAA) {
        qWarning() << "Attach failed: No ACK received";
        return false;
    }

    quint8 productType = static_cast<quint8>(data[2]);
    productType_ = productType;
    QString productName;
    switch (productType) {
    case PRODUCT_2A4TC:
        productName = "2A4TC";
        break;
    case PRODUCT_2TC:    // NEW
        productName = "2TC";
        break;
    case PRODUCT_6TC:    // NEW
        productName = "6TC";
        break;
    default:
        productName = QString("0x%1").arg(productType, 2, 16, QChar('0')).toUpper();
        break;
    }

    // Validate supported product types
    if (productType != PRODUCT_2A4TC && productType != PRODUCT_2TC && productType != PRODUCT_6TC) {
        qWarning() << "Attach failed: Unsupported product type" << QString::number(productType, 16);
        return false;
    }

    double osVersion = static_cast<quint8>(data[1]) / 10.0;
    totalChannels_ = static_cast<quint8>(data[3]);
    enableChannelWidgets(totalChannels_);
    ui->lineEditOSVersion->setText(QString::number(osVersion, 'f', 1));
    ui->lineEditProduct->setText(productName);

    // NEW: Show/hide CJT group boxes based on product type
    bool showCJT2 = (productType == PRODUCT_2TC || productType == PRODUCT_6TC);
    ui->groupBoxCJT2->setVisible(showCJT2);
    ui->groupBoxCJT3->setVisible(showCJT2);

    ui->lineEditTotalCH->setText(QString::number(totalChannels_));
    return true;
}

void MainWindow::processCalibrationStatusResponse(const QByteArray &data)
{
    qDebug() << "Processing Calibration Status:" << formatHex(data);
    if (data.size() < 4) return;

    quint16 status = (static_cast<quint8>(data.at(2)) << 8) | static_cast<quint8>(data.at(3));

    // Update all 7 permission
    calPermissions_[0x00] = status & 0x0001;                                                   // CJT_OFFSET (Bit 0)
    calPermissions_[0x01] = status & 0x0002;                                                   // GAIN32_OFFSET (Bit 1)
    calPermissions_[0x02] = status & 0x0004;                                                   // GAIN32_GAIN (Bit 2)
    calPermissions_[0x03] = status & 0x0008;                                                   // GAIN64_OFFSET (Bit 3)
    calPermissions_[0x04] = status & 0x0010;                                                   // GAIN64_GAIN (Bit 4)
    calPermissions_[0x05] = status & 0x0020;                                                   // GAIN128_OFFSET (Bit 5)
    calPermissions_[0x06] = status & 0x0040;                                                   // GAIN128_GAIN (Bit 6)

    ui->btnCJTOffset->setEnabled(calPermissions_[0x00]);
    ui->btnCJTGain32Offset->setEnabled(calPermissions_[0x01]);
    ui->btnTCGain32->setEnabled(calPermissions_[0x02]);
    ui->btnCJTGain64Offset->setEnabled(calPermissions_[0x03]);
    ui->btnTCGain64->setEnabled(calPermissions_[0x04]);
    ui->btnCJTGain128Offset->setEnabled(calPermissions_[0x05]);
    ui->btnTCGain128->setEnabled(calPermissions_[0x06]);

    adcTimer_->start(500);
}

void MainWindow::processCalReadResponse(const QByteArray &data)
{
    qDebug() << "=== Processing Cal Read Response ===";
    qDebug() << "CAL data size:" << data.size();

    if (data.size() != 18) {
        return;
    }

    static const QMap<QString, quint8> kGainFactors = {
        {"J", 32}, {"K", 32}, {"T", 128}, {"E", 32},
        {"N", 64}, {"B", 128}, {"R", 128}, {"S", 128}
    };

    quint8 channel = lastChannel_;
    if (channel >= totalChannels_) return;

    static const QStringList thermocoupleTypes = {"J", "K", "T", "E", "N", "B", "R", "S"};
    for (int i = 0; i < thermocoupleTypes.size(); i++) {
        QString type = thermocoupleTypes[i];
        int pos = 2 + i * 2;
        quint16 value = (static_cast<quint8>(data[pos]) << 8) | static_cast<quint8>(data[pos+1]);

        QString fieldType = (lastFuncType_ == 0x01) ? "Offset" : "Gain";
        QString targetName = QString("lineCH%1Type%2%3").arg(channel).arg(type, fieldType);

        if (QLineEdit* target = findChild<QLineEdit*>(targetName)) {
            target->setText(QString::number(value));

            if (fieldType == "Gain") {
                if (QLabel* gainLabel = findChild<QLabel*>(targetName + "Factor")) {
                    gainLabel->setText(QString("G=%1").arg(kGainFactors[type]));
                }
            }
        }
    }
}

void MainWindow::processADCResponse(const QByteArray &data) {
    qDebug() << "=== Processing ADC Response ===";

    // UPDATED: Support new CJT function types (0,1,6,7,8)
    if ((lastFuncType_ == 0 || lastFuncType_ == 1 || lastFuncType_ == 6 || lastFuncType_ == 7 || lastFuncType_ == 8)) {
        if (data.size() != 4) {
            return;
        }

        quint16 value = (static_cast<quint8>(data[2]) << 8) | static_cast<quint8>(data[3]);
        switch (lastFuncType_) {
        case 0: // CJT1 Raw
            if (ui->lineCJTCurrent) {
                ui->lineCJTCurrent->setText(QString::number(value));
                ui->lineCJTCurrent->setStyleSheet("color: blue;");
                qDebug() << "Updated CJT1 Current:" << value;
            }
            break;
        case 1: // CJT1 Calibrated
            if (ui->lineCJTCalibrated) {
                ui->lineCJTCalibrated->setText(QString::number(value));
                ui->lineCJTCalibrated->setStyleSheet("color: red;");
                qDebug() << "Updated CJT1 Calibrated:" << value;
            }
            break;
        case 6: // CJT2 Raw - NEW
            if (ui->lineCJTCurrent2) {
                ui->lineCJTCurrent2->setText(QString::number(value));
                ui->lineCJTCurrent2->setStyleSheet("color: blue;");
                qDebug() << "Updated CJT2 Current:" << value;
            }
            break;
        case 7: // CJT2 Calibrated - NEW
            if (ui->lineCJTCalibrated2) {
                ui->lineCJTCalibrated2->setText(QString::number(value));
                ui->lineCJTCalibrated2->setStyleSheet("color: red;");
                qDebug() << "Updated CJT2 Calibrated:" << value;
            }
            break;
        case 8: // CJT Difference - NEW
            if (ui->lineCJTCurrent3) {
                ui->lineCJTCurrent3->setText(QString::number(value));
                ui->lineCJTCurrent3->setStyleSheet("color: green;");
                qDebug() << "Updated CJT Difference:" << value;
            }
            break;
        }
        return;
    }

    if (data.size() != 18) {
        return;
    }

    bool isCalibrated = (lastFuncType_ % 2 == 1);
    quint8 channel_offset = static_cast<quint8>(data[1]);

    if (lastFuncType_ == 4 || lastFuncType_ == 5) {
        channel_offset = 8;
    }
    for (int i = 0; i < 8; i++) {
        int ch = channel_offset + i;
        if (ch >= totalChannels_) {
            break;
        }

        int pos = 2 + i * 2;
        quint16 value = (static_cast<quint8>(data[pos]) << 8) | static_cast<quint8>(data[pos+1]);

        QString valueName = isCalibrated ? "Calibrated" : "Raw";
        QString targetName = QString("lineCH%1%2").arg(ch).arg(valueName);

        if (QLineEdit* target = findChild<QLineEdit*>(targetName)) {
            target->setText(QString::number(value));
            target->setStyleSheet(isCalibrated ? "color: red;" : "color: blue;");
            qDebug() << "Updated" << targetName << "=" << value;
        }
    }
}

void MainWindow::updateADCValues()
{
    if (!serial_->isOpen()) return;

    static quint8 readPhase = 0;
    // UPDATED: Enhanced read phases to support new CJT types for 2TC/6TC products
    switch (readPhase) {
    // CJT Raw/cal (4 bytes)
    case 0: sendADCReadCommand(0);
        if (waitForResponse(300)) {
            processADCResponse(serial_->readAll());
        }
        break;
    case 1: sendADCReadCommand(1);
        if (waitForResponse(300)) {
            processADCResponse(serial_->readAll());
        }
        break;

    case 2:
        if (productType_ == PRODUCT_2TC || productType_ == PRODUCT_6TC) {
            sendADCReadCommand(6); // CJT2 Raw
            if (waitForResponse(300)) {
                processADCResponse(serial_->readAll());
            }
        }
        break;
    case 3:
        if (productType_ == PRODUCT_2TC || productType_ == PRODUCT_6TC) {
            sendADCReadCommand(7); // CJT2 Calibrated
            if (waitForResponse(300)) {
                processADCResponse(serial_->readAll());
            }
        }
        break;
    case 4:
        if (productType_ == PRODUCT_2TC || productType_ == PRODUCT_6TC) {
            sendADCReadCommand(8); // CJT Difference
            if (waitForResponse(300)) {
                processADCResponse(serial_->readAll());
            }
        }
        break;

    // CH0-7 Raw/cal (18 bytes)
    case 5: sendADCReadCommand(2);
        if (waitForResponse(300)) {
            processADCResponse(serial_->readAll());
        }
        break;
    case 6: sendADCReadCommand(3);
        if (waitForResponse(300)) {
            processADCResponse(serial_->readAll());
        }
        break;

    // CH8-15 Raw (18 bytes)
    case 7:
        if (totalChannels_ > 8) {
            sendADCReadCommand(4);
        }
        if (waitForResponse(300)) {
            processADCResponse(serial_->readAll());
        }
        break;
    case 8:
        if (totalChannels_ > 8) {
            sendADCReadCommand(5);
        }
        if (waitForResponse(300)) {
            processADCResponse(serial_->readAll());
        }
        break;
    }

    // UPDATED: Adjust read phase cycling based on product type and channel count
    quint8 maxPhase;
    if (productType_ == PRODUCT_2TC || productType_ == PRODUCT_6TC) {
        maxPhase = (totalChannels_ <= 8) ? 9 : 9; // Fixed 9 phases for 2TC/6TC
    } else {
        maxPhase = (totalChannels_ <= 8) ? 4 : 6; // Original logic for 2A4TC
    }
    readPhase = (readPhase + 1) % maxPhase;
}

void MainWindow::enableChannelWidgets(quint8 count)
{

    quint8 channelsToShow = qMin(count, static_cast<quint8>(16));
    qDebug() << "Enabling" << channelsToShow << "channel widgets";

    for (int i = 0; i < 16; ++i) {
        QString groupName = QString("groupBoxCH%1").arg(i);
        if (QGroupBox* group = findChild<QGroupBox*>(groupName)) {
            group->setVisible(i < channelsToShow);
        }
    }

    const QStringList thermocoupleTypes = {"J", "K", "T", "E", "N", "B", "R", "S"};

    for (int i = 0; i < channelsToShow; i++) {
        // Raw/Calibrated values
        if (QLineEdit* raw = findChild<QLineEdit*>(QString("lineCH%1Raw").arg(i))) {
            raw->setText("0");
        }
        if (QLineEdit* cal = findChild<QLineEdit*>(QString("lineCH%1Calibrated").arg(i))) {
            cal->setText("0");
        }

        // Thermocouple offsets/gains
        foreach (const QString &type, thermocoupleTypes) {
            if (QLineEdit* offset = findChild<QLineEdit*>(QString("lineCH%1Type%2Offset").arg(i).arg(type))) {
                offset->setText("0");
                offset->setMinimumWidth(95);
                offset->setAlignment(Qt::AlignRight);
            }
            if (QLineEdit* gain = findChild<QLineEdit*>(QString("lineCH%1Type%2Gain").arg(i).arg(type))) {
                gain->setText("0");
                gain->setMinimumWidth(95);
                gain->setAlignment(Qt::AlignRight);
            }
        }
    }

    this->adjustSize();
}
void MainWindow::updateChannelValue(quint8 channel, quint16 value, bool isCalibrated)
{
    if (channel >= totalChannels_) return;

    QString chPrefix = QString("CH%1").arg(channel);
    QLineEdit* target = nullptr;

    if (isCalibrated) {
        target = findChild<QLineEdit*>(QString("lineCH%1Calibrated").arg(chPrefix));
    } else {
        target = findChild<QLineEdit*>(QString("lineCH%1Raw").arg(chPrefix));
    }

    if (target) {
        target->setText(QString::number(value));
        target->setStyleSheet(isCalibrated ? "color: red;" : "color: blue;");
    }
}

void MainWindow::showStatusMessage(const QString &message)
{
    ui->statusBar->showMessage(message, 2000);
}

QString MainWindow::formatHex(const QByteArray &data)
{
    QStringList hexBytes;
    for (char byte : data) {
        hexBytes.append(QString("%1").arg(static_cast<quint8>(byte), 2, 16, QChar('0')).toUpper());
    }
    return "[" + hexBytes.join(" ") + "]";
}

void MainWindow::logSentData(const QByteArray &packet, quint8 cmd, quint8 funcType, quint8 channel)
{
    QString log = QString("SEND: CMD=0x%1, Func=0x%3, Ch=%4, Data=%5")
    .arg(cmd, 2, 16, QChar('0'))
    .arg(funcType, 2, 16, QChar('0'))
    .arg(channel)
    .arg(formatHex(packet));

    qDebug() << log;
    ui->statusBar->showMessage(log, 3000);
}

void MainWindow::logReceivedData(const QByteArray &data)
{
    QString log = QString("RECV: %1").arg(formatHex(data));

    if (data.size() >= 1) {
        quint8 firstByte = static_cast<quint8>(data[0]);
        if (firstByte == 0xAA) {
            log += " (ACK)";

            if (lastCommand_ == ATTACH_CMD) log += " [ATTACH RESPONSE]";
            else if (lastCommand_ == CALIBRATION_CMD) log += " [CALIBRATION RESPONSE]";
            else if (lastCommand_ == ADC_READ_CMD) log += " [ADC RESPONSE]";
        } else if (firstByte == 0x55) {
            log += " (NACK)";
        }
    }

    if (lastCommand_ != 0xFF) {
        log += QString(" [CMD=0x%1]").arg(lastCommand_, 2, 16, QChar('0'));

        if (lastFuncType_ != 0xFF) {
            log += QString(" [FUNC=0x%1]").arg(lastFuncType_, 2, 16, QChar('0'));
        }
    }
    qDebug() << log;
}


// // //=================================simulation=============================================//

// void MainWindow::simulateDeviceResponses()
// {
//     if (!testMode_) return;

//     // Test different product types - rotate through them
//     static quint8 testProductIndex = 0;
//     quint8 testProducts[] = {PRODUCT_2A4TC, PRODUCT_2TC, PRODUCT_6TC};
//     quint8 currentProduct = testProducts[testProductIndex];

//     // Set channels based on product type
//     if (currentProduct == PRODUCT_2A4TC) {
//         totalChannels_ = 4;
//     } else if (currentProduct == PRODUCT_2TC) {
//         totalChannels_ = 2;
//     } else if (currentProduct == PRODUCT_6TC) {
//         totalChannels_ = 6;
//     }

//     ui->lineEditTotalCH->setText(QString::number(totalChannels_));
//     qDebug() << "================Simulation mode ON - Product:"
//              << (currentProduct == PRODUCT_2A4TC ? "2A4TC" :
//                      currentProduct == PRODUCT_2TC ? "2TC" : "6TC")
//              << "==================";

//     enableChannelWidgets(totalChannels_);

//     // Simulate Attach response
//     QByteArray attachResponse;
//     attachResponse.append(static_cast<char>(0xAA));  // ACK
//     attachResponse.append(static_cast<char>(0x19));  // OS Version = 2.5
//     attachResponse.append(static_cast<char>(currentProduct));  // Product Type
//     attachResponse.append(static_cast<char>(totalChannels_));  // Channel count

//     lastCommand_ = 0x05;
//     logReceivedData(attachResponse);
//     processAttachResponse(attachResponse);

//     QByteArray calStatus;
//     calStatus.append(static_cast<char>(0xAA));  // ACK
//     calStatus.append(static_cast<char>(0x00));  // Reserved
//     calStatus.append(static_cast<char>(0xFF));  // All bits set (LSB)
//     calStatus.append(static_cast<char>(0x03));  // Some bits set (MSB)

//     lastCommand_ = 0x0D;  // Calibration command
//     lastFuncType_ = 0x00; // Status function
//     logReceivedData(calStatus);
//     processCalibrationStatusResponse(calStatus);

//     // Start simulated ADC updates
//     QTimer::singleShot(100, this, [this]() {
//         if (testMode_){
//             simulateADCValues();
//         }
//     });

//     QTimer* fluctuationTimer = new QTimer(this);
//     connect(fluctuationTimer, &QTimer::timeout, this, [this]() {
//         if (testMode_) {
//             simulateOffsetGainValues();
//         }
//     });
//     fluctuationTimer->start(1000);

//     // Rotate product for next test
//     testProductIndex = (testProductIndex + 1) % 3;
// }

// void MainWindow::simulateADCValues()
// {
//     if (!testMode_) return;

//     static quint8 phase = 0;
//     static quint16 cjt1Value = QRandomGenerator::global()->bounded(2000, 3000);
//     static quint16 cjt2Value = QRandomGenerator::global()->bounded(1800, 2800);

//     QByteArray command;
//     command.append(static_cast<char>(0x08));  // ADC_READ_CMD
//     command.append(static_cast<char>(0x00));  // Sequence
//     command.append(static_cast<char>(0x01));  // Payload length
//     command.append(static_cast<char>(phase)); // FuncType
//     command.append(calculateChecksum(command));

//     logSentData(command, 0x08, phase, 0);

//     QByteArray response;
//     response.append(static_cast<char>(0xAA)); // ACK
//     response.append(static_cast<char>(0x00)); // Reserved/offset

//     // NEW: Handle different CJT types for 2TC/6TC products
//     if (phase == 0 || phase == 1 || phase == 6 || phase == 7 || phase == 8) {
//         quint16 value = 0;

//         switch (phase) {
//         case 0: // CJT1 Raw
//             cjt1Value += QRandomGenerator::global()->bounded(-20, 20);
//             value = cjt1Value;
//             qDebug() << "SIM: Generating CJT1 Raw value:" << value;
//             break;
//         case 1: // CJT1 Calibrated
//             value = cjt1Value + 50; // Calibrated is typically higher
//             qDebug() << "SIM: Generating CJT1 Calibrated value:" << value;
//             break;
//         case 6: // CJT2 Raw - NEW
//             cjt2Value += QRandomGenerator::global()->bounded(-15, 15);
//             value = cjt2Value;
//             qDebug() << "SIM: Generating CJT2 Raw value:" << value;
//             break;
//         case 7: // CJT2 Calibrated - NEW
//             value = cjt2Value + 45; // Calibrated is typically higher
//             qDebug() << "SIM: Generating CJT2 Calibrated value:" << value;
//             break;
//         case 8: // CJT Difference - NEW
//             value = qAbs(cjt1Value - cjt2Value); // Absolute difference
//             qDebug() << "SIM: Generating CJT Difference value:" << value
//                      << "(CJT1:" << cjt1Value << "CJT2:" << cjt2Value << ")";
//             break;
//         }

//         response.append(static_cast<char>(value >> 8));
//         response.append(static_cast<char>(value & 0xFF));
//         lastFuncType_ = phase;
//     }
//     // Channel Readings (18 bytes)
//     else {
//         // Channel Response (18 bytes)
//         int startChannel = (phase == 2 || phase == 3) ? 0 : 8;
//         int endChannel = qMin(startChannel + 7, totalChannels_ - 1);

//         qDebug() << "SIM: Generating channels" << startChannel << "to" << endChannel
//                  << (phase % 2 ? "Calibrated" : "Raw");

//         for (int i = 0; i < 8; i++) {
//             int ch = startChannel + i;
//             quint16 value = 0;

//             if (ch <= endChannel) {
//                 value = cjt1Value + QRandomGenerator::global()->bounded(-50, 50);
//                 qDebug() << "  CH" << ch << "=" << value << QString("(0x%1)").arg(value, 4, 16, QChar('0'));
//             } else {
//                 qDebug() << "  CH" << ch << "=" << "00 (0x0000)";
//             }

//             response.append(static_cast<char>(value >> 8));
//             response.append(static_cast<char>(value & 0xFF));
//         }
//     }

//     // Ensure correct response size
//     if (phase <= 1 || phase >= 6) { // CJT responses (4 bytes)
//         while (response.size() < 4) response.append(static_cast<int>(0x00));
//     } else { // Channel responses (18 bytes)
//         while (response.size() < 18) response.append(static_cast<int>(0x00));
//     }

//     lastCommand_ = 0x08;
//     lastFuncType_ = phase;
//     logReceivedData(response);
//     processADCResponse(response);

//     // UPDATED: Enhanced phase cycling for different product types
//     quint8 maxPhase;
//     if (productType_ == PRODUCT_2TC || productType_ == PRODUCT_6TC) {
//         maxPhase = 9; // 0-8: CJT1 Raw/Cal, CJT2 Raw/Cal/Diff, CH0-7 Raw/Cal, CH8-15 Raw/Cal
//     } else {
//         maxPhase = (totalChannels_ > 8) ? 6 : 4; // Original logic for 2A4TC
//     }
//     phase = (phase + 1) % maxPhase;
// }

// void MainWindow::simulateButtonStatus()
// {
//     if (!testMode_) return;
//     static bool enabled = false;
//     enabled = !enabled;

//     ui->btnCJTOffset->setEnabled(enabled);
//     ui->btnCJTGain32Offset->setEnabled(enabled);
//     ui->btnTCGain32->setEnabled(enabled);
//     ui->btnCJTGain64Offset->setEnabled(enabled);
//     ui->btnTCGain64->setEnabled(enabled);
//     ui->btnCJTGain128Offset->setEnabled(enabled);
//     ui->btnTCGain128->setEnabled(enabled);

//     showStatusMessage(enabled ? "All calibration buttons enabled" : "All calibration buttons disabled");
// }

// void MainWindow::simulateOffsetGainValues()
// {
//     if (!testMode_) return;

//     // NEW: Log which product type we're simulating
//     QString productName = productType_ == PRODUCT_2A4TC ? "2A4TC" :
//                               productType_ == PRODUCT_2TC ? "2TC" : "6TC";
//     qDebug() << "SIM: Generating Offset/Gain values for" << productName;

//     for (int ch = 0; ch < totalChannels_; ch++) {
//         QString prefix = QString("CH%1").arg(ch);

//         // Generate random offsets (0-65535)
//         findChild<QLineEdit*>(QString("line%1TypeJOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeKOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeTOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeEOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeNOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeBOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeROffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeSOffset").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));

//         // Generate random gains (0-65535)
//         findChild<QLineEdit*>(QString("line%1TypeJGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeKGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeTGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeEGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeNGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeBGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeRGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//         findChild<QLineEdit*>(QString("line%1TypeSGain").arg(prefix))->setText(
//             QString::number(QRandomGenerator::global()->bounded(65536)));
//     }

//     // NEW: Also update CJT values to show real-time changes
//     simulateADCValues();
// }

// // NEW: Test function to specifically test 2TC/6TC CJT functionality
// void MainWindow::simulateCJTComparisonTest()
// {
//     if (!testMode_) return;

//     qDebug() << "=== SIMULATION: CJT COMPARISON TEST ===";

//     // Test CJT1 values
//     QByteArray cjt1RawResponse;
//     cjt1RawResponse.append(static_cast<char>(0xAA)); // ACK
//     cjt1RawResponse.append(static_cast<char>(0x00)); // Reserved
//     cjt1RawResponse.append(static_cast<char>(0x07)); // CJT1 Raw High
//     cjt1RawResponse.append(static_cast<char>(0xD0)); // CJT1 Raw Low (2000)

//     lastCommand_ = 0x08;
//     lastFuncType_ = 0; // CJT1 Raw
//     logReceivedData(cjt1RawResponse);
//     processADCResponse(cjt1RawResponse);

//     // Test CJT2 values (for 2TC/6TC)
//     if (productType_ == PRODUCT_2TC || productType_ == PRODUCT_6TC) {
//         QByteArray cjt2RawResponse;
//         cjt2RawResponse.append(static_cast<char>(0xAA)); // ACK
//         cjt2RawResponse.append(static_cast<char>(0x00)); // Reserved
//         cjt2RawResponse.append(static_cast<char>(0x07)); // CJT2 Raw High
//         cjt2RawResponse.append(static_cast<char>(0xE0)); // CJT2 Raw Low (2016)

//         lastCommand_ = 0x08;
//         lastFuncType_ = 6; // CJT2 Raw
//         logReceivedData(cjt2RawResponse);
//         processADCResponse(cjt2RawResponse);

//         // Test CJT Difference
//         QByteArray diffResponse;
//         diffResponse.append(static_cast<char>(0xAA)); // ACK
//         diffResponse.append(static_cast<char>(0x00)); // Reserved
//         diffResponse.append(static_cast<char>(0x00)); // Diff High (16)
//         diffResponse.append(static_cast<char>(0x10)); // Diff Low

//         lastCommand_ = 0x08;
//         lastFuncType_ = 8; // CJT Difference
//         logReceivedData(diffResponse);
//         processADCResponse(diffResponse);

//         qDebug() << "SIM: CJT1=2000, CJT2=2016, Difference=16";
//     }
// }

// // //=================================simulation=============================================//

MainWindow::~MainWindow()
{
    delete ui;
}
