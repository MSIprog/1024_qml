import QtQuick 2.14

Rectangle {
    id: gameItem
    radius: width / 20
    color: game != null ? game.getItemColor(power) : "black"
    property int row
    property int column
    property int power: 1
    property int mergedPower: 1
    property bool animate: true
    signal animationStarted
    signal animationFinished

    Text {
        anchors.centerIn: parent
        color: "white"
        font.pixelSize: parent.height / 2.5
        text: game != null ? game.getItemText(power) : "?"
    }

    Behavior on x {
        enabled: animate

        SmoothedAnimation {
            velocity: gameItem.width * 10
            onRunningChanged: running ? animationStarted() : animationFinished()
        }
    }

    Behavior on y {
        enabled: animate

        SmoothedAnimation {
            velocity: gameItem.width * 10
            onRunningChanged: running ? animationStarted() : animationFinished()
        }
    }

    Behavior on color {
        enabled: animate

        ColorAnimation {
            duration: 200
        }
    }
}
