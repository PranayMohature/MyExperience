import QtQuick
import QtQuick.Controls
Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    property bool boundary: false

    ListModel{
        id:listm
        ListElement{name:"one";color:"red"}
        ListElement{name:"two";color:"green"}
        ListElement{name:"three";color:"cyan"}
        ListElement{name:"four";color:"lightblue"}
        ListElement{name:"five";color:"orange"}
    }
    Component{
        id:comp
        Rectangle{
            color:model.color
            width:ListView.view.width
            height:ListView.view.height

            Text{
                anchors.centerIn:parent
                text:model.name
                font.pointSize: 15
                font.bold:true
            }
        }
    }
    ListView{
        id:lv
        model:listm
        delegate: comp
        width:200
        height:200
        snapMode: ListView.SnapOneItem
        //orientation: ListView.Vertical
        orientation: ListView.Horizontal
        onContentXChanged: {
            var currentIndex = Math.round(contentX / width);
            console.log("Current Index:", currentIndex+1);
        }
    }

}

// Rectangle{
//     id:rect
//     width:500
//     height:300
//     color:"lightblue"
//     anchors.centerIn: parent

//     NewBound{
//         visible: boundary
//     }
// }

