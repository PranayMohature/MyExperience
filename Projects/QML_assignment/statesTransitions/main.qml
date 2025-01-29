import QtQuick

Window {
    width: 400
    height: 400
    visible: true
    title: qsTr("Hello World")

    // Item{
    //     id:root
    //     Rectangle{
    //         id:rect1
    //         color:"lightblue"
    //         x:100;y:100
    //         width:200;height:100

    //         Text{
    //             anchors.centerIn: parent
    //             text:"state:"+root.state+"\ny:"+rect1.y
    //             font.pointSize:12
    //         }
    //         MouseArea{
    //             anchors.fill: parent
    //             onClicked:{
    //                 switch(root.state){
    //                 case "stateA":root.state="stateB";break
    //                 case "stateB":root.state="stateC";break
    //                 case"":
    //                 case "stateC":root.state="stateA";break
    //                 }
    //             }
    //         }
    //     }
    //     state:""

    //     states: [
    //         State {
    //             name: "stateA"
    //             PropertyChanges {
    //                 target: rect1
    //                 x:0
    //                 color:"cyan"

    //             }
    //         },
    //         State {
    //             name: "stateB"
    //             PropertyChanges {
    //                 target: rect1
    //                 color:"green"
    //                 x:200;y:200
    //             }
    //         },
    //         State {
    //             name: "stateC"
    //             PropertyChanges {
    //                 target: rect1
    //                 x:100;y:0
    //                 color:"red"
    //             }
    //         }
    //     ]
    // }
/////////////////////////////////////////////////////////////////////////////////////////

    Rectangle{
        id:root
        width:150
        height:360
        color:"black"
        anchors.centerIn: parent

        Rectangle{
            id:redlight
            //color:root.state === "stop"||root.state === "wait " ? "red":"lightgray"
            width:root.width/2
            height:root.width/2
            radius:redlight.width/2
            anchors{
                horizontalCenter: parent.horizontalCenter
                top:root.top
                topMargin: 30
            }
        }
        Rectangle{
            id:yellowlight
            //color:root.state === "wait"||root.state === "slow" ? "yellow":"lightgray"
            width:root.width/2
            height:root.width/2
            radius:yellowlight.width/2
            anchors{
                horizontalCenter: parent.horizontalCenter
                top:redlight.bottom
                topMargin: 30
            }
        }
        Rectangle{
            id:greenlight
            //color:root.state === "go" ? "green":"lightgray"
            width:root.width/2
            height:root.width/2
            radius:greenlight.width/2
            anchors{
                horizontalCenter: parent.horizontalCenter
                top:yellowlight.bottom
                topMargin: 30
            }
        }
////////////////////////////////states////////////////////////////////////////////////////
        states: [
            State {
                name: "stop"
                PropertyChanges {target: redlight;color:"red"}
                PropertyChanges {target: yellowlight;color:"lightgray"}
                PropertyChanges {target: greenlight;color:"lightgray"}
            },
            State {
                name: "wait"
                PropertyChanges {target:redlight;color:"lightgray"}
                PropertyChanges {target: yellowlight;color:"yellow"}
                PropertyChanges {target:greenlight; color:"lightgray"}
            },
            State {
                name: "go"
                PropertyChanges {target: redlight;color:"lightgray"}
                PropertyChanges {target:yellowlight;color:"lightgray"}
                PropertyChanges {target: greenlight;color:"green"}
            }/*,
            State {
                name: "slow"
                PropertyChanges {target: redlight;color:"lightgray"}
                PropertyChanges {target:yellowlight;color:"yellow"}
                PropertyChanges {target: greenlight;color:"lightgray"}
            }*/
        ]

        state:"stop"
//////////////////////////////////using switch case /////////////////////////////////////////
        MouseArea{
            anchors.fill:parent
            onClicked: {
                switch(root.state){
                case"stop":root.state="wait";break
                case"wait":root.state="go";break
                case"go":root.state="stop";break
                }
            }
        }

/////////////////////////////////////////////////////////////////////////////////////////////
        // Timer{
        //     interval: 500
        //     repeat: true
        //     running:true
        //     onTriggered:{
        //         var states=["stop","wait","go"]
        //         var next=(states.indexOf(parent.state)+1)% states.length
        //         parent.state=states[next]
        //     }
        // }
/////////////////////////////////transition//////////////////////////////////////////////
        // transitions: [
        //     Transition {
        //         from: "stop"
        //         to: "wait"
        //         PropertyAnimation{
        //             targets: [redlight, yellowlight]
        //             duration:1000
        //             properties: "color"
        //         }
        //     },
        //     Transition {
        //         from: "wait"
        //         to: "go"
        //         PropertyAnimation{
        //             targets:[redlight, yellowlight, greenlight]
        //             duration:1000
        //             properties: "color"
        //         }
        //     },
        //     Transition {
        //         from: "go"
        //         to: "slow"
        //         PropertyAnimation{
        //             targets: [greenlight, yellowlight]
        //             duration:1000
        //             properties: "color"
        //         }
        //     },
        //     Transition {
        //         from: "slow"
        //         to: "stop"
        //         PropertyAnimation{
        //             targets: [yellowlight, redlight]
        //             duration:1000
        //             properties: "color"
        //         }
        //     }
        // ]
/////////////////////////////transition using * ////////////////////////////////////////////
        transitions: [
            Transition{
                from: "*"
                to: "*"
                PropertyAnimation{
                    targets:[redlight,yellowlight,greenlight]
                    properties:"color"
                    duration:500
                }
            }
        ]
    }
}
