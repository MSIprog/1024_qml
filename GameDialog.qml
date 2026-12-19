import QtQuick 2.14
import QtQuick.Controls 2.14

Dialog {
    id: gameDialog
    modal: true
    closePolicy: Popup.NoAutoClose
    property alias text: dialogText.text
    property alias textColor: dialogText.color
    property alias fontSize: dialogText.font.pixelSize
    property var buttonLabels
    property var buttonIcons
    property int clickedButtonIndex: -1

    footer: Item {
        height: gameDialog.fontSize
        anchors.horizontalCenter: parent.horizontalCenter

        Row {
            anchors.centerIn: parent
            spacing: gameDialog.fontSize / 5

            Repeater {
                model: gameDialog.buttonLabels

                Button {
                    text: modelData
                    icon.source: buttonIcons[index]
                    icon.color: "transparent"

                    onClicked: {
                        clickedButtonIndex = index
                        gameDialog.close()
                    }
                }
            }
        }
    }

    Overlay.modal: Rectangle {
        color: "#80000000"
    }

    Text {
        id: dialogText
        anchors.fill: parent
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    onOpened: clickedButtonIndex = -1
}
