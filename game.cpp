#include <QtMath>
#include <QRandomGenerator>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QCryptographicHash>
#include <QDir>
#include <QDateTime>
#include <QStandardItemModel>
#include "game.h"

static bool coordsAreValid(const QPoint &a_point)
{
    return a_point.x() >= 0 && a_point.x() < 4 && a_point.y() >= 0 && a_point.y() < 4;
}

static QPoint cellIndexToCoords(size_t a_cellIndex)
{
    return QPoint((int)a_cellIndex % 4, (int)a_cellIndex / 4);
}

static size_t coordsToCellIndex(const QPoint &a_point)
{
    return a_point.y() * 4 + a_point.x();
}

Game::Game(QObject *a_parent) : QObject(a_parent)
{
}

void Game::setArea(QQmlEngine *a_engine, QQuickItem *a_area)
{
    m_engine = a_engine;
    m_area = a_area;

    // читаем таблицу рекордов

    // определяем путь к файлу SQLite
    QDir dir(m_engine->offlineStoragePath() + "/Databases");
    if (!dir.exists())
        dir.mkpath(".");

    // определяем имя файла SQLite, так чтобы это работало из QML (вычисляем MD5-хеш от имени БД)
    QString databaseName = "1024db";
    QByteArray hash = QCryptographicHash::hash(databaseName.toUtf8(), QCryptographicHash::Md5).toHex();
    QString fileName = dir.filePath(QString::fromLatin1(hash) + ".sqlite");

    auto database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName(fileName);
    if (!database.open())
        return;
    QSqlQuery query;
    if (!query.exec("CREATE TABLE IF NOT EXISTS scores(score NUMBER, date_time TEXT)"))
        return;
    if (!query.exec("SELECT max(score) FROM scores") || !query.first())
        return;
    m_maxScore = query.value(0).toInt();
    emit maxScoreChanged();

    // для отладки
    /*createItem({0, 0});
    createItem({0, 1});
    createItem({0, 2});
    createItem({0, 3});
    down();
    mergeItems();*/
}

QColor Game::getItemColor(int a_power)
{
    static std::vector<QColor> palette = {
        Qt::white,
        Qt::darkGreen, // 2
        Qt::darkBlue,
        Qt::darkCyan,
        Qt::blue,
        Qt::magenta,
        Qt::red,
        Qt::darkYellow,
        Qt::yellow,
        Qt::green,
        Qt::cyan // 1024
    };
    if (a_power < 0 || a_power > 10)
        return Qt::white;
    return palette[a_power];
}

QString Game::getItemText(int a_power)
{
    return QString::number((int)qPow(2, a_power));
}

void Game::clear()
{
    for (auto &cellItems : m_allItems)
    {
        for (auto item : cellItems)
            item->deleteLater();
        cellItems.clear();
    }
    m_score = 0;
    emit scoreChanged();
    m_errorCreatingItem = false;
}

bool Game::canMove(QPoint a_movement)
{
    for (size_t i = 0; i < m_allItems.size(); i++)
    {
        auto frontItem = getFrontItem(i);
        if (frontItem == nullptr)
            continue;
        auto coords = cellIndexToCoords(i);
        auto nextCoords = findNextCoords(coords, getItemPower(frontItem), a_movement);
        if (nextCoords != coords)
            return true;
    }
    return false;
}

void Game::move(int a_offsetX, int a_offsetY)
{
    if (a_offsetX == 0 && a_offsetY == 0)
        return;
    moveItems(QPoint(a_offsetX, a_offsetY));
}

void Game::mergeItems()
{
    for (auto &cellItems : m_allItems)
    {
        for (size_t i = 1; i < cellItems.size(); i++)
            cellItems[i]->deleteLater();
        if (!cellItems.empty())
            cellItems.resize(1);
    }
}

QList<QObject *> Game::getItems()
{
    QList<QObject *> result;
    for (auto &cellItems : m_allItems)
        for (auto item : cellItems)
            result.append(item);
    return result;
}


QQuickItem *Game::createItem()
{
    std::vector<QPoint> freeCells;
    for (size_t i = 0; i < m_allItems.size(); i++)
        if (m_allItems[i].empty())
            freeCells.push_back(cellIndexToCoords(i));
    if (freeCells.empty())
    {
        m_errorCreatingItem = true;
        return nullptr;
    }
    auto index = (size_t)QRandomGenerator::global()->bounded((int)freeCells.size());
    return createItem(freeCells[index]);
}

bool Game::hasErrorCreatingItem()
{
    return m_errorCreatingItem;
}

bool Game::isVictory()
{
    for (auto &cellItems : m_allItems)
        for (auto item : cellItems)
            if (getItemPower(item) >= 10)
                return true;
    return false;
}

void Game::saveResult()
{
    QSqlQuery query;
    query.prepare("INSERT INTO scores (score, date_time) VALUES (:score, :date_time)");
    query.bindValue(":score", m_score);
    query.bindValue(":date_time", QDateTime::currentDateTime().toString());
    if (!query.exec())
        return;
    if (m_score > m_maxScore)
    {
        m_maxScore = m_score;
        emit maxScoreChanged();
    }
}

