// import QtQuick 2.15
// import QtQuick.Controls 2.15
// import QtQuick.Layouts 1.1

// Window {
//     width: 629
//     height: 394
//     visible: true

//     property int currentIndex: 1
//     property int constValue: 5

//     Rectangle {
//         id: menuSwitch
//         anchors.fill: parent
//         color: "#325F62"
//         focus: true

//         RowLayout {
//             id: rowLayout
//             spacing: 10
//             anchors.horizontalCenter: parent.horizontalCenter
//             Repeater {
//                 id: repeater
//                 model: 3
//                 Rectangle {
//                     Layout.preferredWidth:menuSwitch.width * 0.011
//                     Layout.preferredHeight: constValue
//                     radius: constValue
//                     color: index === currentIndex ? "white" : "gray"
//                 }
//             }
//         }

//         Keys.onPressed: function(event) {
//             if (event.key === Qt.Key_Left) {
//                 currentIndex = (currentIndex - 1 + repeater.count) % repeater.count;
//                 updateSelection();
//             } else if (event.key === Qt.Key_Right) {
//                 currentIndex = (currentIndex + 1) % repeater.count;
//                 updateSelection();
//             }
//         }

//         Rectangle {
//             id: popupRectangle
//             width: parent.width * 0.8
//             height: parent.height / 7
//             color: "#00000000"
//             radius: constValue
//             anchors.horizontalCenter: parent.horizontalCenter
//             anchors {
//                 bottom: parent.bottom
//                 bottomMargin: constValue + 5
//             }
//             visible: true

//             RowLayout {
//                 id: menuRow
//                 anchors.fill: parent
//                 spacing: 2

//                 Repeater {
//                     model: ListModel {
//                         ListElement { source: "qrc:/navigation.png" }
//                         ListElement { source: "qrc:/home.png" }
//                         ListElement { source: "qrc:/call.png" }
//                     }
//                     delegate: Rectangle {
//                         radius: constValue
//                         color: "#00000000"
//                         Layout.preferredWidth: parent.width / 3
//                         Layout.fillWidth: true
//                         Layout.fillHeight: true

//                         Image {
//                             id: menuIcon
//                             source: model.source
//                             width: parent.width * 0.2
//                             height: parent.height * 0.5
//                             anchors.centerIn: parent
//                             scale:currentIndex === index ? 1.4 : 1.0
//                             Behavior on scale {
//                                 NumberAnimation {
//                                     duration: 200
//                                     easing.type: Easing.InOutQuad
//                                 }
//                             }
//                         }
//                     }
//                 }
//             }

//             Rectangle {
//                 id: slidingRectangle
//                 width: popupRectangle.width / 3
//                 height: menuRow.height
//                 radius: constValue
//                 color: currentIndex === 0 ? "#7BD3EA" : currentIndex === 1 ? "#AD88C6" : "#A5DD9B"
//                 anchors.verticalCenter: parent.verticalCenter
//                 x: currentIndex * (menuRow.width / 3)
//                 z: -1
//                 opacity: 0.7
//                 scale: 1.1

//                 SequentialAnimation {
//                     id: scaleAnimation
//                     running: false
//                     PropertyAnimation {
//                         target: slidingRectangle
//                         property: "scale"
//                         from: 1.1
//                         to: 0.8
//                         duration: 150
//                         easing.type: Easing.InOutQuad
//                     }
//                     PropertyAnimation {
//                         target: slidingRectangle
//                         property: "scale"
//                         from: 0.8
//                         to: 1.1
//                         duration: 150
//                         easing.type: Easing.InOutQuad
//                     }
//                 }

//                 Behavior on x {
//                     NumberAnimation {
//                         duration: 300
//                         easing.type: Easing.InOutQuad
//                     }
//                 }

//                 Behavior on color {
//                     ColorAnimation {
//                         duration: 300
//                         easing.type: Easing.InOutQuad
//                     }
//                 }
//             }
//         }

