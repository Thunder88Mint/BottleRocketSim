#include "gtest/gtest.h"
// Given - When - Expect

#include "bottlerocket.hpp"
#include "simulation.hpp"
#include "environment.hpp"
#include "bottlerocketutility.hpp"


class MockBottleRocket : public BottleRocket
{
public:
    double get_nozzle_diameter() const { return nozzleDiameter; }
    double get_air_volume() const { return compute_air_volume(); }
    double get_air_mass() const { return airMass; }
    double get_air_density() const { return compute_air_density(); }
    double get_total_mass() const { return compute_total_mass(); }
    double determine_chocked_air() const { return is_air_choked(); }
    double get_thrust() const { return compute_thrust(); }
    double get_drag_coeff() const { return dragCoeff; }
    double get_drag_force() const { return compute_drag(); }
    double get_weight() const { return compute_weight(); }
    double get_nozzle_area() const { return compute_nozzle_area(); }
    double get_bottle_csArea() const { return compute_bottle_crossSectional_area(); }
};


TEST(bottleRocket, GivenbottleRocket_whenInitializingEmpty_ExpectEmptyBottleWithNoThrust)
{
    MockBottleRocket bottleRocket{};

    // Constants
    EXPECT_EQ(bottleRocket.get_drag_coeff(), 0.9);
    EXPECT_EQ(bottleRocket.get_nozzle_diameter(), 0);
    EXPECT_EQ(bottleRocket.get_nozzle_area(), 0);
    EXPECT_NEAR(bottleRocket.get_bottle_csArea(), 0.00893832, 1e-5);

    // Time Dependent Variables
    EXPECT_EQ(bottleRocket.get_acceleration(), 0);
    EXPECT_EQ(bottleRocket.get_velocity(), 0);
    EXPECT_EQ(bottleRocket.get_altitude(), 0);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
    EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
    EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0021105, 1e-5);
    EXPECT_EQ(bottleRocket.get_gage_air_pressure(), 0);
    EXPECT_NEAR(bottleRocket.get_air_density(), 1.055251369, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 0.062110503, 1e-5);
    EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_EQ(bottleRocket.get_thrust(), 0);
    EXPECT_EQ(bottleRocket.get_drag_force(), 0);
    EXPECT_NEAR(bottleRocket.get_weight(), 0.062110503 * -9.807, 1e-5);
}


class testBottleRock : public ::testing::Test
{
public:
    testBottleRock() : bottleRocket() {};

protected:
    void SetUp() override
    {
        double setPressure{300000};
        double setWaterVolume{0.001};
        double setNozzleDiameter{0.01};
        bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
        bottleRocket.set_nozzle_diameter(setNozzleDiameter);
    }

    MockBottleRocket bottleRocket;
};

TEST_F(testBottleRock, GivenBottleRocket_WhenGivenInputs_ExpectThrust)
{
    // Expect
    EXPECT_EQ(bottleRocket.get_nozzle_diameter(), 0.01);
    EXPECT_EQ(bottleRocket.get_acceleration(), 0);
    EXPECT_EQ(bottleRocket.get_velocity(), 0);
    EXPECT_EQ(bottleRocket.get_altitude(), 0);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0.998);
    EXPECT_EQ(bottleRocket.compute_water_volume(), 0.001);
    EXPECT_EQ(bottleRocket.get_air_volume(), 0.001);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
    EXPECT_EQ(bottleRocket.get_gage_air_pressure(), 300000);
    EXPECT_NEAR(bottleRocket.get_air_density(), 4.78845197, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 1.0627885, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_velocity(), 24.51942913, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.921899958, 1e-5);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_NEAR(bottleRocket.get_thrust(), 47.1238898, 1e-5);
    EXPECT_EQ(bottleRocket.get_drag_force(), 0);
    EXPECT_NEAR(bottleRocket.get_weight(), -10.42276635, 1e-5);
}

// TEST(bottleRocket, GivenBottleRocket_WhenGivenInputs_ExpectThrust)
// {
//     // Given
//     MockBottleRocket bottleRocket{};

//     // When
//     double setPressure{300000};
//     double setWaterVolume{0.001};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_water_volume(setWaterVolume);
//     bottleRocket.set_air_pressure(setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // Expect
//     EXPECT_EQ(bottleRocket.get_nozzle_diameter(), setNozzleDiameter);

