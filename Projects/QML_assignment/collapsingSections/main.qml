import QtQuick
import QtQuick.Controls

Window {
    width: 150
    height: 250
    visible: true
    title: qsTr("Hello World")
    property var collapsed: ({})

    Rectangle {

        width: 150
        height: 250

        ListView{

            id:view
            anchors.fill: parent
            clip:true
            focus:true
            model:NameModel{ }
            delegate:NameDelegate{
                readonly property ListView lv: ListView.view
                anchors{
                    left:parent.left
                    leftMargin: 2
                    right:parent.right
                    rightMargin: 2
                }
                expanded :lv.isSectionExpanded(model.team)
                MouseArea{
                    anchors.fill:parent
                    onClicked: lv.currentIndex=index
                }
            }


            highlight: Rectangle{

                color: "gray"
                anchors{
                    left:parent.left
                    right:parent.right
                }

            }

            section{
                property: "team"
                criteria:ViewSection.FullString
                delegate: SecFileImp{
                    anchors{
                        left:parent.left
                        right:parent.right
                    }
                    text:section
                    onClicked:view.toggleSection(section)
                }

            }


            function isSectionExpanded(section){
                return!(section in collapsed);
            }
            function showSection(section){
                delete collapsed[section]
                 collapsedChanged();
            }
            function hideSection(section){
                collapsed[section]=true
                collapsedChanged();
            }

            function toggleSection(section){
                if(isSectionExpanded(section)){
                    hideSection(section)
                }else{
                    showSection(section)
                }
            }
        }
    }
}

