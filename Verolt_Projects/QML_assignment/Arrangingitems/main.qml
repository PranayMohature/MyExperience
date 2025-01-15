import QtQuick

Window {
    width: 400
    height: 400
    visible: true
    title: qsTr("Hello World")

    ListModel{
        id:listm
        ListElement{name:"pranay";team:"HMI"}
        ListElement{name:"qwerty";team:"ASW"}
        ListElement{name:"sdfgh";team:"HMI"}
        ListElement{name:"zxcvb";team:"ASW"}
        ListElement{name:"poiuytr";team:"DATA"}
        ListElement{name:"oiuytr";team:"HMI"}
        ListElement{name:"pranay";team:"ASW"}
        ListElement{name:"qwerty";team:"DATA"}
        ListElement{name:"sdfgh";team:"HMI"}
        ListElement{name:"zxcvb";team:"ASW"}
        ListElement{name:"poiuytr";team:"DATA"}
        ListElement{name:"oiuytr";team:"HMI"}
        ListElement{name:"pranay";team:"ASW"}
        ListElement{name:"qwerty";team:"DATA"}
        ListElement{name:"sdfgh";team:"HMI"}
        ListElement{name:"zxcvb";team:"ASW"}
        ListElement{name:"poiuytr";team:"DATA"}
        ListElement{name:"oiuytr";team:"HMI"}
        ListElement{name:"pranay";team:"ASW"}
        ListElement{name:"qwerty";team:"DATA"}
        // ListElement{/*age:43;*/name:"sdfgh"}
        // ListElement{/*age:44;*/name:"zxcvb"}
        // ListElement{/*age:45;*/name:"poiuytr"}
        // ListElement{/*age:46;*/name:"oiuytr"}
        // ListElement{/*age:41;*/name:"pranay"}
        // ListElement{/*age:42;*/name:"qwerty"}
        // ListElement{/*age:43;*/name:"sdfgh"}
        // ListElement{/*age:44;*/name:"zxcvb"}
        // ListElement{/*age:45;*/name:"poiuytr"}
        // ListElement{/*age:46;*/name:"oiuytr"}
    }
    Component{
        id:comp
        // Rectangle{
        //     color:list.currentIndex === index ? "gray":"yellow"
        //     //clip:true
        //     implicitHeight:txt.implicitHeight
        //     anchors{
        //         left:parent.left
        //         right:parent.right
        //     }

            //implicitWidth: txt.implicitWidth

            Text {
                id:txt
                text: model.name
                font.pointSize: 20
                // Component.onCompleted: console.log("welcome",model.name)
                // Component.onDestruction: console.log("die",model.name)
                MouseArea{
                    anchors.fill:parent
                    onClicked: {list.currentIndex = index}
                }
            }
     // }

    }

    // Text{
    //     text:model.age
    //     font.pointSize: 12
    // }
    // Rectangle{
    //     id:rect1
    //     color:"cyan"
    //     anchors{
    //         left:parent.left
    //         right:parent.right
    //     }
    //     height:500
    // }

    ListView{
        id:list
        // anchors{
        //     left:parent.left
        //     right:parent.right
        //     top:rect1.bottom
        //     bottom:parent.bottom
        // }

        anchors.fill:parent
        model:listm
        delegate: comp
        // clip:true
        focus:true

        //////////////////////////////customizing lisview and section/////////////////////////////////////////
        section.property: "team"
        section.criteria: ViewSection.FullString

        section.delegate: Rectangle{
            color:"green"
            width:parent.width
            implicitHeight: txt2.implicitHeight + 4
            Text{
                id:txt2
                anchors.centerIn:parent
                font.pointSize: 15
                text:section
            }
        }
        //////////////////////////////////////////////////////////////////////////////////

    }
    Text {
        id:label
        color:"red"
        anchors{
            horizontalCenter: parent.horizontalCenter
            bottom:parent.bottom
        }
        text: "<b>" + list.currentItem.text + "<b> is current"
        font.pointSize: 15
    }
}
/////////////////////////////listview usage and anchoring ////////////////////////////////////
//     ListModel{
//         id:listm
//         ListElement{/*age:41;*/name:"pranay"}
//         ListElement{/*age:42;*/name:"qwerty"}
//         ListElement{/*age:43;*/name:"sdfgh"}
//         ListElement{/*age:44;*/name:"zxcvb"}
//         ListElement{/*age:45;*/name:"poiuytr"}
//         ListElement{/*age:46;*/name:"oiuytr"}
//         // ListElement{/*age:41;*/name:"pranay"}
//         // ListElement{/*age:42;*/name:"qwerty"}
//         // ListElement{/*age:43;*/name:"sdfgh"}
//         // ListElement{/*age:44;*/name:"zxcvb"}
//         // ListElement{/*age:45;*/name:"poiuytr"}
//         // ListElement{/*age:46;*/name:"oiuytr"}
//         // ListElement{/*age:41;*/name:"pranay"}
//         // ListElement{/*age:42;*/name:"qwerty"}
//         // ListElement{/*age:43;*/name:"sdfgh"}
//         // ListElement{/*age:44;*/name:"zxcvb"}
//         // ListElement{/*age:45;*/name:"poiuytr"}
//         // ListElement{/*age:46;*/name:"oiuytr"}
//         // ListElement{/*age:41;*/name:"pranay"}
//         // ListElement{/*age:42;*/name:"qwerty"}
//         // ListElement{/*age:43;*/name:"sdfgh"}
//         // ListElement{/*age:44;*/name:"zxcvb"}
//         // ListElement{/*age:45;*/name:"poiuytr"}
//         // ListElement{/*age:46;*/name:"oiuytr"}
//         // ListElement{/*age:41;*/name:"pranay"}
//         // ListElement{/*age:42;*/name:"qwerty"}
//         // ListElement{/*age:43;*/name:"sdfgh"}
//         // ListElement{/*age:44;*/name:"zxcvb"}
//         // ListElement{/*age:45;*/name:"poiuytr"}
//         // ListElement{/*age:46;*/name:"oiuytr"}
//     }
//     Component{
//         id:comp
//         Rectangle{
//             color:lv.currentIndex === index ? "gray":"yellow"
//             clip:true
//             implicitHeight:txt.implicitHeight
//             anchors{
//                 left:parent.left
//                 right:parent.right
//             }

