#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>
#include <QTimer>
#include <QMap>
// #include <QPushButton>
// #include <QRandomGenerator>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCalibrationButtonClicked();
    void onAttachClicked();
    void updateADCValues();

private:
    Ui::MainWindow *ui;
    QSerialPort *serial_;
    QByteArray serialBuffer_;
    QTimer *adcTimer_;
    int totalChannels_;
    QMap<quint8, bool> calPermissions_;
    // QPushButton* testButton_;
    // bool testMode_ ;
    int attachRetryCount_;
    quint8 lastCommand_;
    quint8 lastFuncType_;
    quint8 lastChannel_ = 0;
    quint8 sequenceNumber_ = 0;
    quint8 productType_;

    // Core functions
    void debugCheckWidgets();
    bool waitForResponse(int timeout = 1000);
    void sendCommand(quint8 cmd, quint8 funcType = 0, quint8 channel = 0, const QByteArray &payload = QByteArray());
    void sendAttachCommand();
    void sendCalibrationStatusCommand();
    void sendCalReadCommand(quint8 funcType, quint8 channel);
    void sendCalWriteCommand(quint8 calType, quint16 value);
    void sendADCReadCommand(quint8 readType);

    // Response processors
    bool processAttachResponse(const QByteArray &data);
    void processCalibrationStatusResponse(const QByteArray &data);
    void processCalReadResponse(const QByteArray &data);
    void processADCResponse(const QByteArray &data);

    // Helpers
    quint8 calculateChecksum(const QByteArray &packet);
    void enableChannelWidgets(quint8 count);
    void readAllCalibrationValues();
    void showStatusMessage(const QString &message);
    void logSentData(const QByteArray &packet, quint8 cmd, quint8 funcType, quint8 channel);
    void updateChannelValue(quint8 channel, quint16 value, bool isCalibrated);
    void logReceivedData(const QByteArray &data);
    QString formatHex(const QByteArray &data);

    // // // Simulation
    void simulateDeviceResponses();
    void simulateADCValues();
    void simulateButtonStatus();
    void simulateOffsetGainValues();
    void simulateCJTComparisonTest();

};

#endif // MAINWINDOW_H
