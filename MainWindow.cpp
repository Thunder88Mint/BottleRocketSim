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

    physicsTimer = new QTimer(this);
    connect(physicsTimer, &QTimer::timeout, this, &MainWindow::step_simulation);

    graphicsTimer = new QTimer(this);
    connect(graphicsTimer, &QTimer::timeout, this, &MainWindow::update_graphics);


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


int compute_effective_physicsTimer_interval(double simulationTimeStep, double simSpeedMultiplier)
{
    int baseInterval = static_cast<int>(simulationTimeStep * 1000.0);

    int effectiveInterval = static_cast<int>(baseInterval / simSpeedMultiplier);
    if (effectiveInterval < 1)
        effectiveInterval = 1;

    return effectiveInterval;
}


void MainWindow::startTimers()
{
    double simulationTimeStep = ui->inputSimulationTimeStep->text().toDouble();
    int effectiveInterval = compute_effective_physicsTimer_interval(simulationTimeStep, simSpeedMultiplier);
    physicsTimer->start(effectiveInterval);

    graphicsTimer->start(1000/graphicsFramesPerSecond);
}


void MainWindow::stopTimers()
{
    physicsTimer->stop();
    graphicsTimer->stop();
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

    startTimers();
}


void MainWindow::pauseSimulation()
{
    ui->runButton->setText(QString("RESUME"));

    stopTimers();
}


void MainWindow::resumeSimulation()
{
    ui->runButton->setText(QString("PAUSE"));

    startTimers();
}


void MainWindow::on_resetButton_clicked()
{
    stopTimers();

    enableInputFields();

    ui->outputLabel->setText("Simulation was reset");
    ui->outputAltitude->setText("0 m");
    ui->outputSpeed->setText("0 m/s");
    ui->outputCurrentTime->setText("0 sec");

    ui->runButton->setText(QString("LAUNCH"));
}


void MainWindow::step_simulation()
{
    simulation->step();

    update_GUI_State_labels();

    double simulationTime{simulation->get_run_time()};
    ui->outputCurrentTime->setText(QString::number(simulationTime, 'f', 2) + " sec");

    checkEndSimulation();
}


void MainWindow::checkEndSimulation()
{
    double altitude = rocket->get_altitude();
    if (altitude <= 0.0)
    {
        stopTimers();
        ui->outputLabel->setText("Rocket landed!");
    }
}


void MainWindow::update_graphics()
{
    // Update Rocket Graphics position
    double altitude = rocket->get_altitude();
    double pixelY = 300 - altitude * 10;
    rocketItem->setPos(75, pixelY);
}


void MainWindow::update_GUI_State_labels()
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
    int sliderMin = ui->simulationSpeedSlider->minimum();
    int sliderMax = ui->simulationSpeedSlider->maximum();
    double sliderMid = (sliderMin + sliderMax) / 2.0;

    double maxMultiplier{10.0};
    double minMultiplier{0.1};

    if (value < sliderMid)
    {
        double multiplierMap{(value - sliderMin) / (sliderMid - sliderMin)};
        simSpeedMultiplier = minMultiplier + multiplierMap * (1 - minMultiplier);
    }
    else if (value > sliderMid)
    {
        double multiplierMap{(value - sliderMid) / (sliderMax - sliderMid)};
        simSpeedMultiplier = 1 + multiplierMap * (maxMultiplier - 1);
    }
    else
    {
        simSpeedMultiplier = 1.0;
    }

    if (physicsTimer->isActive())
    {
        double simulationTimeStep = ui->inputSimulationTimeStep->text().toDouble();
        int effectiveInterval = compute_effective_physicsTimer_interval(simulationTimeStep, simSpeedMultiplier);
        physicsTimer->setInterval(effectiveInterval);
    }

    ui->outputSimulationSpeedMultiplier->setText("Speed: " + QString::number(simSpeedMultiplier, 'f', 2) + "x");
}












