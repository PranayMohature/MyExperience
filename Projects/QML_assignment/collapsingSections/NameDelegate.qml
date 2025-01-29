import QtQuick

// Item{

    Text{
        //readonly property ListView lv: ListView.view
        property bool expanded:false
        clip:true
        text: model.name
        font.pixelSize: 23
       /// property bool expanded:false
        height:expanded?implicitHeight:0
        Behavior on height{
            NumberAnimation{ duration:200}

        }
    }


// }
