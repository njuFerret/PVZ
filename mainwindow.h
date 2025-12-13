#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#if QT_VERSION < 0x060000
class QSound;
#else
class QMediaPlayer;
#endif
class QTimer;
class QGraphicsScene;
class QGraphicsView;

class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;
  void addZombie();
  void check();

protected:
  void simulateSceneClick(QGraphicsScene *scene, const QPointF &scenePos);

private:
#if QT_VERSION < 0x060000
  QSound *sound;
#else
  QMediaPlayer *sound;
#endif

  QTimer *timer;
  QGraphicsScene *scene;
  QGraphicsView *view;
};

#endif        // MAINWINDOW_H
