import QtQuick
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")
    flags: Qt.FramelessWindowHint
    color: "transparent"


    background: Rectangle {
        radius: 100
        color: "white"
    }
}
