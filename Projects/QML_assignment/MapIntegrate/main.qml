// import QtQuick 2.15
// import QtQuick.Controls 2.15
// import QtLocation 5.15
// import QtPositioning 5.15
// import QtQuick.Layouts
// import Qt5Compat.GraphicalEffects

// Window {
//     id: window
//     width: 631
//     height: 381
//     visible: true
//     color: "transparent"

//     property var currentStartPoint: QtPositioning.coordinate(18.53262097340008,73.87666927743692)
//     property real currentSegmentIndex: 0
//     property real currentCoordinateIndex: 0
//     property var routeSegments: []
//     property real totalRouteDistance: 0
//     property real remainingDistance: 0
//     property string currentManeuver: "Continue"
//     property int maneuverAdvanceCoordinates:8

//     Rectangle {
//         id: transparentRect
//         width: parent.width
//         height: parent.height
//         radius: 60
//         border.color: "red"
//         border.width: 2
//         smooth: true
//         visible: false
//     }

//     Rectangle {
//         id: rectMap
//         width: transparentRect.width
//         height: transparentRect.height
//         radius: transparentRect.radius
//         anchors.centerIn: parent
//         border.color: "Black"
//         layer.enabled: true
//         layer.effect: OpacityMask {
//             maskSource: transparentRect
//             source: rectMap
//         }

//         Plugin {
//             id: mapPlugin
//             name: "osm"
//             PluginParameter {
//                 name: "osm.mapping.custom.host"
//                 value: "https://tile.openstreetmap.org/"
//             }
//         }

//         RouteQuery {
//             id: routeQuery
//         }

//         RouteModel {
//             id: routeModel
//             plugin: mapPlugin
//             query: routeQuery
//             autoUpdate: true

//             onStatusChanged: {
//                 if (status === RouteModel.Ready) {
//                     var totalDistance = 0;
//                     var route = routeModel.get(0);
//                     for (var i = 0; i < route.segments.length; ++i) {
//                         totalDistance += route.segments[i].distance;
//                     }
//                     totalRouteDistance = totalDistance;
//                     remainingDistance = totalDistance;
//                     distanceText.text = "Total Distance: " + (remainingDistance / 1000).toFixed(2) + " km";
//                     routeDetailsModel.clear();

//                     startMarkerMovement(route.segments);
//                 }
//             }
//         }

//         ListModel {
//             id: routeDetailsModel
//         }

//         ListModel {
//             id: routeSegmentsModel
//         }

//         Map {
//             id: mapView
//             anchors.fill: parent
//             plugin: mapPlugin
//             center: startPointMarker.coordinate
//             copyrightsVisible: false
//             activeMapType: mapView.supportedMapTypes[mapView.supportedMapTypes.length - 1]
//             zoomLevel: 18
//             tilt: 60
//             bearing: 0

//             PinchHandler {
//                 target: mapView
//                 onActiveChanged: if (active) {
//                                      mapView.startCentroid = mapView.toCoordinate(pinch.centroid.position, false)
//                                  }
//                 onScaleChanged: (delta) => {
//                                     mapView.zoomLevel += Math.log2(delta);
//                                     mapView.alignCoordinateToPoint(mapView.startCentroid, pinch.centroid.position);
//                                 }
//                 grabPermissions: PointerHandler.TakeOverForbidden
//             }

//             WheelHandler {
//                 target: mapView
//                 acceptedDevices: Qt.platform.pluginName === "cocoa" || Qt.platform.pluginName === "wayland"
//                                  ? PointerDevice.Mouse | PointerDevice.TouchPad
//                                  : PointerDevice.Mouse
//                 rotationScale: 1 / 120
//                 property: "zoomLevel"
//             }

//             DragHandler {
//                 target: mapView
//                 onTranslationChanged: (delta) => mapView.pan(-delta.x, -delta.y)
//             }

//             MapItemView {
//                 model: routeSegmentsModel
//                 delegate: MapPolyline {
//                     path: [
//                         QtPositioning.coordinate(model.segmentStartLat, model.segmentStartLng),
//                         QtPositioning.coordinate(model.segmentEndLat, model.segmentEndLng)
//                     ]
//                     line.width: 5
//                     line.color: model.isTraversed ? "gray" : "blue"
//                 }
//             }

