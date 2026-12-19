import QtQuick 2.14
import QtQuick.Controls 2.14

Rectangle {
    id: gameArea
    objectName: "gameArea"
    focus: true
    property real size: 400
    property real cellSize: (size - size / 20) / 4
    property real cellSpacing: size / 100
    property var gameContextProperty: game
    property int animationCount: 0
    // продолжили после победы
    property bool continueAfterVictory: false

    Grid
    {
        anchors.fill: parent
        columns: 4
        spacing: gameArea.cellSpacing
        anchors.margins: spacing

        Repeater {
            model: 16

            Rectangle {
                width: gameArea.cellSize
                height: width
                color: "lightGray"
            }
        }
    }

    Image {
        id: arrow
        source: "qrc:/right_arrow.png"
        z: 10
        opacity: 0.5
        visible: false
        anchors.fill: parent
        anchors.margins: gameArea.cellSize
    }

    GameDialog {
        id: victoryDialog
        width: gameArea.width
        height: gameArea.height
        fontSize: gameArea.cellSize
        text: "Victory!"
        textColor: "darkGreen"
        buttonLabels: ["Continue", "New game"]
        buttonIcons: ["qrc:/grid.png", "qrc:/clear.png"]
        onClosed: {
            if (clickedButtonIndex == 0)
            {
                continueAfterVictory = true
                gameArea.createItem()
                gameArea.createItem()
            }
            else if (clickedButtonIndex == 1)
                startNewGame()
        }
    }

    GameDialog {
        id: defeatDialog
        width: gameArea.width
        height: gameArea.height
        fontSize: gameArea.cellSize
        text: "Defeat"
        textColor: "darkRed"
        buttonLabels: ["New game"]
        buttonIcons: ["qrc:/clear.png"]
        onClosed: startNewGame()
    }

    MouseArea {
        anchors.fill: parent
        enabled: gameArea.animationCount == 0
        property real pressedX
        property real pressedY
        property int offsetX
        property int offsetY

        onPressed: {
            pressedX = mouseX
            pressedY = mouseY
        }

        onReleased: {
            arrow.visible = false
            game.move(offsetX, offsetY)
            gameArea.updateGeometry()
        }

        onPositionChanged: {
            var deltaX = mouseX - pressedX
            var deltaY = mouseY - pressedY
            if (Math.abs(deltaX) < gameArea.cellSize / 2 && Math.abs(deltaY) < gameArea.cellSize / 2)
            {
                arrow.visible = false
                offsetX = 0
                offsetY = 0
                return
            }
            if (Math.abs(deltaX) > Math.abs(deltaY) * 2) {
                arrow.visible = true
                if (deltaX > 0)
                {
                    offsetX = 1
                    arrow.rotation = 0
                }
                else
                {
                    offsetX = -1
                    arrow.rotation = 180
                }
            }
            else if (Math.abs(deltaY) > Math.abs(deltaX) * 2) {
                arrow.visible = true
                if (deltaY > 0)
                {
                    offsetY = 1
                    arrow.rotation = 90
                }
                else
                {
                    offsetY = -1
                    arrow.rotation = -90
                }
            }
        }
    }

    function createItem() {
        if (game == null)
            return
        var item = game.createItem()
        if (item === null)
            return
        item.animate = false
        updateItemGeometry(item)
        item.animate = true
        item.animationStarted.connect(function() {
            animationCount++
        })
        item.animationFinished.connect(function() {
            animationCount--
        })
    }

    function startNewGame() {
        if (game == null)
            return
        continueAfterVictory = false
        game.clear()
        createItem()
        createItem()
    }

    onGameContextPropertyChanged: startNewGame()

    onAnimationCountChanged: {
        if (animationCount != 0)
            return;
        game.mergeItems()

        // проверяем победу
        if (!continueAfterVictory && game.isVictory())
        {
            game.saveResult()
            victoryDialog.open()
            // алгоритм продолжается в victoryDialog.onClosed
            return
        }

        // создаем новые элементы
        createItem()
        createItem()

        // проверяем поражение
        // если было невозможно создать новые элементы на строках выше,
        // то game.hasErrorCreatingItem, и это означает поражение
        if (game.hasErrorCreatingItem())
            defeatDialog.open()
    }

    function updateItemGeometry(item) {
        item.x = gameArea.cellSpacing + item.column * (gameArea.cellSize + gameArea.cellSpacing)
        item.y = gameArea.cellSpacing + item.row * (gameArea.cellSize + gameArea.cellSpacing)
        item.width = gameArea.cellSize
        item.height = gameArea.cellSize
    }

    function updateGeometry() {
        var items = game.getItems()
        for (var i = 0; i < items.length; i++)
            updateItemGeometry(items[i])
    }

    onFocusChanged: focus = true

    Keys.onUpPressed: {
        if (animationCount != 0)
            return
        game.move(0, -1)
        updateGeometry()
    }

    Keys.onDownPressed: {
        if (animationCount != 0)
            return
        game.move(0, 1)
        updateGeometry()
    }

    Keys.onLeftPressed: {
        if (animationCount != 0)
            return
        game.move(-1, 0)
        updateGeometry()
    }

    Keys.onRightPressed: {
        if (animationCount != 0)
            return
        game.move(1, 0)
        updateGeometry()
    }

    function updateGeometryImmediately() {
        if (game == null)
            return
        var items = game.getItems()
        for (var i = 0; i < items.length; i++) {
            var item = items[i]
            item.animate = false
            updateItemGeometry(item)
            item.animate = true
        }
    }

    onWidthChanged: {
        if (animationCount == 0)
            updateGeometryImmediately()
    }

    onHeightChanged: {
        if (animationCount == 0)
            updateGeometryImmediately()
    }
}