//     EXPECT_EQ(bottleRocket.get_acceleration(), 0);
//     EXPECT_EQ(bottleRocket.get_velocity(), 0);
//     EXPECT_EQ(bottleRocket.get_altitude(), 0);
//     EXPECT_EQ(bottleRocket.get_water_mass(), 0.998);
//     EXPECT_EQ(bottleRocket.compute_water_volume(), setWaterVolume);
//     EXPECT_EQ(bottleRocket.get_air_volume(), 0.001);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
//     EXPECT_EQ(bottleRocket.get_gage_air_pressure(), setPressure);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 4.78845197, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 1.0627885, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_velocity(), 24.51942913, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.921899958, 1e-5);
//     EXPECT_FALSE(bottleRocket.determine_chocked_air());
//     EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 47.1238898, 1e-5);
//     EXPECT_EQ(bottleRocket.get_drag_force(), 0);
//     EXPECT_NEAR(bottleRocket.get_weight(), -10.42276635, 1e-5);
// }


TEST(bottleRocket, GivenNegativeAirPressure_WhenInitializingRocket_ExpectErrors)
{
    // Given
    MockBottleRocket bottleRocket{};

    // When
    double setPressure{-300000};

    // Expect
    EXPECT_ANY_THROW(bottleRocket.set_air_pressure(setPressure));
}

TEST(bottleRocket, GivenNegativeWaterVolume_WhenInitializingRocket_ExpectErrors)
{
    // Given
    MockBottleRocket bottleRocket{};

    // When
    double setWaterVolume{-0.001};

    // Expect
    EXPECT_ANY_THROW(bottleRocket.set_water_volume(setWaterVolume));
}

TEST(bottleRocket, GivenNegativeNozzleDiameter_WhenInitializingRocket_ExpectErrors)
{
    // Given
    MockBottleRocket bottleRocket{};

    // When
    double setNozzleDiameter{-0.01};

    // Expect
    EXPECT_ANY_THROW(bottleRocket.set_nozzle_diameter(setNozzleDiameter));
}

TEST(get_variable_sign, GivenPositiveNumber_WhenGettingSign_ExpectPositive)
{
    EXPECT_EQ(get_variable_sign(12), 1);
}

TEST(get_variable_sign, GivenNegativeNumber_WhenGettingSign_ExpectNegative)
{
    EXPECT_EQ(get_variable_sign(-8), -1);
}

TEST_F(testBottleRock, GivenBottleRocketWithPressurizedWater_WhenSteppingOnce_ExpectTimeUpdates)
{
    // When
    bottleRocket.step(0.01);

    // Expect
    EXPECT_NEAR(bottleRocket.get_acceleration(), 34.53285871, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 0.345328587, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 0.003453286, 1e-5);
    EXPECT_NEAR(bottleRocket.get_water_mass(), 0.978781, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_volume(), 0.000980742, 1e-5);
    EXPECT_NEAR(bottleRocket.get_air_volume(), 0.001019258, 1e-5);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
    EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 292729.72, 1);
    EXPECT_NEAR(bottleRocket.get_air_density(), 4.697980537, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 1.043569452, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_velocity(), 24.22050159, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.898469199, 1e-5);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_NEAR(bottleRocket.get_thrust(), 45.98187626, 1e-5);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -0.000506162, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -10.23428562, 1e-5);
}


// TEST(bottleRocket, GivenBottleRocketWithPressurizedWater_WhenSteppingOnce_ExpectTimeUpdates)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.001};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // When
//     bottleRocket.step(0.01);

//     // Expect
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 34.53285871, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 0.345328587, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 0.003453286, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_water_mass(), 0.978781, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_volume(), 0.000980742, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_air_volume(), 0.001019258, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 292729.72, 1);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 4.697980537, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 1.043569452, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_velocity(), 24.22050159, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.898469199, 1e-5);
//     EXPECT_FALSE(bottleRocket.determine_chocked_air());
//     EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 45.98187626, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -0.000506162, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -10.23428562, 1e-5);
// }

TEST_F(testBottleRock, GivenBottleRocketWithPressurizedWater_WhenSteppingTwice_ExpectTimeUpdates)
{
    // When
    double dt = 0.01;
    bottleRocket.step(dt);
    bottleRocket.step(dt);

    // Expect
    EXPECT_NEAR(bottleRocket.get_acceleration(), 34.25462905, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 0.687874878, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 0.010332035, 1e-5);
    EXPECT_NEAR(bottleRocket.get_water_mass(), 0.959796308, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_volume(), 0.00096172, 1e-5);
    EXPECT_NEAR(bottleRocket.get_air_volume(), 0.00103828, 1e-5);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
    EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 285812.85 , 1);
    EXPECT_NEAR(bottleRocket.get_air_density(), 4.611907004, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 1.02458476, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_velocity(), 23.93263956, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.875905785, 1e-5);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_NEAR(bottleRocket.get_thrust(), 44.89537699, 1e-5);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -0.002008368, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -10.04810275, 1e-5);
}

