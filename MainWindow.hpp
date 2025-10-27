#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "simulation.hpp"
#include <QTimer>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void updateSimulation();

private slots:
    void on_runButton_clicked();
    void on_resetButton_clicked();



private:
    Ui::MainWindow *ui;
    Simulation simulation;
    QTimer *timer;

};

#endif // MAINWINDOW_H
