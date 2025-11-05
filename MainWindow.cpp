#include "MainWindow.hpp"
#include "ui_MainWindow.h"

#include <QPixmap>
#include <QTimer>

#include "bottlerocket.hpp"

#include <iostream>


MainWindow::~MainWindow()
{
    delete ui;
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateSimulation);

    connect(ui->simulationSpeedSlider, &QSlider::valueChanged,
            this, &MainWindow::on_simulationSpeedSlider_valueChanged);


    // Setup default rocket
    on_rocketTypeSelector_currentIndexChanged(ui->rocketTypeSelector->currentIndex());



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

}


void MainWindow::on_rocketTypeSelector_currentIndexChanged(int index)
{
    std::cout << "Checkpoint Made";
    switch(index)
    {
    case 0: // Bottle Rocket
        rocket = std::make_unique<BottleRocket>();
        setupInputsForBottleRocket();
        break;
    }
}


void MainWindow::setupInputsForBottleRocket()
{
    ui->inputAirPressure->setVisible(true);
    ui->inputWaterVolume->setVisible(true);
    ui->inputNozzleDiameter->setVisible(true);
}


void MainWindow::on_runButton_clicked()
{
    // disable inputs on GUI
    ui->rocketTypeSelector->setEnabled(false);
    ui->inputAirPressure->setEnabled(false);
    ui->inputWaterVolume->setEnabled(false);
    ui->inputNozzleDiameter->setEnabled(false);
    // ui->runButton->setText(QString("Pause Mission"));


    if (BottleRocket* bottleRocket = dynamic_cast<BottleRocket*>(rocket.get()))
    {
        double bottleWaterVolume{ui->inputWaterVolume->text().toDouble()};
        double bottleAirGagePressure{ui->inputAirPressure->text().toDouble()};
        bottleRocket->set_pressurized_water(bottleWaterVolume, bottleAirGagePressure);
        bottleRocket->set_nozzle_diameter(ui->inputNozzleDiameter->text().toDouble());
    }

    simulation = std::make_unique<Simulation>(*rocket);
    timer->start(50);

}


void MainWindow::updateSimulation()
{
    static double simulationTime = 0.0;
    double simulationTimeStep = ui->inputSimulationTimeStep->text().toDouble();

    simulation->step(simulationTimeStep);
    simulationTime += simulationTimeStep;

    // update UI outputs
    double altitude = rocket->get_altitude();
    ui->outputAltitude->setText(QString::number(altitude, 'f', 1) + " m");
    ui->outputSpeed->setText(QString::number(rocket->get_velocity(), 'f', 1) + "m/s");
    ui->outputCurrentTime->setText(QString::number(simulationTime, 'f', 1) + " sec");

    if (BottleRocket* bottleRocket = dynamic_cast<BottleRocket*>(rocket.get()))
    {
        ui->outputWaterMass->setText(QString::number(bottleRocket->get_water_mass(), 'f', 1) + " kg");
        ui->outputWaterPercent->setText(QString::number(bottleRocket->compute_water_volume() / ui->inputWaterVolume->value() * 100, 'f', 1) + " %");
        ui->outputAirPressure->setText(QString::number(bottleRocket->get_gage_air_pressure(), 'f', 1) + " Pa");
    }


    // Update Rocket Graphics position
    double pixelY = 300 - altitude * 10;
    rocketItem->setPos(75, pixelY);


    if (altitude <= 0.0 && simulationTime > 0)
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



