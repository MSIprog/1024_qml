import QtQuick 2.14
import QtQuick.Controls 2.14

Dialog {
    id: dialog
    modal: true
    property alias model: tableView.model
    property var columnWidths: [availableWidth * 0.1, availableWidth * 0.2, availableWidth * 0.7]

    footer: Item {
        implicitHeight: button.implicitHeight * 1.5

        Button {
            id: button
            anchors.centerIn: parent
            text: "Return to game"
            icon.source:  "qrc:/grid.png"
            icon.color: "transparent"

            onClicked: dialog.accept()
        }
    }

    Column {
        Rectangle {
            width: dialog.availableWidth
            height: headerView.height
            color: game != null ? game.getGridColor() : "black"

            Row {
                id: headerView
                spacing: 1
                bottomPadding: 1

                Repeater {
                    model: ["#", "Score", "Date"]

                    delegate: Rectangle {
                        width: dialog.columnWidths[index]
                        implicitHeight: headerText.implicitHeight * 2
                        color: palette.base

                        Text {
                            id: headerText
                            anchors.centerIn: parent
                            text: modelData
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.bold: true
                        }
                    }
                }
            }
        }

        Rectangle {
            width: dialog.availableWidth
            height: tableView.contentHeight
            color: game != null ? game.getGridColor() : "black"

            TableView {
                id: tableView
                anchors.fill: parent
                columnSpacing: 1
                rowSpacing: 1
                interactive: false

                columnWidthProvider: function (column) {
                    return dialog.columnWidths[column]
                }

                delegate: Rectangle {
                    implicitHeight: text.implicitHeight * 2
                    color: palette.base

                    Text {
                        id: text
                        anchors.centerIn: parent
                        text: display
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AsNeeded
                }

                onWidthChanged: forceLayout()
            }
        }
    }
}
