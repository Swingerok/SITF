#ifndef BOSS_H
#define BOSS_H

#include "enemy.h"
#include "segment.h"
#include <QPair>
#include <QPixmap>
#include <QStack>

class Boss : public Enemy
{
    Q_OBJECT
public:
    Boss(Scene* scene, Wise* wise);
    ~Boss();

    const QList<Segment*>& segments();

    bool hasItem(QGraphicsItem *item);


private slots:
    void frontGun();
    void backGun();
    void defenceBroken(const int& id);

private:
    QList<Segment*> _segments;
    QTimer *frontTimer;
    QTimer *backTimer;
    QStack<QPixmap> faces;
};

#endif // BOSS_H
