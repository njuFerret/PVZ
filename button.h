#ifndef BUTTON_H
#define BUTTON_H

#include <QTimer>
#if QT_VERSION < 0x060000
#include <QSound>
typedef QSound Sound;
#else
#include <QSoundEffect>
typedef QSoundEffect Sound;
#endif
#include "other.h"

class Button : public Other
{
public:
#if QT_VERSION < 0x060000
    Button(Sound *s, QTimer *t);
#else
    Button(QSoundEffect *s, QTimer *t);
#endif
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
private:
    Sound *sound;
    QTimer *timer;
};

#endif // BUTTON_H
