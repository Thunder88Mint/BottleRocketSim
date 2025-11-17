#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <memory>

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

#include "simulation.hpp"
#include "graphics2d.hpp"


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
    void on_simulationSpeedSlider_valueChanged(int value);
    void on_rocketTypeSelector_currentIndexChanged(int index);


private:
    Ui::MainWindow *ui;
    std::unique_ptr<Simulation> simulation;
    std::unique_ptr<IRocket> rocket;
    std::unique_ptr<IGraphics> graphics;

    // Timers
    QTimer *physicsTimer;
    QTimer *graphicsTimer;
    void start_timers();
    void stop_timers();

    // GUI Functions
    void setup_gui_inputs_for_bottle_rocket();
    void disable_gui_input_fields();
    void enable_gui_input_fields();
    void update_GUI_State_labels();

    // Simulation Control
    void step_simulation();
    double simSpeedMultiplier{1};
    void start_simulation();
    void pause_simulation();
    void resume_simulation();
    void check_end_simulation();

    // Graphics
    void update_rocket_position_graphics();
    QGraphicsScene *scene;
    QGraphicsPixmapItem *rocketItem;
    // double rocketY;
    int graphicsFramesPerSecond{30};
};

#endif // MAINWINDOW_H
