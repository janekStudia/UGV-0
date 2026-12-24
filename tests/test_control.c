#include "unity.h"

#include "../App/Src/control.c" // because testing static functions

TIM_HandleTypeDef htim2 = {
    .Init = {
        .Period = 1000U,
    },
};

void setUp(void) {}
void tearDown(void) {}

void test_duty_cycle_clamping_too_high(void)
{
    TEST_ASSERT_EQUAL(1000, clamped_duty_cycle(2000, 1000));
    TEST_ASSERT_EQUAL(500, clamped_duty_cycle(501, 500));
}

void test_duty_cycle_clamping_too_low(void)
{
    TEST_ASSERT_EQUAL(0, clamped_duty_cycle(-100,500));
    TEST_ASSERT_EQUAL(0, clamped_duty_cycle(-1,1000));
}

void test_duty_cycle_clamping_within_range(void)
{
    TEST_ASSERT_EQUAL(0, clamped_duty_cycle(0,300));
    TEST_ASSERT_EQUAL(1, clamped_duty_cycle(1,500));
    TEST_ASSERT_EQUAL(515, clamped_duty_cycle(515,1200));
    TEST_ASSERT_EQUAL(200, clamped_duty_cycle(200,200));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_duty_cycle_clamping_too_high);
    RUN_TEST(test_duty_cycle_clamping_too_low);
    RUN_TEST(test_duty_cycle_clamping_within_range);
    
    return UNITY_END();
}