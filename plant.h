#ifndef PLANT_H
#define PLANT_H

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QMovie>
#include <QPainter>

class Plant : public QGraphicsItem {
public:
  int hp;
  int state;
  enum { Type = UserType + 1 };
  Plant();
  ~Plant() override;
  QRectF boundingRect() const override;
  void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
  bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;
  int type() const override;
  void setMovie(QString path);

protected:
  // QMovie *movie;
  QScopedPointer<QMovie> movie;
  int atk;
  int counter;
  int time;
};

#endif        // PLANT_H
