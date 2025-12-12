#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#if QT_VERSION < 0x060000
class QSound;
#else
class QSoundEffect;
#endif
class QTimer;
class QGraphicsScene;
class QGraphicsView;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void addZombie();
    void check();
private:
#if QT_VERSION < 0x060000
    QSound *sound;
#else
    QSoundEffect *sound;
#endif
    QTimer *timer;
    QGraphicsScene *scene;
    QGraphicsView *view;
};

#endif // MAINWINDOW_H
