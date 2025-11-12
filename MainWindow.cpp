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

void MainWindow::disableInputFields()
{
    ui->rocketTypeSelector->setEnabled(false);
    ui->inputAirPressure->setEnabled(false);
    ui->inputWaterVolume->setEnabled(false);
    ui->inputNozzleDiameter->setEnabled(false);

    ui->inputSimulationTimeStep->setEnabled(false);
}

void MainWindow::enableInputFields()
{
    ui->rocketTypeSelector->setEnabled(true);
    ui->inputAirPressure->setEnabled(true);
    ui->inputWaterVolume->setEnabled(true);
    ui->inputNozzleDiameter->setEnabled(true);

    ui->inputSimulationTimeStep->setEnabled(true);
}

void MainWindow::on_runButton_clicked()
{
    QString buttonLabel{ui->runButton->text()};

    if (buttonLabel == "LAUNCH")
    {
        startSimulation();
    }
    else if (buttonLabel == "PAUSE")
    {
        pauseSimulation();
    }
    else if (buttonLabel == "RESUME")
    {
        resumeSimulation();
    }
}

void MainWindow::startSimulation()
{
    disableInputFields();
    ui->runButton->setText(QString("PAUSE"));

    if (BottleRocket* bottleRocket = dynamic_cast<BottleRocket*>(rocket.get()))
    {
        double bottleWaterVolume{ui->inputWaterVolume->text().toDouble()};
        double bottleAirGagePressure{ui->inputAirPressure->text().toDouble()};
        bottleRocket->set_pressurized_water(bottleWaterVolume, bottleAirGagePressure);
        bottleRocket->set_nozzle_diameter(ui->inputNozzleDiameter->text().toDouble());
    }

    double timeStep = ui->inputSimulationTimeStep->text().toDouble();

    simulation = std::make_unique<Simulation>(*rocket, timeStep);
    timer->start(1/graphicsFramesPerSecond / 1000);
}

void MainWindow::pauseSimulation()
{
    ui->runButton->setText(QString("RESUME"));

    timer->stop();
}

void MainWindow::resumeSimulation()
{
    ui->runButton->setText(QString("PAUSE"));

    timer->start(1/graphicsFramesPerSecond / 1000);
}

void MainWindow::on_resetButton_clicked()
{
    timer->stop();

    enableInputFields();

    ui->outputLabel->setText("Simulation was reset");
    ui->outputAltitude->setText("0 m");
    ui->outputSpeed->setText("0 m/s");
    ui->outputCurrentTime->setText("0 sec");

    ui->runButton->setText(QString("LAUNCH"));
}

void MainWindow::updateSimulation()
{
    double graphicsTime = 1.0 / graphicsFramesPerSecond;

    double targetSimTime = simulation->get_run_time() + graphicsTime;
    while (simulation->get_run_time() + simulation->get_time_step() <= targetSimTime)
    {
        simulation->step();
    }

    updateStates();
    double simulationTime{simulation->get_run_time()};
    ui->outputCurrentTime->setText(QString::number(simulationTime, 'f', 2) + " sec");

    // Update Rocket Graphics position
    double altitude = rocket->get_altitude();
    double pixelY = 300 - altitude * 10;
    rocketItem->setPos(75, pixelY);


    if (altitude <= 0.0 && simulationTime > 0)
    {
        timer->stop();
        ui->outputLabel->setText("Rocket landed!");
    }
}

void MainWindow::updateStates()
{
    ui->outputAltitude->setText(QString::number(rocket->get_altitude(), 'f', 1) + " m");
    ui->outputSpeed->setText(QString::number(rocket->get_velocity(), 'f', 1) + " m/s");

    ui->outputPositionZ->setText(QString::number(rocket->get_altitude(), 'f', 2));
    ui->outputVelocityZ->setText(QString::number(rocket->get_velocity(), 'f', 2));
    ui->outputAccelerationZ->setText(QString::number(rocket->get_acceleration(), 'f', 2));




    if (BottleRocket* bottleRocket = dynamic_cast<BottleRocket*>(rocket.get()))
    {
        ui->outputWaterMass->setText(QString::number(bottleRocket->get_water_mass(), 'f', 1));
        double waterFuelLevel{bottleRocket->compute_water_volume() / ui->inputWaterVolume->value() * 100};
        ui->outputWaterPercent->setText(QString::number(waterFuelLevel, 'f', 1));
        ui->outputWaterVelocity->setText(QString::number(bottleRocket->compute_water_velocity(), 'f', 1));
        ui->outputWaterMassFlowRate->setText(QString::number(bottleRocket->compute_water_mass_flow_rate(), 'f', 2));

        ui->outputAirGagePressure->setText(QString::number(bottleRocket->get_gage_air_pressure(), 'f', 0));
    }
}





void MainWindow::on_simulationSpeedSlider_valueChanged(int value)
{
    double baseInterval = 1/graphicsFramesPerSecond / 1000; // ms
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



