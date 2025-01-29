import QtQuick


Rectangle{
    property string text:text1.text
    property int diameter: 8
    // property alias txtcolor: txt.color

    //signal clrchanged

    border.color:"green"
    color:"white"
    radius:diameter/3
    width:300
    height:50
    clip:true
    anchors.centerIn: parent

    // Text{
    //     id:txt
    //     text:"Pranay"
    //     color:"green"
    //     font.pointSize: 15
    //     anchors{
    //         centerIn: parent
    //     }
    //     MouseArea{
    //         anchors.fill:parent
    //         onClicked: {
    //             clrchanged()
    //         }
    //     }
    // }

    TextInput{
        id:text1
        text:"Enter text..."
        // anchors.fill:parent
        font.pointSize: 15
        color:focus ? "black":"gray"
        anchors{
            verticalCenter: parent.verticalCenter
        }
    }


}

