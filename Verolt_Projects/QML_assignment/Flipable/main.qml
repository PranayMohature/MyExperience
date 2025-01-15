import QtQuick

Window {
    width: 400
    height: 400
    visible: true
    title: qsTr("Hello World")

    Flipable{
        id:flip
        anchors.centerIn: parent
        property bool flipped:false


        front:Rectangle{
            id:rect1
            width:100
            height:100
            anchors.centerIn: parent
            color:"red"
            MouseArea{
                anchors.fill:parent
                onClicked: {
                    flip.flipped=!flip.flipped
                }
            }
        }
        back:Rectangle{
            id:rect2
            width:100
            height:100
            anchors.centerIn: parent
            color:"green"
            MouseArea{
                anchors.fill:parent
                onClicked: {
                    flip.flipped=!flip.flipped
                }
            }
        }

        transform:Rotation{
            axis.x:1;axis.y:0;axis.z:0
            angle:flip.flipped ? 180:0

            Behavior on angle{
                NumberAnimation{
                    duration: 500
                }
            }

        }

    }
}