// TEST(bottleRocket, GivenBottleRocketWithPressurizedWater_WhenSteppingTwice_ExpectTimeUpdates)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.001};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // When
//     double dt = 0.01;
//     bottleRocket.step(dt);
//     bottleRocket.step(dt);

//     // Expect
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 34.25462905, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 0.687874878, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 0.010332035, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_water_mass(), 0.959796308, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_volume(), 0.00096172, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_air_volume(), 0.00103828, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 285812.85 , 1);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 4.611907004, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 1.02458476, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_velocity(), 23.93263956, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.875905785, 1e-5);
//     EXPECT_FALSE(bottleRocket.determine_chocked_air());
//     EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 44.89537699, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -0.002008368, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -10.04810275, 1e-5);
// }

TEST(bottleRocket, GivenBottleRocketWithPressureAndNoWater_WhenStepping_ExpectNothingHappens)
{
    // Given
    MockBottleRocket bottleRocket{};

    // Expect
    EXPECT_EQ(bottleRocket.get_acceleration(), 0);
    EXPECT_EQ(bottleRocket.get_velocity(), 0);
    EXPECT_EQ(bottleRocket.get_altitude(), 0);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
    EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
    EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0021105, 1e-5);
    EXPECT_EQ(bottleRocket.get_gage_air_pressure(), 0);
    EXPECT_NEAR(bottleRocket.get_air_density(), 1.055251369, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 0.062110503, 1e-5);
    EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_EQ(bottleRocket.get_thrust(), 0);
    EXPECT_EQ(bottleRocket.get_drag_force(), 0);
    EXPECT_NEAR(bottleRocket.get_weight(), 0.062110503 * -9.807, 1e-5);
}

TEST_F(testBottleRock, GivenSimulation_WhenStepping_ExpectSetUpSimulation)
{
    // When
    double dt{0.01};
    Simulation sim(bottleRocket);
    sim.step(dt);

    //Expect
    EXPECT_NEAR(bottleRocket.get_acceleration(), 34.53285871, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 0.345328587, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 0.003453286, 1e-5);
    EXPECT_NEAR(bottleRocket.get_water_mass(), 0.978781, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_volume(), 0.000980742, 1e-5);
    EXPECT_NEAR(bottleRocket.get_air_volume(), 0.001019258, 1e-5);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
    EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 292729.72, 1);
    EXPECT_NEAR(bottleRocket.get_air_density(), 4.697980537, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 1.043569452, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_velocity(), 24.22050159, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.898469199, 1e-5);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_NEAR(bottleRocket.get_thrust(), 45.98187626, 1e-5);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -0.000506162, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -10.23428562, 1e-5);
}

// TEST(simulation, GivenSimulation_WhenStepping_ExpectSetUpSimulation)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.001};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // When
//     double dt{0.01};
//     Simulation sim(bottleRocket);
//     sim.step(dt);

//     //Expect
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 34.53285871, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 0.345328587, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 0.003453286, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_water_mass(), 0.978781, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_volume(), 0.000980742, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_air_volume(), 0.001019258, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0047885, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 292729.72, 1);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 4.697980537, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 1.043569452, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_velocity(), 24.22050159, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_water_mass_flow_rate(), 1.898469199, 1e-5);
//     EXPECT_FALSE(bottleRocket.determine_chocked_air());
//     EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 45.98187626, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -0.000506162, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -10.23428562, 1e-5);
// }

class BottleRocketSimLittleWaterTest : public ::testing::Test
{
public:
    BottleRocketSimLittleWaterTest() : bottleRocket(), simulation(bottleRocket) {};

protected:
    void SetUp() override
    {
        double setPressure{300000};
        double setWaterVolume{0.00002};
        double setNozzleDiameter{0.01};
        bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
        bottleRocket.set_nozzle_diameter(setNozzleDiameter);
    }
    MockBottleRocket bottleRocket;
    Simulation simulation;
    double timeStep{0.01};
};

