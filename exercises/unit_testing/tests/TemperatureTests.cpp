#include <gtest/gtest.h>

#include "Temperature.h"

TEST(TemperatureTests, FreezingPoint) {
    double result = fahrenheitToCelsius(32.0);

    EXPECT_EQ(result, 0.0);
}
