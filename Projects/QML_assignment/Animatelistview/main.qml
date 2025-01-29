import QtQuick

Window {
    width: 400
    height: 400
    visible: true
    title: qsTr("Hello World")
    Rectangle{
        // width:parent.width/2
        // height:parent.height/2
        width:200
        height:200
        color:"white"
        border.color:"red"
        //anchors.fill:parent

        ListModel{
            id:listm
            ListElement{name:"pranay"}
            ListElement{name:"qwerty"}
            ListElement{name:"sdfgh"}
            ListElement{name:"zxcvb"}
            ListElement{name:"poiuytr"}
            ListElement{name:"oiuytr"}
            // ListElement{name:"pranay"}
            // ListElement{name:"qwerty"}
            // ListElement{name:"sdfgh"}
            // ListElement{name:"zxcvb"}
            // ListElement{name:"poiuytr"}
            // ListElement{name:"oiuytr"}
            // ListElement{name:"pranay"}
            // ListElement{name:"qwerty"}
            // ListElement{name:"sdfgh"}
            // ListElement{name:"zxcvb"}
            // ListElement{name:"poiuytr"}
            // ListElement{name:"oiuytr"}
            // ListElement{name:"pranay"}
            // ListElement{name:"qwerty"}
        }
        Component{
            id:comp
            Text {
                id:txt
                text: model.name
                font.pointSize: 20
                MouseArea{
                    anchors.fill:parent
                    onClicked: {
                        listm.insert(index,{name:"Item#"+listm.count})
                    }

                }
            }
        }
        ListView{
            id:lv
            // width:200
            // height:200
            anchors.fill:parent
            model:listm
            delegate: comp
            clip:true
            populate:Transition {
                NumberAnimation{
                    duration:200
                    properties:"x,y"
                }
            }

            add:Transition {
                PropertyAction{property:"transformOrigin";value:Item.TopLeft}
                NumberAnimation{properties:"opacity";from:0;to:1.0;duration: 200}
                NumberAnimation{properties:"scale";from:0;to:1.0;duration: 200}
            }
            displaced: Transition{
                PropertyAction{properties:"opacity,scale";value:1}
                NumberAnimation{properties:"x,y";duration:200}
            }
        }
    }
}

