import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import Qt5Compat.GraphicalEffects

Window {
    id: root
    width: 640
    height: 480
    visible: true
    title: qsTr("Masked Window")
    color: "transparent"
    flags: Qt.FramelessWindowHint

    Rectangle {
        id: homeScreenImage
        anchors.fill: parent
        visible: false
        border.color:"red"
    }

    ShaderEffectSource {
        id: windowSource
        sourceItem: homeScreenImage
        live: true
    }

    OpacityMask {
        anchors.fill: parent
        source: windowSource
        maskSource: homeScreenImage
        layer.enabled: true
        layer.effect: OpacityMask {
            maskSource: maskSource
        }
    }
}



// import QtQuick
// import QtQuick.Window 2.15
// import QtQuick.Controls 2.15
// import Qt5Compat.GraphicalEffects

// Window {
//     id: start
//     width: 640
//     height: 480
//     visible: true
//     title: qsTr("Hello World")
//     flags: Qt.FramelessWindowHint

//     Rectangle {
//         id: rectang
//         anchors.fill: parent
//         color: "lightblue"
//         radius: 50
//         border.color: "red"
//     }

//     Item {
//         id: maskedWindow
//         anchors.fill: parent

//         ShaderEffectSource {
//             id: windowSource
//             sourceItem: start
//             live: true
//         }

//         OpacityMask {
//             anchors.fill: maskedWindow
//             source: windowSource
//             maskSource: rectang
//         }
//     }
// }
