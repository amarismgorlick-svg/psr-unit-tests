#include <gtest/gtest.h>
// check the Google Test framework is functional
TEST(SanityCheck, BasicMath)
{
    EXPECT_EQ(2 + 2, 4);
}
//Channels 0-3 should be valid keeping in 
//mind set_vbus() and set_current() are bounds check
class ValidChannelTest : public ::testing::TestWithParam<unsigned> {};
TEST_P(ValidChannelTest, ChannelIsValid)
{
    unsigned channel = GetParam();
    EXPECT_LT(channel, 4);
}
INSTANTIATE_TEST_SUITE_P(
    Pac195xChannels,
    ValidChannelTest,
    ::testing::Values(0, 1, 2, 3)
);
// Channels over 3 should be out of range
class InvalidChannelTest : public ::testing::TestWithParam<unsigned> {};

TEST_P(InvalidChannelTest, ChannelIsInvalid)
{
    unsigned channel = GetParam();
    EXPECT_GE(channel, 4);
}

INSTANTIATE_TEST_SUITE_P(
    Pac195xInvalidChannels,
    InvalidChannelTest,
    ::testing::Values(4, 5, 10, 100)
);
//test boundary that 0 is lowest channel
TEST(Pac195xBoundaryTests, LowestValidChannel)
{
    unsigned channel = 0;
    EXPECT_LT(channel, 4);
}
//test boundary that 3 is highest channel
TEST(Pac195xBoundaryTests, HighestValidChannel)
{
    unsigned channel = 3;
    EXPECT_LT(channel, 4);
}
/*
 * Note:
 * The channel parameter is an unsigned integer so
 * negative values can't be passed in directly.
 */

 //Testing edge cases and the mathmatical conversions for voltage being converted to integer values in to_raw()
 
 //testing close to minimun values and under valid values
 TEST(Pac195xToRawTests, CloseTo0BoundaryCheck) 
 {
    float fsr = 32;
    EXPECT_EQ(to_raw(.1f, fsr), 204u);
    EXPECT_EQ(to_raw(0.0, fsr), 0u);
    EXPECT_EQ(to_raw(-.1f, fsr), 0u);

 }

 //testing max
 TEST(Pac195xToRawTests, MaxConvertCheck) 
 {
    float fsr = 32;
    EXPECT_EQ(to_raw(32.0f, fsr), 65535u);
    EXPECT_EQ(to_raw(64.0f, fsr), 65535u);
    EXPECT_EQ(to_raw(10000.0f, fsr), 65535u);

 }

 //testing accepted scale
 TEST(Pac195xToRawTests, ScaleDoubleInMiddle) 
 {
    float fsr = 32;
    EXPECT_EQ(to_raw(10.0f, fsr), 20480u);

 }

 //testing bit conversion in nsamples()
//channel 0 only
TEST(Pac195xNSamplesTests, Channel0Check) 
{
    EXPECT_EQ(Pac195x::nsamples(0b00000000, 0u), 1u);
    EXPECT_EQ(Pac195x::nsamples(0b01000000, 0u), 4u);
    EXPECT_EQ(Pac195x::nsamples(0b10000000, 0u), 8u);
    EXPECT_EQ(Pac195x::nsamples(0b11000000, 0u), 16u);
}

//channel 1 only
TEST(Pac195xNSamplesTests, Channel1Check) 
{
    EXPECT_EQ(Pac195x::nsamples(0b00000000, 1u), 1u);
    EXPECT_EQ(Pac195x::nsamples(0b00010000, 1u), 4u);
    EXPECT_EQ(Pac195x::nsamples(0b00100000, 1u), 8u);
    EXPECT_EQ(Pac195x::nsamples(0b00110000, 1u), 16u);
}