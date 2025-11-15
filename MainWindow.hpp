#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <memory>

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

#include "simulation.hpp"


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
    void step_simulation();
    void update_graphics();
    void on_simulationSpeedSlider_valueChanged(int value);
    void on_rocketTypeSelector_currentIndexChanged(int index);


private:
    Ui::MainWindow *ui;
    std::unique_ptr<Simulation> simulation;
    std::unique_ptr<IRocket> rocket;

    QTimer *physicsTimer;
    QTimer *graphicsTimer;
    void startTimers();
    void stopTimers();

    QGraphicsScene *scene;
    QGraphicsPixmapItem *rocketItem;
    double rocketY;

    void setupInputsForBottleRocket();


    void disableInputFields();
    void enableInputFields();
    void startSimulation();
    void pauseSimulation();
    void resumeSimulation();
    void update_GUI_State_labels();

    void checkEndSimulation();


    int graphicsFramesPerSecond{30};
    double simSpeedMultiplier{1};

};

#endif // MAINWINDOW_H
