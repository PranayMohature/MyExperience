import QtQuick
import Shapes 1.0

Window {
    width: 300
    height: 200
    visible: true
    title: qsTr("Hello World")

    Item{
        width:300
        height:200

        EllipseItem{
            id:ellipse
            anchors.fill:parent
            anchors.margins:50
            color:"blue"
        }
        Timer{
            interval:2000
            running:true
            onTriggered:ellipse.color="red"
        }
    }
}