//             MapQuickItem {
//                 id: startPointMarker
//                 coordinate: currentStartPoint
//                 anchorPoint.x: carImg.width/2
//                 anchorPoint.y: carImg.height
//                 sourceItem: Image {
//                     id: carImg
//                     source: "Image/Model3.png"
//                     width: 50
//                     height:50
//                 }
//             }

//             MapQuickItem {
//                 id: endPointMarker
//                 coordinate: QtPositioning.coordinate(18.519346774874595,73.8545525557375)
//                 anchorPoint.x: endPointImg.width/2
//                 anchorPoint.y: endPointImg.height
//                 sourceItem: Image {
//                     id: endPointImg
//                     source: "Image/pinrm.png"
//                     width: 40
//                     height: 40
//                 }
//             }

//             Component.onCompleted: {
//                 var startPoint = startPointMarker.coordinate;
//                 var endPoint = endPointMarker.coordinate;
//                 routeQuery.clearWaypoints();
//                 routeQuery.addWaypoint(startPoint);
//                 routeQuery.addWaypoint(endPoint);
//                 routeModel.update();
//             }

//             Rectangle {
//                 id: directionRect
//                 width: 320
//                 height: 53
//                 radius: 20
//                 color: "#37C757"
//                 // opacity: 0.7
//                 anchors.horizontalCenter: parent.horizontalCenter

//                 ColumnLayout {
//                     spacing: 5
//                     anchors.horizontalCenter: parent.horizontalCenter
//                     anchors.centerIn: parent

//                     Text {
//                         id: maneuverText
//                         Layout.fillWidth: true
//                         Layout.fillHeight: true
//                         text: "Calculating maneuver..."
//                     }
//                 }
//             }

//             Rectangle {
//                 id: maneuverRect
//                 width: 401
//                 height: 36
//                 radius: 10
//                 color: "#221D1D"
//                 opacity: 0.7
//                 anchors {
//                     horizontalCenter: parent.horizontalCenter
//                     bottom: parent.bottom
//                 }

//                 RowLayout {
//                     spacing: 10
//                     anchors.centerIn: parent

//                     Text {
//                         id: distanceText
//                         Layout.fillWidth: true
//                         Layout.fillHeight: true
//                         color:"#FFFFFF"
//                         font{
//                             family:"Inter"
//                             pixelSize:17
//                             bold:true
//                         }
//                         text: "Calculating distance..."
//                     }
//                     Image {
//                         source: "Image/send.png"
//                         Layout.preferredWidth: 33
//                         Layout.preferredHeight: 33
//                         Layout.fillWidth: true
//                     }

//                     Text {
//                         id: distanceTime
//                         Layout.fillWidth: true
//                         Layout.fillHeight: true
//                         color:"#FFFFFF"
//                         font{
//                             family:"Inter"
//                             pixelSize:17
//                             bold:true
//                         }
//                         text: "Calculating Time..."
//                     }
//                 }
//             }
//         }
//     }

//     Timer {
//         id: animationTimer
//         interval: 420
//         repeat: true
//         onTriggered: updateMarkerPosition()
//     }

//     PropertyAnimation {
//         id: bearingAnimation
//         target: mapView
//         property: "bearing"
//         duration: 200
//         easing.type: Easing.Linear
//     }

//     PropertyAnimation {
//         id: coordinateAnimation
//         target: startPointMarker
//         property: "coordinate"
//         duration: 400
//         easing.type: Easing.Linear
//     }

//     function startMarkerMovement(segments) {
//         currentSegmentIndex = 0;
//         currentCoordinateIndex = 0;
//         routeSegments = segments;
//         routeSegmentsModel.clear();

//         for (var i = 0; i < segments.length; i++) {
//             for (var j = 0; j < segments[i].path.length - 1; j++) {
//                 routeSegmentsModel.append({
//                                               segmentStartLat: segments[i].path[j].latitude,
//                                               segmentStartLng: segments[i].path[j].longitude,
//                                               segmentEndLat: segments[i].path[j + 1].latitude,
//                                               segmentEndLng: segments[i].path[j + 1].longitude,
//                                               isTraversed: false,
//                                               maneuver: segments[i].maneuver || { instructionText: "Continue", distanceToNextInstruction: 0 }
//                                           });
//             }
//         }

