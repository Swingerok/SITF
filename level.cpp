#include "level.h"
#include "ui_level.h"

Level::Level(QWidget *parent) :
    QMainWindow(parent),
    display(0, 0, 1920, 1080)
   ,ui(new Ui::Level), _victory(0)
{
    setAttribute(Qt::WA_DeleteOnClose);
    ui->setupUi(this);

    start = QPoint(display.width() / 2 - 115, display.height() / 2 + 105);

    this->resize(display.width(), display.height());
    this->setFixedSize(display.width(), display.height());

    scene = new Scene();

    back.setPosition(QPoint(145, 0));

    hand = new Hand(scene);

    wise = new Wise(scene, start);

    wise->setHand(hand);

    connect(this, &Level::enableDiflect, wise, &Wise::enableDiflect);
    connect(wise, &Wise::damaged, this, &Level::damageWise);

    ui->graphicsView->setGeometry(display);
    ui->graphicsView->setStyleSheet("background: transparent");
    ui->graphicsView->setFrameStyle(QFrame::NoFrame);
    ui->graphicsView->setScene(scene);
    scene->setSceneRect(ui->graphicsView->rect());

    ui->graphicsView->setMouseTracking(true);

    scene->addItem(wise);
    scene->addItem(hand);
    hand->setPos(start.x() + 160, start.y() + 70);

    wise->setZValue(0);
    hand->setZValue(1);
    ui->graphicsView->show();

    connect(scene, &Scene::signalTargetCoordinate, hand, &Hand::slotTarget);

    timer = new QTimer(this);
    victoryTimer = new QTimer(this);

    connect(timer, &QTimer::timeout, this, &Level::distanceToEnemySender);
    connect(victoryTimer, &QTimer::timeout, this, &Level::victoryCheckSlot);

    timer->start(10);

    victoryTimer->start(10);
}

Level::~Level()
{
    delete victoryTimer;
    delete scene;
    delete ui;
    delete timer;
}

bool Level::victory()
{
    return _victory;
}

void Level::addWeakEnemy(const QPoint &pos)
{
    WeakEnemy *enemy = new WeakEnemy(scene, wise);
    connect(enemy, &CommonEnemy::giveBullet, this, &Level::addBullet);
    connect(this, &Level::destroy, enemy, &Object::destroy);
    scene->addItem(enemy);
    enemy->setPos(pos); //start.x() + 1000, start.y() + 60
    enemy->setZValue(-1);
    enemies.append(enemy);
}

void Level::addStrongEnemy(const QPoint &pos)
{
    StrongEnemy *enemy = new StrongEnemy(scene, wise);
    connect(enemy, &CommonEnemy::giveBullet, this, &Level::addBullet);
    connect(this, &Level::destroy, enemy, &Object::destroy);
    scene->addItem(enemy);
    enemy->setPos(pos); //start.x() + 1150, start.y() - 160
    enemy->setZValue(-1);
    enemies.append(enemy);
}

void Level::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        handleDiflect();
    } else if (event->button() == Qt::RightButton) {
        handleAttack();
    }
}


void Level::handleDiflect()
{
    if (!wise->attacked()) {
        FireBall *fireball = new FireBall(scene, hand);
        connect(fireball, &FireBall::signalCheckItem, this, &Level::slotDamageEnemy); //disconnect
        scene->addItem(fireball);
        wise->attack();
    }
}

void Level::handleAttack()
{
    if (!wise->diflected()) {
        Diflector *dif = new Diflector(scene);
        dif->setParentItem(hand);
        dif->setPos(dif->mapToParent(60, -20));
        dif->setRotation(dif->rotation() - 20);
        connect(dif, &Diflector::deflect, this, &Level::removeBullet); //disconnect
        wise->diflect();
    }
}

void Level::mouseMoveEvent(QMouseEvent *event)
{
    emit scene->signalTargetCoordinate(event->globalPos()); //передача координат мыши графической сцене
}

