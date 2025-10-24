#include "MainWindow.hpp"
#include "ui_MainWindow.h"
#include "rocket.hpp"
#include <vector>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_runButton_clicked()
{
    Rocket rocket;

    // read user inputs
    rocket.airPressure = ui->inputAirPressure->text().toDouble();
    rocket.waterVolume = ui->inputWaterVolume->text().toDouble();
    rocket.nozzleDiameter = ui->inputNozzleDiameter->text().toDouble();

    // run simulation
    std::vector<double> altitudes = simulation.runSimulation(rocket);

    // Post Processing
    double finalAltitude = altitudes.back();

    // display results
    ui->outputLabel->setText("Final Altitude = " + QString::number(finalAltitude, 'f', 2) + " m");
    ui->outputAltitude->setText(QString::number(finalAltitude, 'f', 2) + " m");
}


void MainWindow::on_resetButton_clicked()
{
    ui->inputAirPressure->setValue(0);
    ui->inputWaterVolume->setValue(0);
    ui->inputNozzleDiameter->setValue(0);

    ui->outputLabel->setText("Waiting for launch...");
    ui->outputAltitude->setText("0 m");
}
