#include <QGuiApplication>
#include <QQmlEngine>
#include <QQmlComponent>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>
#include <QIcon>
#include <QDebug>
//#include <QQuickStyle>
//#include <QQuickWindow>
#include "game.h"

int main(int argc, char* argv[])
{
    // обход "QPainter::begin: Paint device returned engine == 0, type: 3" - ничего не помогло
    // pro: #widgets quickcontrols2
    //QQuickStyle::setStyle("Fusion");
    //QQuickStyle::setStyle("Basic");
    //QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
    //QCoreApplication::setAttribute(Qt::AA_UseSoftwareOpenGL);
    //QQuickWindow::setSceneGraphBackend("software");
    //qputenv("QT_QPA_PLATFORM", "windows:darkmode=0");

    QGuiApplication app(argc, argv);

    app.setWindowIcon(QPixmap::fromImage(QImage(":/grid.png")));

    QQmlApplicationEngine engine;

    // исключаем предупреждения - свойство "game" должно быть доступно сразу после создания компонентов
    engine.rootContext()->setContextProperty("game", nullptr);

    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    Game game;
    QObject *gameAreaObject = nullptr;
    for (auto o : engine.rootObjects())
    {
        gameAreaObject = o->findChild<QObject *>("gameArea");
        if (gameAreaObject != nullptr)
            break;
    }
    auto gameArea = qobject_cast<QQuickItem *>(gameAreaObject);
    if (gameArea != nullptr)
        game.setArea(&engine, gameArea);
    engine.rootContext()->setContextProperty("game", &game);

    return app.exec();
}