//         Component.onCompleted: {
//             if (menuRow.children.length > currentIndex) {
//                 var currentIcon = menuRow.children[currentIndex].children[0];
//                 if (currentIcon instanceof Image) {
//                     currentIcon.scale = 1.4;
//                 }
//             }
//         }

//         function updateSelection() {
//             for (var i = 0; i < repeater.count; i++) {
//                 repeater.itemAt(i).color = (i === currentIndex) ? "white" : "gray";
//             }
//             updateSlidingRect();
//         }

//         function updateSlidingRect() {
//             slidingRectangle.x = currentIndex * (menuRow.width / 3);
//             slidingRectangle.color = currentIndex === 0 ? "#7BD3EA" :
//                                                           currentIndex === 1 ? "#AD88C6" : "#A5DD9B";
//             scaleAnimation.running = false;
//             scaleAnimation.running = true;

//             for (var i = 0; i < menuRow.children.length; i++) {
//                 var child = menuRow.children[i];
//                 if (child instanceof Rectangle && child.children.length > 0) {
//                     var icon = child.children[0];
//                     if (icon instanceof Image) {
//                         if (i === currentIndex) {
//                             icon.scale = 1.4;
//                         } else {
//                             icon.scale = 1.0;
//                         }
//                     }
//                 }
//             }
//         }
//     }
// }



// import QtQuick
// import QtQuick.Controls 2.15
// import QtQuick.Layouts 1.15

// Window {
//     id: windddow
//     width: 629
//     height: 394
//     visible: true

//     property int currentIndex: 1
//     property int constValue: 5

//     Rectangle {
//         id: menuSwitch
//         anchors.fill: parent
//         color: "#325F62"
//         focus: true

//         RowLayout {
//             id: rowLayout
//             spacing: 10
//             anchors.horizontalCenter: parent.horizontalCenter
//             Repeater {
//                 id: repeater
//                 model: 3
//                 Rectangle {
//                     Layout.preferredWidth: menuSwitch.width * 0.011
//                     Layout.preferredHeight: constValue
//                     radius: constValue
//                     color: index === currentIndex ? "white" : "gray"
//                     opacity: 1
//                 }
//             }
//         }

//         Keys.onPressed: (event)=> {
//             if (event.key === Qt.Key_Left) {
//                 currentIndex = (currentIndex - 1 + repeater.count) % repeater.count;
//                 updateSelection();
//                 popupMenu.open();
//             } else if (event.key === Qt.Key_Right) {
//                 currentIndex = (currentIndex + 1) % repeater.count;
//                 updateSelection();
//                 popupMenu.open();
//             }
//         }

//         Popup {
//             id: popupMenu
//             width: windddow.width * 0.5
//             height: windddow.height / 7
//             visible: false
//             x: Math.round((parent.width - width) / 2)
//             y: Math.round(parent.height - height - 13)
//             transformOrigin: Item.Bottom

//             background: Rectangle {
//                 id: allect
//                 color: "#00000000"
//                 radius: constValue
//                 anchors.fill: parent
//                 z: -1

//                 Rectangle {
//                     id: slidingRectangle
//                     width: popupMenu.width / 3
//                     height: popupMenu.height * 0.9
//                     radius: constValue
//                     color: currentIndex === 0 ? "#7BD3EA" : currentIndex === 1 ? "#AD88C6" : "#A5DD9B"
//                     anchors.verticalCenter: parent.verticalCenter
//                     x: currentIndex * (menuRow.width / 3)
//                     z: -1
//                     opacity: 0.7
//                     scale: 1.1

//                     SequentialAnimation {
//                         id: scaleAnimation
//                         running: false
//                         PropertyAnimation {
//                             target: slidingRectangle
//                             property: "scale"
//                             from: 1.1
//                             to: 0.8
//                             duration: 150
//                             easing.type: Easing.InOutQuad
//                         }
//                         PropertyAnimation {
//                             target: slidingRectangle
//                             property: "scale"
//                             from: 0.8
//                             to: 1.1
//                             duration: 150
//                             easing.type: Easing.InOutQuad
//                         }
//                     }