//             //implicitWidth: txt.implicitWidth

//             Text {
//                 id:txt
//                 text: model.name
//                 font.pointSize: 20
//                 // Component.onCompleted: console.log("welcome",model.name)
//                 // Component.onDestruction: console.log("die",model.name)
//             }
//             MouseArea{
//                 anchors.fill:parent
//                 onClicked: {lv.currentIndex = index}
//             }
//         }
//     }

//     // Text{
//     //     text:model.age
//     //     font.pointSize: 12
//     // }
//     ListView{
//         id:lv
//         anchors.fill:parent
//         model:listm
//         delegate: comp
//         clip:true
//     }

// }

//////////////////normal way to list view /////////////////////////
// Column{
//     anchors.fill:parent
//     Repeater{
//         model:listm
//         delegate: comp
//     }
// }
// }
/////////////////////// grid & spacing ///////////////////////////////////////
// Rectangle{
//     id:rect1
//     width:400
//     height:400
//     color:"black"
//     anchors.centerIn: parent

//     Component{
//         id:reuserect
//         Rectangle{
//             width:70
//             height:70
//             color:"lightgreen"
//         }
//     }

//     Grid{
//         x:5;y:5
//         columns:5
//         rows:5
//         spacing:10

//         Repeater{
//             model:24
//             delegate: reuserect
//         }

// Repeater{
//     model:24
//     delegate: Rectangle{
//         width:70
//         height:70
//         color:"lightgreen"
//     }
// }
//     }
// }

// Grid{
//     anchors.centerIn: parent
//     width:300
//     height: 300

//     columns: 2
//     rows:2
//     spacing:10
//     Rectangle{width:125;height:125;color:"red"}
//     Rectangle{width:125;height:125;color:"green"}
//     Rectangle{width:125;height:125;color:"blue"}
//     Rectangle{width:125;height:125;color:"yellow"}
// }
