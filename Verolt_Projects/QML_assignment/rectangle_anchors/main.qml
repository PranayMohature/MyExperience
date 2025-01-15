import QtQuick

Window {
    id:wins
    width: 1000
    height: 700
    minimumHeight: 700
    minimumWidth:1000
    maximumHeight:700
    maximumWidth: 1000
    visible: true
    title: qsTr("Rect_asignment")

    Rectangle{
        id:rect1
        width:wins.width
        height:wins.height
        color:"lightblue"

        Rectangle{
            id:rec1
            anchors{
                left:rect1.left
                top:rect1.top
                topMargin: 10
                leftMargin: 30
            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_1
                width:40;height:40
                anchors.centerIn: rec1
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec2
            anchors{
                top:rect1.top
                topMargin: 10
                horizontalCenter: rect1.horizontalCenter

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_2
                width:40;height:40
                anchors.left:rec2.left
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec3
            anchors{
                right:rect1.right
                top:rect1.top
                topMargin: 10
                rightMargin:30

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_3
                width:40;height:40
                anchors.right:rec3.right
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec4
            anchors{
                left:rect1.left
                top:rect1.top
                topMargin: 160
                leftMargin: 30

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_4
                width:40;height:40
                anchors.bottom:rec4.bottom
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec5
            anchors{
                top:rect1.top
                topMargin: 160
                horizontalCenter: rect1.horizontalCenter

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_5
                width:40;height:40
                anchors.bottom:rec5.bottom
                anchors.right:rec5.right
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec6
            anchors{
                right:rect1.right
                top:rect1.top
                topMargin: 160
                rightMargin: 30

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_6
                width:40;height:40
                anchors.horizontalCenter: rec6.horizontalCenter
                color:"lightgreen"
            }
        }


        Rectangle{
            id:rec7
            anchors{
                left:rect1.left
                bottom:rect1.bottom
                leftMargin: 30
                bottomMargin: 155

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_7
                width:40;height:40
                anchors.verticalCenter: rec7.verticalCenter
                anchors.left:rec7.left
                color:"lightgreen"
            }
        }
        Rectangle{
            id:rec8
            anchors{
                bottom:rect1.bottom
                bottomMargin: 155
                horizontalCenter: rect1.horizontalCenter

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_8
                width:40;height:40
                anchors.verticalCenter: rec8.verticalCenter
                anchors.right:rec8.right
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec9
            anchors{
                right:rect1.right
                bottom:rect1.bottom
                bottomMargin: 155
                rightMargin: 30

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_9
                width:40;height:40
                anchors.horizontalCenter: rec9.horizontalCenter
                anchors.bottom:rec9.bottom
                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec10
            anchors{
                left:rect1.left
                bottom:rect1.bottom
                leftMargin: 30
                bottomMargin: 10

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_10
                width:40;height:40
                anchors.horizontalCenter: rec10.horizontalCenter
                anchors.verticalCenter: rec10.verticalCenter
                anchors.verticalCenterOffset: -20
                color:"lightgreen"
            }
        }
        Rectangle{
            id:rec11
            anchors{
                bottom:rect1.bottom
                bottomMargin: 10
                horizontalCenter: rect1.horizontalCenter

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_11
                width:40;height:40
                anchors.horizontalCenter: rec11.horizontalCenter
                anchors.verticalCenter: rec11.verticalCenter
                anchors.verticalCenterOffset: 20

                color:"lightgreen"
            }
        }

        Rectangle{
            id:rec12
            anchors{
                right:rect1.right
                bottom:rect1.bottom
                bottomMargin: 10
                rightMargin: 30

            }
            width:180
            height:90
            color:"blue"

            Rectangle{
                id:sq_12
                width:40;height:40
                anchors.horizontalCenter: rec12.horizontalCenter
                anchors.verticalCenter: rec12.verticalCenter
                anchors.horizontalCenterOffset: 30

                color:"lightgreen"
            }
        }

    }
}
