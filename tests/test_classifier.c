#include "unity.h"
#include "classifier/motion_classifier.h"

void setUp(void) {}
void tearDown(void) {}

void test_stationary_low_rms(void) {
    MotionResult_t r = motion_classify_from_result(0.02f, 0.0f, 0.5f);
    TEST_ASSERT_EQUAL(MOTION_STATIONARY, r.state);
}

void test_stationary_zero_speed_any_rms(void) {
    /* below rms threshold, speed threshold both met */
    MotionResult_t r = motion_classify_from_result(0.04f, 2.5f, 1.9f);
    TEST_ASSERT_EQUAL(MOTION_STATIONARY, r.state);
}

void test_driving_high_speed(void) {
    MotionResult_t r = motion_classify_from_result(0.3f, 1.0f, 30.0f);
    TEST_ASSERT_EQUAL(MOTION_DRIVING, r.state);
}

void test_walking_peak_in_gait_band(void) {
    /* peak at 2.0 Hz, clear SNR — walking */
    MotionResult_t r = motion_classify_from_result(0.2f, 2.0f, 3.0f);
    TEST_ASSERT_EQUAL(MOTION_WALKING, r.state);
}

void test_unknown_fallback(void) {
    /* high rms, no speed, no clear gait peak */
    MotionResult_t r = motion_classify_from_result(0.4f, 0.5f, 5.0f);
    TEST_ASSERT_EQUAL(MOTION_UNKNOWN, r.state);
}

void test_rms_stored_in_result(void) {
    MotionResult_t r = motion_classify_from_result(0.021f, 0.0f, 0.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.021f, r.accel_rms_g);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_stationary_low_rms);
    RUN_TEST(test_stationary_zero_speed_any_rms);
    RUN_TEST(test_driving_high_speed);
    RUN_TEST(test_walking_peak_in_gait_band);
    RUN_TEST(test_unknown_fallback);
    RUN_TEST(test_rms_stored_in_result);
    return UNITY_END();
}
