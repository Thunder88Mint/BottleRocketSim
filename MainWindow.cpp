#include "MainWindow.hpp"
#include "ui_MainWindow.h"
#include "rocket.hpp"
#include <vector>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateSimulation);
}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_runButton_clicked()
{
    simulation.reset();

    // read user inputs
    Rocket& rocket = simulation.getRocket();
    rocket.airPressure = ui->inputAirPressure->text().toDouble();
    rocket.waterVolume = ui->inputWaterVolume->text().toDouble();
    rocket.nozzleDiameter = ui->inputNozzleDiameter->text().toDouble();

    timer->start(50);
}


void MainWindow::updateSimulation()
{
    static double simulationTime = 0.0;
    double simulationTimeStep = 0.01;

    simulation.step(simulationTimeStep);
    simulationTime += simulationTimeStep;

    const Rocket& rocket = simulation.getRocket();

    ui->outputAltitude->setText(QString::number(rocket.altitude, 'f', 2) + " m");

    if (rocket.altitude <= 0.0 && simulationTime > 0)
    {
        timer->stop();
        ui->outputLabel->setText("Rocket landed!");
    }
}


void MainWindow::on_resetButton_clicked()
{
    timer->stop();

    ui->inputAirPressure->setValue(0);
    ui->inputWaterVolume->setValue(0);
    ui->inputNozzleDiameter->setValue(0);

    ui->outputLabel->setText("Waiting for launch...");
    ui->outputAltitude->setText("0 m");
}
