import QtQuick
import QtQuick.Controls

Window{
    visible:true
    width:400
    height:400
    title:("animation")
    Rectangle{
        id:rect1
        width:400
        height:400
        color:"lightblue"

        Rectangle{
            id:rect2
            // y:150
            // y:200
            // x:200
            width:100
            height:100
            color:"red"
            anchors.centerIn: parent

        }
////////////////////////////animation /////////////////////////////////////////////////
            // RotationAnimation on rotation{
            //     from:45;to:315
            //     direction:RotationAnimation.Shortest
            //     duration:1000
            // }

            // Behavior on x {SpringAnimation{spring:1;damping:0.2}}
            // Behavior on y {SpringAnimation{spring:2;damping:0.2}}


        // SequentialAnimation{
        //     running: true
        //     NumberAnimation{
        //         target:rect2
        //         properties: "scale"
        //         from:0.0
        //         to:2
        //         duration: 1000
        //     }
        //     PauseAnimation {
        //         duration: 2000
        //     }
        //     NumberAnimation{
        //         target:rect2
        //         properties: "opacity"
        //         from:1.0
        //         to:0.0
        //         duration: 1000
        //     }
        // }

        //     NumberAnimation on x {
        //        id:anim
        //        //target:rect2
        //        //properties: "x,y"
        //        to:150
        //        duration:1000
        //        // running: false
        //        // easing.type: Easing.Linear
        //        // easing.type: Easing.InQuad
        //        // easing.type: Easing.OutQuad
        //        // easing.type: Easing.InOutQuad
        //        //easing.type: Easing.OutInQuad

        //    }
        // }
        // MouseArea{
        //     anchors.fill: parent
        //     onClicked: {
        //         // anim.to=(rect2.x === 150 ? 0:150)
        //         //anim.running=true
        //         // rect2.x=mouse.x-rect2.width/2
        //         // rect2.y=mouse.y-rect2.height/2
        //     }
        // }
///////////////////////////////////////////////////////////////////////////////////////////////
    }
}

