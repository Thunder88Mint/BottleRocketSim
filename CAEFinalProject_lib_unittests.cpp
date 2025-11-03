#include "gtest/gtest.h"
// Given - When - Expect

#include "bottlerocket.hpp"


class MockBottleRocket : public BottleRocket
{
public:
    double get_nozzle_diameter() const { return nozzleDiameter; }
    double get_thrust() const { return computeThrust(); };
};


TEST(bottleRocket, GivenbottleRocket_whenInitializing_ExpectEmptyBottle)
{
    MockBottleRocket bottleRocket{};

    EXPECT_EQ(bottleRocket.getAltitude(), 0);
    EXPECT_EQ(bottleRocket.getVelocity(), 0);
    EXPECT_EQ(bottleRocket.getAcceleration(), 0);
    EXPECT_EQ(bottleRocket.getMass(), 0.06);

    EXPECT_EQ(bottleRocket.getAirPressure(), 0);
    EXPECT_EQ(bottleRocket.getWaterVolume(), 0);
    EXPECT_EQ(bottleRocket.get_nozzle_diameter(), 0);

    EXPECT_EQ(bottleRocket.get_thrust(), 0);
}

TEST(bottleRocket, GivenBottleRocket_WhenGivenInputs_ExpectFilledBottle)
{
    // Given
    MockBottleRocket bottleRocket{};

    // When
    bottleRocket.setAirPressure(300000);
    bottleRocket.setWaterVolume(0.001);
    bottleRocket.setNozzleDiameter(.01);

    // Expect
    EXPECT_EQ(bottleRocket.getAltitude(), 0);
    EXPECT_EQ(bottleRocket.getVelocity(), 0);
    EXPECT_EQ(bottleRocket.getAcceleration(), 0);
    EXPECT_EQ(bottleRocket.getMass(), 1.058);

    EXPECT_EQ(bottleRocket.getAirPressure(), 300000);
    EXPECT_EQ(bottleRocket.getWaterVolume(), 0.001);
    EXPECT_EQ(bottleRocket.get_nozzle_diameter(), 0.01);

    EXPECT_NEAR(bottleRocket.get_thrust(), 47.1238898, 1e-5);
}




// Tests
// 0 for any of the inputs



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
