#pragma once

#include <QObject>
#include <QQuickItem>
#include <QQmlEngine>
#include <QAbstractItemModel>

class Game : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int score READ getScore NOTIFY scoreChanged)
    Q_PROPERTY(int maxScore READ getMaxScore NOTIFY maxScoreChanged)
    Q_PROPERTY(QAbstractItemModel *highScores READ getHighScores CONSTANT)

public:
    Game(QObject *a_parent = nullptr);

    void setArea(QQmlEngine *a_engine, QQuickItem *a_area);

signals:
    void scoreChanged();
    void maxScoreChanged();

public slots:
    QColor getItemColor(int a_power);
    QString getItemText(int a_power);
    void clear();
    // del
    bool canMove(QPoint a_movement);
    void move(int a_offsetX, int a_offsetY);
    void mergeItems();
    QList<QObject *> getItems();
    QQuickItem *createItem();
    bool hasErrorCreatingItem();
    bool isVictory();
    void saveResult();

private:
    QQuickItem *createItem(QPoint a_coords);
    void setItemCoords(QQuickItem *a_item, QPoint a_coords);
    QPoint findNextCoords(QPoint a_coords, int a_power, QPoint a_movement);
    void moveItems(QPoint a_movement);
    void moveItems(const std::vector<QPoint> &a_coords, const QPoint &a_movement);
    QQuickItem *getFrontItem(size_t a_cellIndex);
    QQuickItem *getFrontItem(QPoint a_coords);
    bool isFrontItem(QQuickItem *a_item); // isCurrentItem
    std::vector<QQuickItem *> &getCellItems(QPoint a_coords);
    QPoint getItemCoords(QQuickItem *a_item);
    int getItemPower(QQuickItem *a_item);
    void setItemPower(QQuickItem *a_item, int a_power);
    void setItemMergedPower(QQuickItem *a_item, int a_power);
    int getScore();
    int getMaxScore();
    QAbstractItemModel *getHighScores();

    QQmlEngine *m_engine = nullptr;
    QQuickItem *m_area = nullptr;
    std::array<std::vector<QQuickItem *>, 16> m_allItems;
    int m_maxScore = -1;
    int m_score = 0;
    bool m_errorCreatingItem = false;
};
