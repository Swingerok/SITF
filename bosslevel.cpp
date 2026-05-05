#include "bosslevel.h"

BossLevel::BossLevel(QWidget *parent) :
    Level(parent)
{
    timer->stop();
    disconnect(timer, &QTimer::timeout, this, &BossLevel::distanceToEnemySender);
    disconnect(wise, &Wise::damaged, this, &Level::damageWise);

    connect(wise, &Wise::damaged, this, &BossLevel::damageWise);
    wise->moveBy(-450, 0);
    boss = new Boss(scene, wise);
    connect(this, &Level::destroy, boss, &Object::destroy);
    connect(boss, &Object::destroy_signal, scene, &Scene::destroy);
    boss->setPos(start.x() + 300, start.y() - 300);
    enemies.append(boss);
    enemies.append(boss->segments().at(0));
    enemies.append(boss->segments().at(1));

    portalTimer = new QTimer();

    connect(portalTimer, &QTimer::timeout, this, &BossLevel::teleport);

    portalTimer->start(10);
}

BossLevel::~BossLevel()
{
    portalTimer->stop();

    disconnect(portalTimer, &QTimer::timeout, this, &BossLevel::teleport);

    delete portalTimer;
}

void BossLevel::damageWise(const int &val)
{
    scene->damageWise(val);
    if (wise->getHp() <= val) {    //игра окончена
        timer->stop();
        victoryTimer->stop();
        disconnect(this, &Level::enableDiflect, wise, &Wise::enableDiflect);
        disconnect(wise, &Wise::damaged, this, &BossLevel::damageWise);
        disconnect(scene, &Scene::signalTargetCoordinate, hand, &Hand::slotTarget);
        disconnect(victoryTimer, &QTimer::timeout, this, &BossLevel::victoryCheckSlot);

        enemies.clear();
        emit destroy();
        emit closed(this);

        return;
    }
    repaint();
}

void BossLevel::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_A || event->key() == Qt::Key_D) {
        moveBack(event);
    }
}

void BossLevel::paintEvent(QPaintEvent *e)
{
    QMainWindow::paintEvent(e);

    QPainter painter(this);

    paintStuff(painter);
}

void BossLevel::paintStuff(QPainter &painter)
{
    painter.drawPixmap(0, 0, back.map(), back.position().x(), back.position().y(), 0, 0);
    //painter.drawImage(300, 100, scene->getHpBar());
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::blue);
    painter.drawRect(1895, 615, 6, 200);
    painter.setBrush(Qt::red);
    painter.drawRect(45, 615, 6, 200);
}

void BossLevel::teleport()
{
    QList<QGraphicsItem *> objects = scene->items(QPolygonF() << QPoint(1875, 615) << QPoint(1905, 615) << QPoint(1905, 815) << QPoint(1875, 815));

    tpItems(objects, QPoint(61, 715));

    objects = scene->items(QPolygonF() << QPoint(30, 615) << QPoint(60, 615) << QPoint(60, 815) << QPoint(30, 815));

    tpItems(objects, QPoint(1840, 715));
}

void BossLevel::tpItems(QList<QGraphicsItem*>& objects, const QPoint& point)
{
    for (auto obj : objects) {
        obj->setPos(point);
    }
}

void BossLevel::moveBack(QKeyEvent *event)
{
    if (wise == nullptr || boss == nullptr) {
        return;
    }
    cameraHandle(200, 900);
    wise->move(event);
    int backStep = 10;
    if (event->key() == Qt::Key_A) {
        backStep = -10;
    }
    back.setPosition(QPoint(back.position().x() + backStep, back.position().y()));  // передвигаем карту
    if (back.position().x() == 5) {                                                 //
        back.setPosition(QPoint(back.position().x() + 1420, back.position().y()));  // зацикливаем
    } else if (back.position().x() == 2345) {                                       // карту
        back.setPosition(QPoint(back.position().x() - 1420, back.position().y()));  //
    }
    if ((wise->getLeft() && !wise->direction()) || (wise->getRight() && wise->direction())) {   //передвигаем объекты
        for (QGraphicsItem *item : scene->items()) {
            if (item != wise && item != hand && !boss->hasItem(item)) {
                item->moveBy(-backStep / 2, 0);
            }
        }
    }
    repaint();
}