TEST_F(BottleRocketSimLittleWaterTest, GivenBottleRocketWithLittleWater_WhenStepping_ExpectTransitionToAirStage)
{
    // When
    simulation.step(timeStep);

    // Expect (1 Step)
    EXPECT_NEAR(bottleRocket.get_acceleration(), 517.0634367, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 5.170634367, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 0.051706344, 1e-5);
    EXPECT_NEAR(bottleRocket.get_thrust(), 46.54167072, 1e-5);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -0.113478083, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -0.688668481, 1e-5);

    // When
    simulation.step(timeStep);

    // Expect (2 Step)
    EXPECT_NEAR(bottleRocket.get_acceleration(), 651.3547893, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 11.68418226, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 0.168548166, 1e-5);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
    EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
    EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0094811, 1e-5);
    EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 296152.00, 1);
    EXPECT_NEAR(bottleRocket.get_air_density(), 4.740567446, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 0.069481135, 1e-5);
    EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
    EXPECT_TRUE(bottleRocket.determine_chocked_air());
    EXPECT_NEAR(bottleRocket.compute_choked_air_velocity(), 335.4161594, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_choked_air_mass_flow_rate(), 0.072298743, 1e-8);
    EXPECT_NEAR(bottleRocket.get_thrust(), 24.25016672, 1e-5);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -0.579456687, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -0.68140149, 1e-5);
}

// TEST(simulation, GivenBottleRocketWithLittleWater_WhenStepping_ExpectTransitionToAirStage)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.00002};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // When
//     double dt{0.01};
//     Simulation sim(bottleRocket);
//     sim.step(dt);

//     // Expect (1 Step)
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 517.0634367, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 5.170634367, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 0.051706344, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 46.54167072, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -0.113478083, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -0.688668481, 1e-5);

//     // When
//     sim.step(dt);

//     // Expect (2 Step)
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 651.3547893, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 11.68418226, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 0.168548166, 1e-5);
//     EXPECT_EQ(bottleRocket.get_water_mass(), 0);
//     EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
//     EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0094811, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 296152.00, 1);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 4.740567446, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 0.069481135, 1e-5);
//     EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
//     EXPECT_TRUE(bottleRocket.determine_chocked_air());
//     EXPECT_NEAR(bottleRocket.compute_choked_air_velocity(), 335.4161594, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_choked_air_mass_flow_rate(), 0.072298743, 1e-8);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 24.25016672, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -0.579456687, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -0.68140149, 1e-5);
// }

TEST_F(BottleRocketSimLittleWaterTest, GivenBottleRocketWithLittleWater_WhenStepping3Times_ExpectTransitionToAirStage)
{
    // When
    for (int i = 0; i < 3; i++)
    {
        simulation.step(timeStep);
    }

    // Expect (3 Step)
    EXPECT_NEAR(bottleRocket.get_acceleration(), 330.8712296, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 14.99289456, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 0.318477112, 1e-5);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
    EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
    EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0087581, 1e-5);
    EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 267102.37, 1);
    EXPECT_NEAR(bottleRocket.get_air_density(), 4.379073731, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 0.068758147, 1e-5);
    EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
    EXPECT_TRUE(bottleRocket.determine_chocked_air());
    EXPECT_NEAR(bottleRocket.compute_choked_air_velocity(), 335.4161594, 1e-5);
    EXPECT_NEAR(bottleRocket.compute_choked_air_mass_flow_rate(), 0.066785576, 1e-5);
    EXPECT_NEAR(bottleRocket.get_thrust(), 22.40096133, 1e-5);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -0.954103099, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -0.674311152, 1e-5);
}

// TEST(simulation, GivenBottleRocketWithLittleWater_WhenStepping3Times_ExpectTransitionToAirStage)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.00002};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // When
//     double dt{0.01};
//     Simulation sim(bottleRocket);
//     sim.step(dt);
//     sim.step(dt);
//     sim.step(dt);

//     // Expect (3 Step)
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 330.8712296, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 14.99289456, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 0.318477112, 1e-5);
//     EXPECT_EQ(bottleRocket.get_water_mass(), 0);
//     EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
//     EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0087581, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_gage_air_pressure(), 267102.37, 1);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 4.379073731, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 0.068758147, 1e-5);
//     EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
//     EXPECT_TRUE(bottleRocket.determine_chocked_air());
//     EXPECT_NEAR(bottleRocket.compute_choked_air_velocity(), 335.4161594, 1e-5);
//     EXPECT_NEAR(bottleRocket.compute_choked_air_mass_flow_rate(), 0.066785576, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_thrust(), 22.40096133, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -0.954103099, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -0.674311152, 1e-5);
// }

