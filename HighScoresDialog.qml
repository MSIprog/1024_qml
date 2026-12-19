import QtQuick 2.14
import QtQuick.Controls 2.14

Dialog {
    id: dialog
    modal: true
    standardButtons: Dialog.Ok
    property alias model: tableView.model
    property var columnWidths: [availableWidth * 0.1, availableWidth * 0.2, availableWidth * 0.7]

    Column {
        Rectangle {
            width: dialog.availableWidth
            height: headerView.height
            color: "black"

            Row {
                id: headerView
                spacing: 1
                bottomPadding: 1

                Repeater {
                    model: ["N", "Score", "Date"]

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
            color: "black"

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
            }
        }
    }
}
