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

    connect(ui->simulationSpeedSlider, &QSlider::valueChanged,
            this, &MainWindow::on_simulationSpeedSlider_valueChanged);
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

    ui->outputAltitude->setText(QString::number(rocket.altitude, 'f', 1) + " m");
    ui->outputSpeed->setText(QString::number(rocket.velocity, 'f', 1) + " m/s");
    ui->outputCurrentTime->setText(QString::number(simulationTime, 'f', 1) + " sec");
    ui->outputWaterMass->setText(QString::number(rocket.waterVolume, 'f', 1) + " kg");
    ui->outputWaterPercent->setText(QString::number(rocket.waterVolume / ui->inputWaterVolume->value(), 'f', 1) + " %");
    ui->outputAirPressure->setText(QString::number(rocket.airPressure, 'f', 1) + " Pa");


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


void MainWindow::on_simulationSpeedSlider_valueChanged(int value)
{
    double baseInterval = 50.0; // ms
    double speedFactor = static_cast<double>(value) / 100;
    int newInterval = static_cast<int>(baseInterval / speedFactor);

    if (timer->isActive())
    {
        timer->setInterval(newInterval);
    }

    ui->outputSimulationSpeedMultiplier->setText(
        QString("Speed: x%1").arg(speedFactor, 0, 'f', 2)
        );
}