TEST_F(BottleRocketSimLittleWaterTest,GivenBottleRocketWithLittleWater_WhenTransitioningFromAirToProjectileStages_ExpectZeroThrust)
{
    // When
    for (int i = 0; i < 12; ++i)
    {
        simulation.step(timeStep);
    }

    // Expect
    EXPECT_NEAR(bottleRocket.get_acceleration(), 107.4369904, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 32.89325347, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 2.709381224, 1e-5);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0042892, 1e-5);

    // When
    simulation.step(timeStep);

    // Expect
    EXPECT_NEAR(bottleRocket.get_acceleration(), 89.40572048, 1e-5);
    EXPECT_NEAR(bottleRocket.get_velocity(), 33.78731067, 1e-5);
    EXPECT_NEAR(bottleRocket.get_altitude(), 3.047254331, 1e-5);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
    EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
    EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
    EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0039622, 1e-5);
    EXPECT_NEAR(bottleRocket.get_gage_air_pressure(),  74399.41, 1);
    EXPECT_NEAR(bottleRocket.get_air_density(), 1.981077814, 1e-5);
    EXPECT_NEAR(bottleRocket.get_total_mass(), 0.063962156, 1e-5);
    EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
    EXPECT_FALSE(bottleRocket.determine_chocked_air());
    EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
    EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
    EXPECT_EQ(bottleRocket.get_thrust(), 0);
    EXPECT_NEAR(bottleRocket.get_drag_force(), -4.845421741, 1e-5);
    EXPECT_NEAR(bottleRocket.get_weight(), -0.62727686, 1e-5);
}

// TEST(simulation,GivenBottleRocketWithLittleWater_WhenTransitioningFromAirToProjectileStages_ExpectZeroThrust)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.00002};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);

//     // When
//     double dt{0.01};
//     Simulation sim(bottleRocket);
//     for (int i = 0; i < 12; ++i)
//     {
//         sim.step(dt);
//     }

//     // Expect
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 107.4369904, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 32.89325347, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 2.709381224, 1e-5);
//     EXPECT_EQ(bottleRocket.get_water_mass(), 0);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0042892, 1e-5);

//     // When
//     sim.step(dt);

//     // Expect
//     EXPECT_NEAR(bottleRocket.get_acceleration(), 89.40572048, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_velocity(), 33.78731067, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_altitude(), 3.047254331, 1e-5);
//     EXPECT_EQ(bottleRocket.get_water_mass(), 0);
//     EXPECT_EQ(bottleRocket.compute_water_volume(), 0);
//     EXPECT_EQ(bottleRocket.get_air_volume(), 0.002);
//     EXPECT_NEAR(bottleRocket.get_air_mass(), 0.0039622, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_gage_air_pressure(),  74399.41, 1);
//     EXPECT_NEAR(bottleRocket.get_air_density(), 1.981077814, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_total_mass(), 0.063962156, 1e-5);
//     EXPECT_EQ(bottleRocket.compute_water_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_water_mass_flow_rate(), 0);
//     EXPECT_FALSE(bottleRocket.determine_chocked_air());
//     EXPECT_EQ(bottleRocket.compute_choked_air_velocity(), 0);
//     EXPECT_EQ(bottleRocket.compute_choked_air_mass_flow_rate(), 0);
//     EXPECT_EQ(bottleRocket.get_thrust(), 0);
//     EXPECT_NEAR(bottleRocket.get_drag_force(), -4.845421741, 1e-5);
//     EXPECT_NEAR(bottleRocket.get_weight(), -0.62727686, 1e-5);
// }

TEST_F(testBottleRock,GivenSimulation_WhenStepping_ExpectTimeProgression)
{
    // When
    double timeStep{0.01};
    Simulation sim{bottleRocket, timeStep};

    // Expect
    double runTime = sim.get_run_time();
    EXPECT_EQ(runTime, 0);
    sim.step();
    runTime += timeStep;
    EXPECT_EQ(runTime, 0.01);
    sim.step();
    runTime += timeStep;
    EXPECT_EQ(runTime, 0.02);
}

// TEST(simulation,GivenSimulation_WhenStepping_ExpectTimeProgression)
// {
//     // Given
//     MockBottleRocket bottleRocket{};

