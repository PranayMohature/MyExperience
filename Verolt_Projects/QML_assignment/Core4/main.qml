import QtQuick

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    Rectangle{
        id:rect1
        width:_size.width/2
        height:_size.height/2
        anchors.centerIn: parent
        border.color:"red"
        border.width:3
        color:background

        Column{
            anchors.centerIn:parent
            Text{id: txt;text:"the string->"+_string; font.pointSize:15}
            Text{id: txt1;text:"the size-> "+_size; font.pointSize:15}
        }
    }
}