QAbstractItemModel *Game::getHighScores()
{
    auto result = new QStandardItemModel(this);
    QSqlQuery query;
    if (!query.exec("SELECT score, date_time FROM scores ORDER BY score DESC LIMIT 10"))
        return result;
    int row = 0;
    while(query.next())
        result->appendRow({
                           new QStandardItem(QString::number(++row)),
                           new QStandardItem(QString::number(query.value(0).toInt())),
                           new QStandardItem(query.value(1).toString())
        });
    return result;
}

// private:

QQuickItem *Game::createItem(QPoint a_coords)
{
    if (m_engine == nullptr)
        return nullptr;
    QQmlComponent component(m_engine, QUrl("qrc:/GameItem.qml"));
    auto item = qobject_cast<QQuickItem *>(component.beginCreate(m_engine->rootContext()));
    if (item == nullptr)
        return nullptr;
    m_allItems[coordsToCellIndex(a_coords)].push_back(item);
    item->setParentItem(m_area);
    setItemPower(item, 1);
    setItemCoords(item, a_coords);
    component.completeCreate();
    return item;
}

void Game::setItemCoords(QQuickItem *a_item, QPoint a_coords)
{
    a_item->setProperty("row", a_coords.y());
    a_item->setProperty("column", a_coords.x());
}

QPoint Game::findNextCoords(QPoint a_coords, int a_power, QPoint a_movement)
{
    a_coords += a_movement;
    while (coordsAreValid(a_coords))
    {
        auto &items = m_allItems[coordsToCellIndex(a_coords)];
        if (!items.empty())
        {
            // если слияние в этой ячейке уже произошло или в ней находится элемент с другим значением
            if (items.size() != 1 || getItemPower(items.front()) != a_power)
                return a_coords - a_movement;
        }
        a_coords += a_movement;
    }
    return a_coords - a_movement;
}

void Game::moveItems(QPoint a_movement)
{
    if (a_movement.x() != 0)
    {
        for (int row = 0; row < 4; row++)
        {
            std::vector<QPoint> rowItems;
            for (int column = 0; column < 4; column++)
            {
                auto coords = QPoint(column, row);
                if (!getCellItems(coords).empty())
                    rowItems.push_back(coords);
            }
            if (a_movement.x() > 0)
                std::reverse(rowItems.begin(), rowItems.end());
            moveItems(rowItems, a_movement);
        }
    }
    else
    {
        for (int column = 0; column < 4; column++)
        {
            std::vector<QPoint> columnItems;
            for (int row = 0; row < 4; row++)
            {
                auto coords = QPoint(column, row);
                if (!getCellItems(coords).empty())
                    columnItems.push_back(coords);
            }
            if (a_movement.y() > 0)
                std::reverse(columnItems.begin(), columnItems.end());
            moveItems(columnItems, a_movement);
        }
    }
}

void Game::moveItems(const std::vector<QPoint> &a_coords, const QPoint &a_movement)
{
    for (auto &coords : a_coords)
    {
        auto nextCoords = coords + a_movement;
        if (!coordsAreValid(nextCoords))
            continue;
        auto movingItem = getFrontItem(coords);
        nextCoords = findNextCoords(coords, getItemPower(movingItem), a_movement);
        auto movingItems = getCellItems(coords);
        for (auto item : movingItems)
        {
            setItemCoords(item, nextCoords);
            item->setProperty("z", 0);
        }
        m_allItems[coordsToCellIndex(coords)].clear();
        auto existingItem = getFrontItem(nextCoords);
        auto &nextItems = m_allItems[coordsToCellIndex(nextCoords)];
        nextItems.insert(nextItems.end(), movingItems.begin(), movingItems.end());
        if (existingItem != nullptr)
        {
            auto power = getItemPower(existingItem) + 1;
            m_score += qPow(2, power);
            emit scoreChanged();
            setItemPower(existingItem, power);
            setItemMergedPower(movingItem, power);

            existingItem->setProperty("z", 1);
        }
    }
}

QQuickItem *Game::getFrontItem(size_t a_cellIndex)
{
    auto items = m_allItems[a_cellIndex];
    if (items.empty())
        return nullptr;
    return items.front();
}

QQuickItem *Game::getFrontItem(QPoint a_coords)
{
    return getFrontItem(coordsToCellIndex(a_coords));
}

bool Game::isFrontItem(QQuickItem *a_item)
{
    auto coords = getItemCoords(a_item);
    return getCellItems(coords).front() == a_item;
}

std::vector<QQuickItem *> &Game::getCellItems(QPoint a_coords)
{
    return m_allItems[coordsToCellIndex(a_coords)];
}

QPoint Game::getItemCoords(QQuickItem *a_item)
{
    for (size_t i = 0; i < m_allItems.size(); i++)
    {
        auto &cellItems = m_allItems[i];
        if (std::find(cellItems.begin(), cellItems.end(), a_item) != cellItems.end())
            return cellIndexToCoords(i);
    }
    Q_ASSERT(false);
    return {};
}

int Game::getItemPower(QQuickItem *a_item)
{
    return a_item->property("mergedPower").toInt();
}

void Game::setItemPower(QQuickItem *a_item, int a_power)
{
    a_item->setProperty("power", a_power);
    a_item->setProperty("mergedPower", a_power);
}

void Game::setItemMergedPower(QQuickItem *a_item, int a_power)
{
    a_item->setProperty("mergedPower", a_power);
}

int Game::getScore()
{
    return m_score;
}

int Game::getMaxScore()
{
    return m_maxScore;
}
