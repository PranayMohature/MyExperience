// import QtQuick

// Window {
//     width: 300
//     height: 280
//     visible: true
//     title: qsTr("GridView")

//     ListModel{
//         id:listm
//         ListElement{name:"image";file:"qrc:/image-files.png"}
//         ListElement{name:"cool";file:"qrc:/cool.png"}
//         ListElement{name:"diamond";file:"qrc:/diamond.png"}
//         ListElement{name:"planet";file:"qrc:/planet.png"}
//     }
//     Component{
//         id:comp
//         Column{
//             opacity:PathView.opacity
//             z:PathView.z
//             scale:PathView.scale

//             Image {
//                 id: delimage
//                 anchors{
//                     horizontalCenter: txt.horizontalCenter
//                 }
//                 source:model.file;
//                 width:60
//                 height:60
//                 smooth:true
//                 fillMode:Image.PreserveAspectFit
//             }
//             Text{
//                 id:txt
//                 text:model.name
//                 font.pointSize:15
//             }
//         }
//     }
//     PathView{

//         anchors{
//             fill:parent
//             margins:10
//         }
//         model:listm
//         delegate:comp
//         clip:true
//         focus:true


//         path:Path{
//             startX: 150;startY: 200
//             PathAttribute{name:"scale";value:1.0}
//             PathAttribute{name:"opacity";value:1.0}
//             PathAttribute{name:"z";value:0}

//             PathCubic{
//                 x:50;y:100
//                 control1X:100 ;control1Y:250;
//                 control2X:50;control2Y:125 ;
//             }
//             PathAttribute{name:"scale";value:0.5}
//             PathAttribute{name:"opacity";value:0.5}
//             PathAttribute{name:"z";value:-1}
//             PathCubic{
//                 x:150;y:50
//                 control1X:50 ;control1Y:75;
//                 control2X:100;control2Y:50 ;
//             }
//             PathAttribute{name:"scale";value:0.25}
//             PathAttribute{name:"opacity";value:0.25}
//             PathAttribute{name:"z";value:-2}
//             PathCubic{
//                 x:250;y:100
//                 control1X:200 ;control1Y:50;
//                 control2X:250;control2Y:75 ;
//             }
//             PathAttribute{name:"scale";value:0.5}
//             PathAttribute{name:"opacity";value:0.5}
//             PathAttribute{name:"z";value:-1}
//             PathCubic{
//                 x:150;y:200
//                 control1X:250 ;control1Y:125;
//                 control2X:200;control2Y:200;

//             }
//         }
//         Keys.onLeftPressed: decrementCurrentIndex()
//         Keys.onRightPressed: incrementCurrentIndex()

//     }

// }


import QtQuick

Window{
    width:400
    height:400
    visible:true


    ListModel{
        id:listm
        ListElement{name:"image";file:"qrc:/image-files.png"}
        ListElement{name:"cool";file:"qrc:/cool.png"}
        ListElement{name:"diamond";file:"qrc:/diamond.png"}

    }

    Component{
        id:comp
        Column{
            opacity:PathView.opacity
            z:PathView.z
            scale:PathView.scale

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
    PathView {
        anchors {
            fill: parent
            margins: 10
        }
        model: listm
        delegate: comp
        clip: true
        focus: true

        path: Path {
            startX: 100; startY: 100

            PathAttribute { name: "scale"; value: 1.0 }
            PathAttribute { name: "opacity"; value: 1.0 }
            PathAttribute { name: "z"; value: 0 }

            PathCubic {
                x: 300; y: 100
                control1X: 150; control1Y: 100
                control2X: 250; control2Y: 100
            }
            PathAttribute { name: "scale"; value: 0.5 }
            PathAttribute { name: "opacity"; value: 0.5 }
            PathAttribute { name: "z"; value: -1 }

            PathCubic {
                x: 500; y: 100
                control1X: 350; control1Y: 100
                control2X: 450; control2Y: 100
            }
            PathAttribute { name: "scale"; value: 0.5 }
            PathAttribute { name: "opacity"; value: 0.5 }
            PathAttribute { name: "z"; value: -1 }

            PathCubic {
                x: 700; y: 100
                control1X: 550; control1Y: 100
                control2X: 650; control2Y: 100
            }
        }

        Keys.onLeftPressed: decrementCurrentIndex()
        Keys.onRightPressed: incrementCurrentIndex()
    }

}

