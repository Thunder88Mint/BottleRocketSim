#include "MainWindow.hpp"
#include "ui_MainWindow.h"
#include "rocket.hpp"
#include <QPixmap>
#include <QTimer>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateSimulation);

    connect(ui->simulationSpeedSlider, &QSlider::valueChanged,
            this, &MainWindow::on_simulationSpeedSlider_valueChanged);







    // --- Set up scene ---
    scene = new QGraphicsScene(this);
    ui->graphicsViewRocket->setScene(scene);
    scene->setSceneRect(0, 0, 200, 400);  // width x height (in pixels)

    // --- Load rocket image ---
    QPixmap rocketPixmap("bottleRocketImage.jpg");
    rocketPixmap = rocketPixmap.scaled(50, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    rocketItem = new QGraphicsPixmapItem(rocketPixmap);
    rocketItem->setPos(75, 300);  // starting position
    scene->addItem(rocketItem);


    rocketY = 300;
    timer->start(50);  // update every 50 ms (~20 FPS)
}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_runButton_clicked()
{
    simulation.reset();

    // read user inputs for initilization
    Rocket& rocket = simulation.getRocket();
    rocket.airPressure = ui->inputAirPressure->text().toDouble();
    rocket.waterVolume = ui->inputWaterVolume->text().toDouble();
    rocket.nozzleDiameter = ui->inputNozzleDiameter->text().toDouble();

    // disable inputs
    ui->inputAirPressure->setEnabled(false);
    ui->inputWaterVolume->setEnabled(false);
    ui->inputNozzleDiameter->setEnabled(false);

    timer->start(50);

    ui->runButton->setText(QString("End Mission"));
}


void MainWindow::updateSimulation()
{
    static double simulationTime = 0.0;
    double simulationTimeStep = 0.01;

    simulation.step(simulationTimeStep);
    simulationTime += simulationTimeStep;

    const Rocket& rocket = simulation.getRocket();

    double altitude = rocket.altitude;
    ui->outputAltitude->setText(QString::number(altitude, 'f', 1) + " m");
    ui->outputSpeed->setText(QString::number(rocket.velocity, 'f', 1) + " m/s");
    ui->outputCurrentTime->setText(QString::number(simulationTime, 'f', 1) + " sec");
    ui->outputWaterMass->setText(QString::number(rocket.waterVolume, 'f', 1) + " kg");
    ui->outputWaterPercent->setText(QString::number(rocket.waterVolume / ui->inputWaterVolume->value() * 100, 'f', 1) + " %");
    ui->outputAirPressure->setText(QString::number(rocket.airPressure, 'f', 1) + " Pa");


    // Update Rocket Graphics position
    double pixelY = 300 - altitude * 10;
    rocketItem->setPos(75, pixelY);


    if (rocket.altitude <= 0.0 && simulationTime > 0)
    {
        timer->stop();
        ui->outputLabel->setText("Rocket landed!");
    }
}


void MainWindow::on_resetButton_clicked()
{
    timer->stop();

    // Enable inputs
    ui->inputAirPressure->setEnabled(true);
    ui->inputWaterVolume->setEnabled(true);
    ui->inputNozzleDiameter->setEnabled(true);

    // Reset inputs to 0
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


