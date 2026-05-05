#ifndef BOSSLEVEL_H
#define BOSSLEVEL_H

#include <QMainWindow>
#include "level.h"
#include "boss.h"

class BossLevel : public Level
{
    Q_OBJECT
public:
    explicit BossLevel(QWidget *parent = nullptr);
    ~BossLevel();

private:
    void paintStuff(QPainter& painter);
    void tpItems(QList<QGraphicsItem*>& objects, const QPoint& point);

public slots:
    void damageWise(const int &val);
    void keyPressEvent(QKeyEvent *event) override;

protected slots:
    void paintEvent(QPaintEvent *e) override;

private slots:
    void teleport();

public:
    void moveBack(QKeyEvent *event);

private:
    Boss *boss;
    QTimer *portalTimer;
};

#endif // BOSSLEVEL_H