//     // When
//     double setPressure{300000};
//     double setWaterVolume{0.001};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_water_volume(setWaterVolume);
//     bottleRocket.set_air_pressure(setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);
//     double timeStep{0.01};
//     Simulation sim{bottleRocket, timeStep};

//     // Expect
//     double runTime = sim.get_run_time();
//     EXPECT_EQ(runTime, 0);
//     sim.step();
//     runTime += timeStep;
//     EXPECT_EQ(runTime, 0.01);
//     sim.step();
//     runTime += timeStep;
//     EXPECT_EQ(runTime, 0.02);
// }

TEST_F(testBottleRock, GivenBottleRocket_WhenReseting_ExpectedZeroStates)
{
    // Given
    bottleRocket.step(0.01);

    // When
    bottleRocket.reset();

    // Expect
    EXPECT_EQ(bottleRocket.get_altitude(), 0);
    EXPECT_EQ(bottleRocket.get_velocity(), 0);
    EXPECT_EQ(bottleRocket.get_acceleration(), 0);
    EXPECT_EQ(bottleRocket.get_air_mass(), 0);
    EXPECT_EQ(bottleRocket.get_water_mass(), 0);
}

// TEST(bottlerocket,GivenBottleRocket_WhenReseting_ExpectedZeroStates)
// {
//     // Given
//     MockBottleRocket bottleRocket{};
//     double setPressure{300000};
//     double setWaterVolume{0.001};
//     double setNozzleDiameter{0.01};
//     bottleRocket.set_pressurized_water(setWaterVolume, setPressure);
//     bottleRocket.set_nozzle_diameter(setNozzleDiameter);
//     bottleRocket.step(0.01);

//     // When
//     bottleRocket.reset();

//     // Expect
//     EXPECT_EQ(bottleRocket.get_altitude(), 0);
//     EXPECT_EQ(bottleRocket.get_velocity(), 0);
//     EXPECT_EQ(bottleRocket.get_acceleration(), 0);
//     EXPECT_EQ(bottleRocket.get_air_mass(), 0);
//     EXPECT_EQ(bottleRocket.get_water_mass(), 0);
// }



// Tests
// test with only pressurized air, no water


TEST(environment,GivenEnvironment_WhenInitializing_ExpectInitialValues)
{
    // Given
    double atmPressure{84800}; // Pa
    double atmTemp{280}; // K
    environment atmosphere(atmPressure, atmTemp);

    // Expect
    EXPECT_EQ(atmosphere.get_pressure(), 84800);
    EXPECT_EQ(atmosphere.get_temperature(), 280);
}

TEST(environment,GivenPressureTempAndGasConstant_WhenUsingIdealGasLaw_ExpectDensity)
{
    // Given
    double atmPressure{84800}; // Pa
    double atmTemp{280}; // K
    double gasConstant{287}; // J/kg K

    // Expect
    double atmDensity{calculate_density_idealGasLaw(atmPressure, atmTemp, gasConstant)};
    EXPECT_NEAR(atmDensity, 1.05525, 1e-5);
}

TEST(bottleRocketUtility,GivenWaterMass_ExpectWaterVolume)
{
    // Given
    double waterMass{1};

    // Expect
    double waterVolume{calculate_water_volume_given_mass(waterMass)};
    EXPECT_NEAR(waterVolume, 0.00100200400801603, 1e-5);
}

TEST(bottleRocketUtility,GivenMassGasConstantTemperatureVolume_WhenUsingIdealGasLaw_ExpectPressure)
{
    // Given
    double mass{1};
    double gasConstant{287};
    double temperature{280};
    double volume{1};

    // Expect
    double pressure{compute_pressure_given_idealGasLaw(volume, mass, gasConstant,temperature)};
    EXPECT_NEAR(pressure,80360,1);
}

TEST(bottleRocketUtility,GivenAbsolutePressureAndAtmosphereicPressure_ExpectGagePressure)
{
    // Given
    double absolutePressure{14};
    double atmosphereicPressure{10};

    // Expect
    double gagePressure{compute_gage_pressure(absolutePressure, atmosphereicPressure)};
    EXPECT_EQ(gagePressure, 4);
}


// TEST(a,b)
// {

// }



// TEST(a,b)
// {

// }


// TEST(a,b)
// {

// }


// TEST(a,b)
// {

// }


// TEST(a,b)
// {

// }

// TEST(a,b)
// {

// }



