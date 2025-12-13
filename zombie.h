#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QMovie>
#include <QPainter>

class Zombie : public QGraphicsItem {
public:
  int hp;
  int atk;
  int state;
  qreal speed;
  enum { Type = UserType + 2 };
  Zombie();
  ~Zombie() override;
  QRectF boundingRect() const override;
  void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
  bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;
  int type() const override;
  void setMovie(QString path);
  void setHead(QString path);

protected:
  // QMovie *movie;
  // QMovie *head;
  QScopedPointer<QMovie> movie;
  QScopedPointer<QMovie> head;
};

#endif        // ZOOMBIE_H
