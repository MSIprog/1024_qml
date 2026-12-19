import QtQuick 2.14
import QtQuick.Controls 2.14

ApplicationWindow {
    id: rootWindow
    title: "1024"
    width: 400
    height: 500
    minimumWidth: 300
    minimumHeight: 300
    visible: true
    property real bottomBarHeight: statusBarText.height + buttons.height

    Column {
        anchors.centerIn: parent
        spacing: rootWindow.bottomBarHeight / 10

        GameArea {
            id: gameArea
            size: Math.min(rootWindow.width, rootWindow.height - rootWindow.bottomBarHeight - parent.spacing * 3)
            width: size
            height: size
        }

        Item {
            width: gameArea.size
            height: statusBarText.height

            Text {
                id: statusBarText
                anchors.centerIn: parent
                verticalAlignment: Text.AlignVCenter
                text: getScoreString()

                function getScoreString() {
                    if (game == null)
                        return ""
                    var result = "Score: " + game.score.toString()
                    if (game.maxScore !== -1)
                        result += " Top: " + game.maxScore
                    return result
                }
            }
        }

        Item {
            width: gameArea.size
            height: buttons.height

            Row {
                id: buttons
                anchors.centerIn: parent
                spacing: 10

                Button {
                    text: "New game"
                    icon.source: "qrc:/clear.png"
                    icon.color: "transparent"

                    onClicked: gameArea.startNewGame()
                }

                Button {
                    text: "High scores"
                    icon.source: "qrc:/top.png"
                    icon.color: "transparent"

                    onClicked: {
                        dialog.model = game.highScores
                        dialog.open()
                    }
                }
            }
        }
    }

    HighScoresDialog {
        id: dialog
        width: parent.width
        height: parent.height
    }
}
