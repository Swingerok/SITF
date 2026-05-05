#include "boss.h"

Boss::Boss(Scene *scene, Wise *wise) :
    Enemy{7, scene, 200, QPixmap(":/stuff/zoom1.png"), wise}
{
    scene->addItem(this);
    faces.push_back(QPixmap(":/stuff/zoom3.png"));
    faces.push_back(QPixmap(":/stuff/zoom2.png"));

    frontTimer = new QTimer();
    backTimer = new QTimer();

    connect(frontTimer, &QTimer::timeout, this, &Boss::frontGun);
    connect(backTimer, &QTimer::timeout, this, &Boss::backGun);

    frontTimer->start(3000);
    backTimer->start(4000);

    Segment *seg = new Segment(QPixmap(":/stuff/porridge.png"), scene, wise, 0);
    seg->setParentItem(this);
    _segments.append(seg);
    seg->setPos(0, -100);
    connect(seg, &Segment::destroyed, this, &Boss::defenceBroken);

    seg = new Segment(QPixmap(":/stuff/porridge.png"), scene, wise, 1);
    seg->receive_damage(1);
    _segments.append(seg);
    seg->setParentItem(this);
    seg->setPos(-1100, -50);
    connect(seg, &Segment::destroyed, this, &Boss::defenceBroken);
}

Boss::~Boss()
{
    delete frontTimer;
    delete backTimer;
    for (auto segment : _segments) {
        if (segment != nullptr) {
            disconnect(segment, &Segment::destroyed, this, &Boss::defenceBroken);
            _segments.removeOne(segment);
            delete segment;
        }
    }

}

void Boss::frontGun()
{
    Bullet *bullet = new Bullet(_scene, mapToScene(QPoint(0, 360)), rotation(), target,
                                BulletParams{.image = QPixmap(":/stuff/tide.png"), .damage = 1, .speed = 3});

    bullet->setRotation(-180);

    _scene->addItem(bullet);
}

void Boss::backGun()
{
    Bullet *bullet = new Bullet(_scene, mapToScene(QPoint(300, 340)), -rotation(), target,
                                BulletParams{.image = QPixmap(":/stuff/tide.png"), .damage = 1, .speed = 2});
    _scene->addItem(bullet);
}


void Boss::defenceBroken(const int& id)        //сегмент уничтожается и босс теряет армор
{
    _segments.removeAt(id);
    frontTimer->stop();
    frontGun();
    frontTimer->start(3000 - 1000 * (2 - _segments.size()));
    backTimer->stop();
    backTimer->start(4000 - 1000 * (2 - _segments.size()));
    Object::initSprite(faces.pop());
    Unit::reduceArmor(10);
    Unit::receive_damage(50);
    }


const QList<Segment*> &Boss::segments()
{
    return _segments;
}

bool Boss::hasItem(QGraphicsItem *item)
{
    if (item == this || _segments.contains(qgraphicsitem_cast<Segment*>(item))) {
        return 1;
    }
    return 0;
}
