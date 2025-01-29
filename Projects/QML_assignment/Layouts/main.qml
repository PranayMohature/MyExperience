import QtQuick 2.0
import QtQuick.Controls
import QtQuick.Layouts 1.1

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Layouts")

    //////////////////row only//////////////////////
    // Row{
    //     anchors.centerIn:parent
    //     spacing:6
    //     Rectangle{
    //         color:"red"
    //         height:50
    //         width:100
    //     }
    //     Rectangle{
    //         color:"green"
    //         height:60
    //         width:120
    //     }
    //     Rectangle{
    //         color:"blue"
    //         height:70
    //         width:150
    //     }
    // }
    //////////////////columns only//////////////////////
    // Column{
    //     anchors.centerIn:parent
    //     spacing:6
    //     Rectangle{
    //         color:"red"
    //         height:50
    //         width:100
    //     }
    //     Rectangle{
    //         color:"green"
    //         height:60
    //         width:120
    //     }
    //     Rectangle{
    //         color:"blue"
    //         height:70
    //         width:150
    //     }
    // }
    /////////////////////////////column layout//////////////////////////////
    // ColumnLayout{
    //     id:layout
    //     anchors.fill:parent
    //     spacing:6
    //     Rectangle{
    //         color:"orange"
    //         Layout.minimumHeight:150
    //         Layout.minimumWidth: 50
    //         Layout.fillWidth: true
    //         Layout.preferredHeight: 100
    //         Layout.maximumWidth: 300
    //         Text{
    //             anchors.centerIn:parent
    //             text:parent.height + "x" + parent.width
    //         }
    //     }
    //     Rectangle{
    //         color:"pink"

    //         Layout.minimumWidth: 100
    //         Layout.fillWidth: true
    //         Layout.preferredHeight: 100
    //         Layout.preferredWidth: 200
    //         Text{
    //             anchors.centerIn:parent
    //             text:parent.height + "x" + parent.width
    //         }
    //     }
    // }

    /////////////////////////////row layout//////////////////////////////
    // RowLayout{
    //     id:layout
    //     anchors.fill:parent
    //     spacing:6
    //     Rectangle{
    //         color:"orange"
    //         Layout.minimumHeight:150
    //         Layout.minimumWidth: 50
    //         Layout.fillWidth: true
    //         Layout.preferredHeight: 100
    //         Layout.maximumWidth: 300
    //         Text{
    //             anchors.centerIn:parent
    //             text:parent.height + "x" + parent.width
    //         }
    //     }
    //     Rectangle{
    //         color:"pink"

    //         Layout.minimumWidth: 100
    //         Layout.fillWidth: true
    //         Layout.preferredHeight: 100
    //         Layout.preferredWidth: 200
    //         Text{
    //             anchors.centerIn:parent
    //             text:parent.height + "x" + parent.width
    //         }
    //     }
    // }

    ////////////////////////////row layout and column layout/////////////////////////////
    RowLayout{
        anchors.fill:parent
        ColumnLayout{
            Rectangle{
                color:"red"
                Layout.fillHeight: true
                Layout.fillWidth: true
                Text{
                    anchors.centerIn:parent
                    text:parent.height + "x" + parent.width
                }

            }
            RowLayout{
                Rectangle{
                    color:"cyan"
                    Layout.fillHeight:true
                    Layout.fillWidth: true
                }
                Rectangle{
                    color:"lightgreen"
                    Layout.fillHeight:true
                    Layout.fillWidth: true
                }
            }
        }
        ColumnLayout{
            Rectangle{
                color:"lightblue"
                Layout.fillHeight:true
                Layout.fillWidth: true
            }
            Rectangle{
                color:"gray"
                Layout.fillHeight:true
                Layout.fillWidth: true
            }
            Rectangle{
                color:"lightpink"
                Layout.fillHeight:true
                Layout.fillWidth: true
            }
        }
    }
}


    ////////////////////////////grid layout////////////////////////////////////////
//     Item{
//         width:parent.width
//         height:parent.height

//         GridLayout{
//             anchors.fill: parent
//             anchors.margins:5
//             columns:3

//             Button{
//                 Layout.fillWidth: true
//                 text:"File"
//             }

//             Button{
//                 Layout.fillWidth: true
//                 text:"Edit"
//             }

//             Button{
//                 Layout.fillWidth: true
//                 text:"View"
//             }

//             Button{
//                 Layout.fillWidth: true
//                 text:"Build"
//             }

//             Button{
//                 Layout.row:1
//                 Layout.column: 2
//                 Layout.fillWidth: true
//                 text:"Debug"
//             }

//             Label{
//                 text:"File:"
//                 Layout.columnSpan: 1
//                 Layout.rowSpan: 1
//                 Layout.alignment: Qt.AlignRight
//             }
//             TextField{
//                 id:txt1
//                 Layout.columnSpan: 2
//                 Layout.fillWidth:true
//                 placeholderText: "Enter Filename.."
//             }
//             Label{
//                 text:"Add Text:"
//                 Layout.columnSpan: 1
//                 Layout.rowSpan: 1
//                 Layout.alignment: Qt.AlignRight
//             }
//             TextArea{
//                 Layout.columnSpan: 2
//                 Layout.rowSpan: 2
//                 Layout.fillHeight: true
//                 Layout.fillWidth: true
//                 placeholderText: "Enter Text.."
//             }
//             Button{
//                 Layout.row:6
//                 Layout.column:0
//                 Layout.columnSpan: 3
//                 text:"Send"
//             }
//         }
//     }

//     /////////////////////////columnlayout///////////////////////////////////////
//     ColumnLayout{
//         anchors{
//             fill:parent
//             margins:10
//         }
//         RowLayout{
//             Layout.alignment: Qt.AlignTop

//             Label{
//                 text:"FileName"
//             }
//             // TextField{
//             //     id:txt
//             //     Layout.fillWidth: true
//             // }
//         }
//         RowLayout{
//             Layout.alignment: Qt.AlignBottom | Qt.AlignRight
//             Button{
//                 text:"OK"
//                 onClicked: {
//                     console.log(txt.text)
//                     txt.text=""
//                 }
//             }
//             Button{
//                 text:"Cancel"
//             }
//         }
//     }
// }
