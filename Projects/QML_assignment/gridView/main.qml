import QtQuick

Window {
    width: 300
    height: 200
    visible: true
    title: qsTr("GridView")
    
    ListModel{
        id:listm
        ListElement{name:"image";file:"qrc:/image-files.png"}
        ListElement{name:"cool";file:"qrc:/cool.png"}
        ListElement{name:"diamond";file:"qrc:/diamond.png"}
        ListElement{name:"planet";file:"qrc:/planet.png"}
    }
    Component{
        id:comp
        Column{
            Image {
                id: delimage
                anchors{
                    horizontalCenter: txt.horizontalCenter
                }
                source:model.file;
                width:60
                height:60
                smooth:true
                fillMode:Image.PreserveAspectFit
            }
            Text{
                id:txt
                text:model.name
                font.pointSize:15
            }
        }
    }
    GridView{
        anchors{
            fill:parent
            margins:10
        }
        model:listm
        delegate:comp
        clip:true
    }

}