//         if (segments.length > 0 && segments[0].maneuver.instructionText) {
//             currentManeuver = segments[0].maneuver.instructionText;
//         } else {
//             currentManeuver = "Continue";
//         }

//         animationTimer.start();
//     }

//     function updateMarkerPosition() {
//         if (currentCoordinateIndex < routeSegmentsModel.count) {
//             var segment = routeSegmentsModel.get(currentCoordinateIndex);
//             var newCoordinate = QtPositioning.coordinate(segment.segmentEndLat, segment.segmentEndLng);
//             var currentCoordinate = startPointMarker.coordinate;
//             var bearing = calculateBearing(currentCoordinate, newCoordinate);

//             coordinateAnimation.from = currentCoordinate;
//             coordinateAnimation.to = newCoordinate;
//             coordinateAnimation.start();

//             bearingAnimation.from = mapView.bearing;
//             bearingAnimation.to = bearing;
//             bearingAnimation.start();

//             if (currentCoordinateIndex < routeSegmentsModel.count - maneuverAdvanceCoordinates) {
//                 var nextSegment = routeSegmentsModel.get(currentCoordinateIndex + maneuverAdvanceCoordinates);
//                 if (nextSegment.maneuver && nextSegment.maneuver.instructionText) {
//                     var directionText = nextSegment.maneuver.direction ? "(" + nextSegment.maneuver.direction + ") " : "";
//                     maneuverText.text = directionText + nextSegment.maneuver.instructionText;
//                 }
//                 else {
//                     maneuverText.text = "Continue";
//                 }
//             } else {
//                 if (currentCoordinateIndex === routeSegmentsModel.count - 1) {
//                     maneuverText.text = "Arrived at the destination";
//                 } else {
//                     maneuverText.text = "Continue";
//                 }
//             }

//             if (currentCoordinateIndex >= 0) {
//                 routeSegmentsModel.setProperty(currentCoordinateIndex, "isTraversed", true);
//             }

//             remainingDistance = calculateRemainingDistance(currentCoordinateIndex, newCoordinate);
//             distanceText.text = "Distance:" + (remainingDistance / 1000).toFixed(2) + " km";

//             var speedKmPerMin = 0.46;
//             var timeMinutes = remainingDistance / (speedKmPerMin * 1000);
//             if (timeMinutes < 60) {
//                 distanceTime.text = "In " + timeMinutes.toFixed(1) + " minutes";
//             } else {
//                 var hours = Math.floor(timeMinutes / 60);
//                 var minutes = timeMinutes % 60;
//                 distanceTime.text = "In " + hours + " hours " + minutes.toFixed(0) + " minutes";
//             }

//             currentCoordinateIndex++;

//         } else {
//             animationTimer.stop();
//         }
//     }

//     function calculateBearing(start, end) {
//         var startLat = start.latitude * Math.PI / 180.0;
//         var startLng = start.longitude * Math.PI / 180.0;
//         var endLat = end.latitude * Math.PI / 180.0;
//         var endLng = end.longitude * Math.PI / 180.0;

//         var dLng = endLng - startLng;
//         var y = Math.sin(dLng) * Math.cos(endLat);
//         var x = Math.cos(startLat) * Math.sin(endLat) -
//                 Math.sin(startLat) * Math.cos(endLat) * Math.cos(dLng);
//         var brng = Math.atan2(y, x);
//         brng = brng * 180.0 / Math.PI;
//         brng = (brng + 360.0) % 360.0;
//         return brng;
//     }

//     function calculateRemainingDistance(index, currentCoordinate) {
//         var distance = 0;
//         for (var i = index; i < routeSegmentsModel.count; i++) {
//             var segment = routeSegmentsModel.get(i);
//             var start = QtPositioning.coordinate(segment.segmentStartLat, segment.segmentStartLng);
//             var end = QtPositioning.coordinate(segment.segmentEndLat, segment.segmentEndLng);
//             distance += start.distanceTo(end);
//         }
//         return distance;
//     }
// }