//                     Behavior on x {
//                         NumberAnimation {
//                             duration: 300
//                             easing.type: Easing.InOutQuad
//                         }
//                     }

//                     Behavior on color {
//                         ColorAnimation {
//                             duration: 300
//                             easing.type: Easing.InOutQuad
//                         }
//                     }
//                 }

//                 RowLayout {
//                     id: menuRow
//                     anchors.fill: parent
//                     spacing: 2

//                     Repeater {
//                         model: ListModel {
//                             ListElement { source: "qrc:/navigation.png" }
//                             ListElement { source: "qrc:/home.png" }
//                             ListElement { source: "qrc:/call.png" }
//                         }
//                         delegate: Rectangle {
//                             radius: constValue
//                             color: "#00000000"
//                             Layout.preferredWidth: popupMenu.width / 3
//                             Layout.preferredHeight: popupMenu.height
//                             z: 0
//                             Image {
//                                 source: model.source
//                                 width: popupMenu.width * 0.06
//                                 height: popupMenu.height * 0.5
//                                 anchors.centerIn: parent
//                                 id: icon
//                                 scale: currentIndex === index ? 1.4 : 1.0

//                                 Behavior on scale {
//                                     NumberAnimation {
//                                         duration: 200
//                                         easing.type: Easing.InOutQuad
//                                     }
//                                 }
//                             }
//                         }
//                     }
//                 }
//             }

//             enter: Transition {
//                 ParallelAnimation {
//                     NumberAnimation { target: popupMenu; property: "y"; from: menuSwitch.height; to: Math.round(windddow.height-popupMenu.height); duration: 300; easing.type: Easing.InOutQuad }
//                     PropertyAnimation { target: popupMenu; property: "scale"; from: 0.0; to: 1.0; duration: 300; easing.type: Easing.InOutQuad }
//                 }
//             }

//             exit: Transition {
//                 ParallelAnimation {
//                     NumberAnimation { target: popupMenu; property: "y"; from: Math.round(windddow.height-popupMenu.height-13); to: menuSwitch.height; duration: 300; easing.type: Easing.InOutQuad }
//                     PropertyAnimation { target: popupMenu; property: "scale"; from: 1.0; to: 0.0; duration: 300; easing.type: Easing.InOutQuad }
//                 }
//             }

//             Timer {
//                 id: closeTimer
//                 interval: 3000
//                 repeat: false
//                 running: false
//                 onTriggered: {
//                     popupMenu.close();
//                     menuSwitch.resetScaling();
//                 }
//             }

//             onVisibleChanged: {
//                 if (visible) {
//                     closeTimer.start();
//                     rowLayout.opacity = 1
//                 } else {
//                     closeTimer.stop();
//                     rowLayout.opacity = 0.5
//                 }
//             }
//         }

//         Component.onCompleted: updateSelection()

//         function updateSelection() {
//             for (var i = 0; i < repeater.count; i++) {
//                 repeater.itemAt(i).color = (i === currentIndex) ? "white" : "gray";
//             }
//             updateSlidingRect();
//         }

//         function updateSlidingRect() {
//             slidingRectangle.x = currentIndex * (menuRow.width / 3);
//             slidingRectangle.color = currentIndex === 0 ? "#7BD3EA" :
//                                                           currentIndex === 1 ? "#AD88C6" : "#A5DD9B";
//             scaleAnimation.running = false;
//             scaleAnimation.running = true;

//             for (var i = 0; i < menuRow.children.length; i++) {
//                 var child = menuRow.children[i];
//                 if (child instanceof Rectangle && child.children.length > 0) {
//                     var icon = child.children[0];
//                     if (icon instanceof Image) {
//                         icon.scale = i === currentIndex ? 1.4 : 1.0;
//                     }
//                 }
//             }
//         }

