#include "unity.h"

#include "../App/Src/soc.c"

void setUp(void) {}
void tearDown(void) {}

void test_soc_clamps_below_min_voltage_2s(void)
{
    /* 2S min = 6000 mV */
    TEST_ASSERT_EQUAL_INT(0, get_soc_from_voltage(6000));
    TEST_ASSERT_EQUAL_INT(0, get_soc_from_voltage(5999));
    TEST_ASSERT_EQUAL_INT(0, get_soc_from_voltage(0));
    TEST_ASSERT_EQUAL_INT(0, get_soc_from_voltage(-1000));
}

void test_soc_clamps_above_max_voltage_2s(void)
{
    /* 2S max = 8400 mV */
    TEST_ASSERT_EQUAL_INT(100, get_soc_from_voltage(8400));
    TEST_ASSERT_EQUAL_INT(100, get_soc_from_voltage(8401));
    TEST_ASSERT_EQUAL_INT(100, get_soc_from_voltage(10000));
}

void test_soc_exact_lookup_points_2s(void)
{
    TEST_ASSERT_EQUAL_INT(0,  get_soc_from_voltage(3000 * 2));
    TEST_ASSERT_EQUAL_INT(10, get_soc_from_voltage(3450 * 2));
    TEST_ASSERT_EQUAL_INT(20, get_soc_from_voltage(3600 * 2));
    TEST_ASSERT_EQUAL_INT(30, get_soc_from_voltage(3680 * 2));
    TEST_ASSERT_EQUAL_INT(40, get_soc_from_voltage(3730 * 2));
    TEST_ASSERT_EQUAL_INT(50, get_soc_from_voltage(3780 * 2));
    TEST_ASSERT_EQUAL_INT(60, get_soc_from_voltage(3840 * 2));
    TEST_ASSERT_EQUAL_INT(70, get_soc_from_voltage(3900 * 2));
    TEST_ASSERT_EQUAL_INT(80, get_soc_from_voltage(3980 * 2));
    TEST_ASSERT_EQUAL_INT(90, get_soc_from_voltage(4080 * 2));
    TEST_ASSERT_EQUAL_INT(100, get_soc_from_voltage(4200 * 2));
}

void test_soc_linear_interpolation_2s(void)
{
    /* 6000 mV (0%) to 6900 mV (10%) -> midpoint 6450 mV = 5% */
    TEST_ASSERT_EQUAL_INT(5, get_soc_from_voltage(6450));

    /* 7200 mV (20%) to 7360 mV (30%) -> midpoint 7280 mV = 25% */
    TEST_ASSERT_EQUAL_INT(25, get_soc_from_voltage(7280));

    /* 8160 mV (90%) to 8400 mV (100%) -> midpoint 8280 mV = 95% */
    TEST_ASSERT_EQUAL_INT(95, get_soc_from_voltage(8280));

    /* Integer truncation: 7460 mV (40%) to 7560 mV (50%), +24 mV -> 40 + 240/100 = 42% */
    TEST_ASSERT_EQUAL_INT(42, get_soc_from_voltage(7484));
}

void test_soc_boundary_transitions_just_above_knot(void)
{
    /* Just above 6900 mV (10%) on [6900..7200] -> 10 + (10*1)/300 = 10 */
    TEST_ASSERT_EQUAL_INT(10, get_soc_from_voltage(6901));

    /* Just below 7200 mV (20%) on [6900..7200] -> 10 + (10*299)/300 = 19 */
    TEST_ASSERT_EQUAL_INT(19, get_soc_from_voltage(7199));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_soc_clamps_below_min_voltage_2s);
    RUN_TEST(test_soc_clamps_above_max_voltage_2s);
    RUN_TEST(test_soc_exact_lookup_points_2s);
    RUN_TEST(test_soc_linear_interpolation_2s);
    RUN_TEST(test_soc_boundary_transitions_just_above_knot);

    return UNITY_END();
}