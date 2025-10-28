#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "simulation.hpp"
#include <QTimer>

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();



private slots:
    void on_runButton_clicked();
    void on_resetButton_clicked();
    void updateSimulation();
    void on_simulationSpeedSlider_valueChanged(int value);



private:
    Ui::MainWindow *ui;
    Simulation simulation;
    QTimer *timer;


    QGraphicsScene *scene;
    QGraphicsPixmapItem *rocketItem;
    double rocketY;


};

#endif // MAINWINDOW_H