//         function resetScaling() {
//             for (var i = 0; i < menuRow.children.length; i++) {
//                 var child = menuRow.children[i];
//                 if (child instanceof Rectangle && child.children.length > 0) {
//                     var icon = child.children[0];
//                     if (icon instanceof Image) {
//                         icon.scale = 1.0;
//                     }
//                 }
//             }
//             var currentChild = menuRow.children[currentIndex];
//             if (currentChild instanceof Rectangle && currentChild.children.length > 0) {
//                 var currentIcon = currentChild.children[0];
//                 if (currentIcon instanceof Image) {
//                     currentIcon.scale = 1.4;
//                 }
//             }
//         }
//     }
// }


import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    id: windddow
    width: 629
    height: 394
    visible: true

    property int currentIndex: 1
    property int constValue: 5

    Rectangle {
        id: menuSwitch
        anchors.fill: parent
        color: "#325F62"
        focus: true

        Rectangle {
            id: mainWindowsSub
            width: popupMenu.visible ? parent.width : parent.width
            height: popupMenu.visible ? parent.height / 1.32 : parent.height
            anchors.centerIn: parent
            color: "#00000000"

            border {
                width: 2
                color: "red"
            }
            Behavior on width {
                NumberAnimation { duration: 300; easing.type: Easing.InOutQuad }
            }
            Behavior on height {
                NumberAnimation { duration: 300; easing.type: Easing.InOutQuad }
            }
        }

        RowLayout {
            id: rowLayout
            spacing: 10
            anchors.horizontalCenter: parent.horizontalCenter
            Repeater {
                id: repeater
                model: 3
                Rectangle {
                    Layout.preferredWidth: menuSwitch.width * 0.011
                    Layout.preferredHeight: constValue
                    radius: constValue
                    color: index === currentIndex ? "white" : "gray"
                    opacity: 1
                }
            }
        }

        Keys.onPressed: (event) => {
            if (event.key === Qt.Key_Left) {
                currentIndex = (currentIndex - 1 + repeater.count) % repeater.count;
                updateSelection();
                popupMenu.open();
            } else if (event.key === Qt.Key_Right) {
                currentIndex = (currentIndex + 1) % repeater.count;
                updateSelection();
                popupMenu.open();
            }
        }

        Popup {
            id: popupMenu
            width: windddow.width * 0.5
            height: windddow.height / 8
            visible: false
            x: Math.round((parent.width - width) / 2)
            y: Math.round(parent.height - height - 13)
            transformOrigin: Item.Bottom

            background: Rectangle {
                id: allect
                color: "#00000000"
                radius: constValue
                anchors.fill: parent
                z: -1

                Rectangle {
                    id: slidingRectangle
                    width: popupMenu.width / 3
                    height: popupMenu.height * 0.9
                    radius: constValue
                    color: currentIndex === 0 ? "#7BD3EA" : currentIndex === 1 ? "#AD88C6" : "#A5DD9B"
                    anchors.verticalCenter: parent.verticalCenter
                    x: currentIndex * (menuRow.width / 3)
                    z: -1
                    opacity: 0.7
                    scale: 1.1

                    SequentialAnimation {
                        id: scaleAnimation
                        running: false
                        PropertyAnimation {
                            target: slidingRectangle
                            property: "scale"
                            from: 1.1
                            to: 0.8
                            duration: 150
                            easing.type: Easing.InOutQuad
                        }
                        PropertyAnimation {
                            target: slidingRectangle
                            property: "scale"
                            from: 0.8
                            to: 1.1
                            duration: 150
                            easing.type: Easing.InOutQuad
                        }
                    }

                    Behavior on x {
                        NumberAnimation {
                            duration: 300
                            easing.type: Easing.InOutQuad
                        }
                    }

                    Behavior on color {
                        ColorAnimation {
                            duration: 300
                            easing.type: Easing.InOutQuad
                        }
                    }
                }

                RowLayout {
                    id: menuRow
                    anchors.fill: parent
                    spacing: 2

                    Repeater {
                        model: ListModel {
                            ListElement { source: "qrc:/navigation.png" }
                            ListElement { source: "qrc:/home.png" }
                            ListElement { source: "qrc:/call.png" }
                        }
                        delegate: Rectangle {
                            radius: constValue
                            color: "#00000000"
                            Layout.preferredWidth: popupMenu.width / 3
                            Layout.preferredHeight: popupMenu.height
                            z: 0
                            Image {
                                source: model.source
                                width: popupMenu.width * 0.06
                                height: popupMenu.height * 0.5
                                anchors.centerIn: parent
                                id: icon
                                scale: currentIndex === index ? 1.4 : 1.0

                                Behavior on scale {
                                    NumberAnimation {
                                        duration: 200
                                        easing.type: Easing.InOutQuad
                                    }
                                }
                            }
                        }
                    }
                }
            }

            enter: Transition {
                ParallelAnimation {
                    NumberAnimation { target: popupMenu; property: "y"; from: menuSwitch.height; to: Math.round(windddow.height - popupMenu.height); duration: 300; easing.type: Easing.InOutQuad }
                    PropertyAnimation { target: popupMenu; property: "scale"; from: 0.0; to: 1.0; duration: 300; easing.type: Easing.InOutQuad }
                }
            }

            exit: Transition {
                ParallelAnimation {
                    NumberAnimation { target: popupMenu; property: "y"; from: Math.round(windddow.height - popupMenu.height - 13); to: menuSwitch.height; duration: 500; easing.type: Easing.InOutQuad }
                    PropertyAnimation { target: popupMenu; property: "scale"; from: 1.0; to: 0.0; duration: 300; easing.type: Easing.InOutQuad }
                }
            }

            Timer {
                id: closeTimer
                interval: 3500
                repeat: false
                running: false
                onTriggered: {
                    popupMenu.close();
                    menuSwitch.resetScaling();
                }
            }

            onVisibleChanged: {
                if (visible) {
                    closeTimer.start();
                    rowLayout.opacity = 1
                } else {
                    closeTimer.stop();
                    rowLayout.opacity = 0.5
                }
            }
        }

        Component.onCompleted: updateSelection()

        function updateSelection() {
            for (var i = 0; i < repeater.count; i++) {
                repeater.itemAt(i).color = (i === currentIndex) ? "white" : "gray";
            }
            updateSlidingRect();
        }

        function updateSlidingRect() {
            slidingRectangle.x = currentIndex * (menuRow.width / 3);
            slidingRectangle.color = currentIndex === 0 ? "#7BD3EA" :
                                                          currentIndex === 1 ? "#AD88C6" : "#A5DD9B";
            scaleAnimation.running = false;
            scaleAnimation.running = true;

            for (var i = 0; i < menuRow.children.length; i++) {
                var child = menuRow.children[i];
                if (child instanceof Rectangle && child.children.length > 0) {
                    var icon = child.children[0];
                    if (icon instanceof Image) {
                        icon.scale = i === currentIndex ? 1.4 : 1.0;
                    }
                }
            }
        }

        function resetScaling() {
            for (var i = 0; i < menuRow.children.length; i++) {
                var child = menuRow.children[i];
                if (child instanceof Rectangle && child.children.length > 0) {
                    var icon = child.children[0];
                    if (icon instanceof Image) {
                        icon.scale = 1.0;
                    }
                }
            }
            var currentChild = menuRow.children[currentIndex];
            if (currentChild instanceof Rectangle && currentChild.children.length > 0) {
                var currentIcon = currentChild.children[0];
                if (currentIcon instanceof Image) {
                    currentIcon.scale = 1.4;
                }
            }
        }
    }
}
