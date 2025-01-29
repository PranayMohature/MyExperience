import QtQuick
import QtQuick.Controls
import _sender 1.0

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    Sender{
        id:sender
    }

    Text{
        id:txt
        text:"Hello\nClick the Button and Increment the values from 10"
        font.pointSize:12
        anchors.centerIn:parent
    }
    Button{
        id:btn
        text:"Click"
        width:50
        anchors{
            top:txt.bottom
            topMargin: 30
            horizontalCenter: parent.horizontalCenter
        }

        onClicked: {
            console.log("clicked");
            txt.text=sender.send;
            //sender.setSend(1);
            sender.changeVal(20);
        }

    }
}
