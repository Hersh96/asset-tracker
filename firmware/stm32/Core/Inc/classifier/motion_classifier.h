#pragma once
#include "types.h"

#define CLASSIFIER_N        128
#define CLASSIFIER_FS_HZ    100

/* Full pipeline: runs FFT on STM32 FPU, then decision tree.
   NOT callable on host — depends on arm_math.h.            */
#ifndef HOST_TEST
MotionResult_t motion_classify(const float *accel_mag_samples, float speed_kmh);
#endif

/* Pure decision tree — testable on host.
   accel_rms_g : RMS of accel magnitude after gravity removal
   fft_peak_hz : dominant frequency bin converted to Hz
   speed_kmh   : GPS speed                                   */
MotionResult_t motion_classify_from_result(float accel_rms_g,
                                           float fft_peak_hz,
                                           float speed_kmh);
