#include <QGraphicsScene>
#include <QGraphicsView>
#include <QRandomGenerator>
#include <QTimer>
#if QT_VERSION < 0x060000
#include <QSound>
#else
#include <QAudioOutput>
#include <QMediaPlayer>
#endif

#include "mainwindow.h"
#include "shop.h"
// #include "card.h"
#include "basiczombie.h"
#include "bucketzombie.h"
#include "button.h"
#include "conezombie.h"
#include "footballzombie.h"
#include "map.h"
#include "mower.h"
#include "screenzombie.h"
#include "shovel.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  // srand(uint(QTime(0, 0, 0).secsTo(QTime::currentTime())));
#if QT_VERSION < 0x060000
  sound = new QSound("Grazy Dave.wav", this);
  sound->setLoops(QSound::Infinite);
#else
  sound = new QMediaPlayer(this);
  sound->setAudioOutput(new QAudioOutput(this));
  sound->setLoops(QMediaPlayer::Infinite);
  sound->setSource(QUrl::fromLocalFile("Grazy Dave.mp3"));
#endif
  timer = new QTimer(this);
  scene = new QGraphicsScene(this);

  scene->setSceneRect(150, 0, 900, 600);
  scene->setItemIndexMethod(QGraphicsScene::NoIndex);

  Shop *shop = new Shop;
  shop->setPos(520, 45);
  scene->addItem(shop);

  Shovel *shovel = new Shovel;
  shovel->setPos(830, 40);
  scene->addItem(shovel);

  Button *button = new Button(sound, timer);
  button->setPos(970, 20);
  scene->addItem(button);

  Map *map = new Map;
  map->setPos(618, 326);
  scene->addItem(map);

  for (int i = 0; i < 5; ++i) {
    Mower *mower = new Mower;
    mower->setPos(210, 130 + 98 * i);
    scene->addItem(mower);
  }

  view = new QGraphicsView(scene, this);
  view->resize(902, 602);
  view->setRenderHint(QPainter::Antialiasing);
  view->setBackgroundBrush(QPixmap(":/images/Background.jpg"));
  view->setCacheMode(QGraphicsView::CacheBackground);
  view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);

  connect(timer, &QTimer::timeout, scene, &QGraphicsScene::advance);
  connect(timer, &QTimer::timeout, this, &MainWindow::addZombie);
  connect(timer, &QTimer::timeout, this, &MainWindow::check);
  sound->play();
  timer->start(1000 / 30);        //  1秒30帧，msec = 1秒/30帧 = 1000ms/30 = 33 ms/frame,
  view->show();

  connect(qApp, &QGuiApplication::applicationStateChanged, this, [this](Qt::ApplicationState state) {
    if ((state == Qt::ApplicationInactive) & (timer->isActive())) {
      simulateSceneClick(scene, QPoint(970, 20));
    }
  });
}

MainWindow::~MainWindow() {
  // delete sound;
  // delete timer;
  // delete scene;
  // delete view;
}

void MainWindow::addZombie() {
  static int low = 4;
  static int high = 8;
  static int maxtime = 20 * 1000 / 33;        // 每帧33ms, 30帧1s, 这里是20 secs
  static int time = maxtime / 2;              // 10 secs
  static int counter = 0;                     // 时间计数
  if (++counter >= time) {
    if (++low > high) {
      maxtime /= 1.3;
      high *= 2;
    }
    counter = 0;
    // time = rand() % (2 * maxtime / 3) + maxtime / 3;
    // int type = rand() % 100;
    // int i = rand() % 5;

    // QRandomGenerator 替换 rand()
    time = QRandomGenerator::global()->bounded(2 * maxtime / 3) + maxtime / 3;        // 间隔时间
    int type = QRandomGenerator::global()->bounded(100);                              // 哪一种zombie
    int pos = QRandomGenerator::global()->bounded(5);                                 // 哪一行

    Zombie *zombie;
    if (type < 40)
      zombie = new BasicZombie;
    else if (type < 70)
      zombie = new ConeZombie;
    else if (type < 80)
      zombie = new BucketZombie;
    else if (type < 90)
      zombie = new ScreenZombie;
    else
      zombie = new FootballZombie;
    zombie->setPos(1028, 130 + 98 * pos);
    scene->addItem(zombie);
  }
}

void MainWindow::check() {
  static int time = 1 * 1000 / 33;
  static int counter = 0;
  if (++counter >= time) {
    counter = 0;
    const QList<QGraphicsItem *> items = scene->items();
    for (const QGraphicsItem *item : items)
      if (item->type() == Zombie::Type && item->x() < 200) {
        scene->addPixmap(QPixmap(":/images/ZombiesWon.png"))->setPos(336, 92);
        scene->advance();
        timer->stop();
        return;
      }
  }
}

void MainWindow::simulateSceneClick(QGraphicsScene *scene, const QPointF &scenePos) {

  QGraphicsSceneMouseEvent press(QEvent::GraphicsSceneMousePress);
  press.setScenePos(scenePos);
  press.setButton(Qt::LeftButton);
  press.setButtons(Qt::LeftButton);

  QGraphicsSceneMouseEvent release(QEvent::GraphicsSceneMouseRelease);
  release.setScenePos(scenePos);
  release.setButton(Qt::LeftButton);
  release.setButtons(Qt::LeftButton);

  QApplication::sendEvent(scene, &press);
  QApplication::sendEvent(scene, &release);
}
