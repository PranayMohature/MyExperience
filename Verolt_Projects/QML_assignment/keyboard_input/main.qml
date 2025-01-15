import QtQuick
import QtQuick.Controls.Basic

Window {
    width: Screen.width
    height: Screen.width
    visible: true
    title: qsTr("Hello World")

    Rectangle{
        id:rect1
        color:"lightblue"
        width:parent.width/4
        height:parent.height/4
        anchors.centerIn:parent

        Loader{
            id:load
            source:"LineEdit.qml"
            anchors.centerIn:parent
        }

        LineEdit{
            id:line
            anchors.centerIn: parent
        }
        Text{
            anchors{
                bottom:parent.bottom
            }
            font.pointSize: 12
            text:"<b> Summary <b>:" + line.text
        }
    }



    /////////////////////////////////local variables///////////////////////////////
    //property alias reccolor:rect1.color
    // Rectangle{
    //     id:root
    //     width: cellcount*itemsize
    //     height: cellcount*itemsize
    //     border.color:"black"

    //     property int cellcount: 4
    //     property int itemsize: 80

    //     Rectangle{
    //         property int row: 2
    //         property int col: 1

    //         color:"blue"
    //         x:col*root.itemsize
    //         y:row*root.itemsize
    //         width:root.itemsize
    //         height:root.itemsize
    //         focus:true

    //         Keys.onLeftPressed: col=(col+root.cellcount-1)%root.cellcount
    //         Keys.onUpPressed: row=(row+root.cellcount-1)%root.cellcount
    //         Keys.onRightPressed: col=(col+1)%root.cellcount
    //         Keys.onDownPressed: row=(row+1)%root.cellcount

    //     }
    // }


    //////////////////////////////////signal methods calling////////////////////////////
    // Rectangle{
    //     id:rect1
    //     width:400;height:200
    //     color:"lightblue"
    //     anchors.centerIn: parent

    //     LineEdit{
    //         id:line
    //         anchors.centerIn: parent
    //     }
    //     LineEdit{
    //         txtcolor:reccolor
    //         onClrchanged: {
    //             reccolor="blue"
    //             txtcolor="lightgreen"


    //            console.log("changed")
    //         }
    //     }

    //     Text{
    //         anchors{
    //             bottom:parent.bottom
    //         }
    //         font.pointSize: 12
    //         text:"<b> Summary <b>:" + line.text
    //     }
    // }


    //////////////////////rotation of image and components//////////////////
    // Rectangle{
    //     id:rec1
    //     width:parent.width/4
    //     height:parent.height/4
    //     color:"lightblue"
    //     anchors.centerIn: parent
    //     focus:true


    //     Image{
    //         id:img
    //         source: "qrc:/goodbye.png"
    //         anchors.centerIn: rec1
    //         sourceSize.width:rec1.width/3
    //         sourceSize.height:rec1.height/3
    //     }
    //     Keys.onRightPressed: {
    //         rec1.rotation=(rec1.rotation+10)%360
    //     }
    //     Keys.onLeftPressed: {
    //         rec1.rotation=(rec1.rotation -10)%360
    //     }



        //////////////////KeyNavigation right-left//////////////////////////
        // Rectangle{
        //     id:leftrec
        //     width:parent.width/3
        //     color:activeFocus ? "red":"darkred"
        //     height:parent.height/2
        //     anchors.verticalCenter: parent.verticalCenter
        //     anchors.left:parent.left
        //     anchors.leftMargin:leftrec.width/3
        //     KeyNavigation.right:rightrec
        //     focus:true
        // }
        // Rectangle{
        //     id:rightrec
        //     width:parent.width/3
        //     height:parent.height/2
        //     color:activeFocus? "green":"darkgreen"
        //     anchors.verticalCenter: parent.verticalCenter
        //     anchors.right:parent.right
        //     anchors.rightMargin:leftrec.width/3
        //     KeyNavigation.left:leftrec

        // }
    /////////////////////////TextInput////////////////////////
    // Rectangle{
    //     id:rect_txt
    //     width: rec1.width
    //     height:rec1.height
    //     color:"lightblue"
    //     anchors{
    //         verticalCenter:parent.verticalCenter
    //         left:parent.left
    //         leftMargin: rect_txt.width/3
    //     }
    //     TextInput{
    //         text:"feild 1"
    //         font.pointSize: 20
    //         color: activeFocus ? "black" :"green"
    //         activeFocusOnTab: true
    //         focus:true
    //     }
            //TextInput{
            //         text:"feild 2"
            //         font.pointSize: 20
            //         color: activeFocus ? "black" :"green"
            //         activeFocusOnTab: true
            //         focus:true
            //     }
    // }

}
