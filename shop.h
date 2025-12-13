#ifndef SHOP_H
#define SHOP_H

#include "other.h"

class Shop : public Other {
public:
  int sun;
  Shop();
  QRectF boundingRect() const override;
  void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
  void advance(int phase) override;
  void addPlant(QString s, QPointF pos);

private:
  int counter;
  int time;
};

#endif        // SHOP_H