void Level::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_A || event->key() == Qt::Key_D) {
        moveBack(event);
    }
}

void Level::moveBack(QKeyEvent *event)
{
    if (wise == nullptr) {
        return;
    }
    cameraHandle(540, 1097);
    wise->move(event);
    setBorders(15, 2345);
    repaint();
}

void Level::cameraHandle(const int &left, const int &right)
{
    if (!(wise->pos().x() >= left)) { //левее границы
        wise->setLeft(false);
    } else {
        wise->setLeft(true);
    }
    if (!(wise->pos().x() <= right)) { //правее границы
        wise->setRight(false);
    } else {
        wise->setRight(true);
    }
}

void Level::setBorders(const int &left, const int &right)
{
    int step = 10;
    if (wise->getLeft() && !wise->direction()) {
        step = -10;
    }
    if ((wise->getLeft() && !wise->direction()) || (wise->getRight() && wise->direction())) { //если задета граница, перемещаем карту
        if (!(back.position().x() == left && step < 0) && !(back.position().x() == right && step > 0)) { // ограничиваем карту
            back.setPosition(QPoint(back.position().x() + step, back.position().y()));
            for (auto item : scene->items()) {
                if (item != wise && item != hand) {
                    item->moveBy(-step, 0);
                }
            }
        }
    }
}

void Level::paintEvent(QPaintEvent *e)
{
    QMainWindow::paintEvent(e);

    QPainter painter(this);

    paintStuff(painter);
}

void Level::paintStuff(QPainter &painter)
{
    painter.drawPixmap(back.position(), back.map());
    //painter.drawPixmap(0, 0, back.map(), back.position().x(), back.position().y(), 0, 0);
    //painter.draw(300, 100, scene->getHp());
}

void Level::slotDamageEnemy(FireBall *fireball, QGraphicsItem *target)
{
    for (auto item : enemies) {
        if (target == item) {
            fireball->destroy();

            Enemy* enemy = qgraphicsitem_cast<Enemy*>(item);
            if (enemy->getHp() == 1) {
                enemies.removeOne(item);
            }
            enemy->receive_damage(1);
        }
    }
}

void Level::damageWise(const int &val)
{
    scene->damageWise(val);
    if (wise->getHp() <= val) {    //конец игры
        finishGame();
        return;
    }
    repaint();
}

void Level::victoryCheckSlot()
{
    if (enemies.size() == 0) {  //конец игры
        _victory = 1;
        finishGame();
    }
}

void Level::finishGame()
{
    timer->stop();
    disconnect(this, &Level::enableDiflect, wise, &Wise::enableDiflect);
    disconnect(wise, &Wise::damaged, this, &Level::damageWise);
    disconnect(scene, &Scene::signalTargetCoordinate, hand, &Hand::slotTarget);
    disconnect(victoryTimer, &QTimer::timeout, this, &Level::victoryCheckSlot);

    emit destroy();
    emit closed(this);
}

void Level::distanceToEnemySender()
{
    if (enemies.size() > 0) {
        for (int i = 0; i < enemies.size(); i++) {
            CommonEnemy *enemy = qgraphicsitem_cast<CommonEnemy*>(enemies.at(i));
            QLine lineToEnemy(wise->pos().x(), 0, enemy->pos().x(), 0);
            if (enemy != nullptr) {
                bool isDetected = (lineToEnemy.dx() <= enemy->detectRange()) && (lineToEnemy.dx() >= -enemy->detectRange()) ? 1 : 0;
                enemy->detect(isDetected);
            }
        }
    }
}

void Level::addBullet(Bullet *bullet)
{
    connect(this, &Level::destroy, bullet, &Object::destroy);
}

void Level::removeBullet(QGraphicsItem *item)
{
    Bullet *bullet = dynamic_cast<Bullet*>(item);
    if (bullet != nullptr) {
        disconnect(this, &Level::destroy, bullet, &Object::destroy);
        bullet->destroy();
        emit enableDiflect();
    }
}
