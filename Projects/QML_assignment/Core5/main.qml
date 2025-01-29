// import QtQuick 2.0



// ListView {
//     id:li
//     width: 300
//     height: 200
//     model: _MyModel
//     delegate: Rectangle {
//         color: Qt.rgba(0.9,0.9,0.9)
//         height: childrenRect.height
//         width: li.width

//         Image {
//             id: image
//             source: model.flag
//             width: 64
//             height: 64
//             fillMode: Image.PreserveAspectFit

//             anchors { left:parent.left }
//         }
//         Text {
//             text: model.name + "\n" +"population: " + model.price.toFixed(3) + " mill."
//             anchors { left:image.right; verticalCenter: image.verticalCenter; leftMargin: 5 }
//         }
//         // MouseArea {
//         //     anchors.fill: parent
//         //     acceptedButtons: Qt.LeftButton | Qt.RightButton
//         //     onClicked: {
//         //         if (mouse.button === Qt.LeftButton) {
//         //             _MyModel.duplicateData(model.index);
//         //         } else if (mouse.button === Qt.RightButton) {
//         //             _MyModel.removeData(model.index);
//         //         }
//         //     }
//         // }
//     }
// }
///////////////////////////////////////////////////////////////
import QtQuick
import QtQuick.Controls
import Reciever 1.2

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    Recieve{
        id:rm
    }

    ListView{
        id:li
        anchors.fill:parent
        model:rm
        delegate: Item{
            width:li.width
            Row{
                TextField{
                    id:txt1
                    width:parent.width-50
                    height:50
                    text:model.display
                    onTextChanged: {
                        rm.updateData(index, txt1.text);
                    }
                }
                Button{
                    id:btn
                    text:"Remove"
                    width:100
                    height:50
                    onClicked: rm.remove(index)
                }
            }
        }
    }

    TextField{
        id:txt2
        width:parent.width-50
        height:50
        anchors.bottom:btn2.top
    }
    Button{
        id:btn2
        text:"Add"
        width:100
        height:50
        anchors.bottom:parent.bottom
        onClicked:rm.add(txt2.text)
    }

}
