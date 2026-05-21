#include "classifier/motion_classifier.h"
#include <math.h>

#ifndef HOST_TEST
#include "arm_math.h"

static arm_rfft_fast_instance_f32 s_fft;
static bool s_fft_init = false;

MotionResult_t motion_classify(const float *samples, float speed_kmh) {
    if (!s_fft_init) {
        arm_rfft_fast_init_f32(&s_fft, CLASSIFIER_N);
        s_fft_init = true;
    }

    /* Copy to mutable buffer (arm_rfft_fast_f32 writes output in-place) */
    float in[CLASSIFIER_N];
    float out[CLASSIFIER_N];
    arm_copy_f32((float32_t *)samples, in, CLASSIFIER_N);

    arm_rfft_fast_f32(&s_fft, in, out, 0);

    /* Magnitude of bins 1..63 (skip DC at bin 0) */
    float mag[CLASSIFIER_N / 2];
    mag[0] = fabsf(out[0]);
    for (int i = 1; i < CLASSIFIER_N / 2; i++) {
        float re = out[2 * i];
        float im = out[2 * i + 1];
        mag[i] = sqrtf(re * re + im * im);
    }

    /* RMS of magnitude spectrum */
    float32_t rms;
    arm_rms_f32(mag, CLASSIFIER_N / 2, &rms);

    /* Dominant bin */
    float32_t peak_val;
    uint32_t  peak_idx;
    arm_max_f32(&mag[1], CLASSIFIER_N / 2 - 1, &peak_val, &peak_idx);
    peak_idx += 1; /* offset for skipped DC */
    float peak_hz = (float)peak_idx * (float)CLASSIFIER_FS_HZ / (float)CLASSIFIER_N;

    return motion_classify_from_result(rms, peak_hz, speed_kmh);
}
#endif /* HOST_TEST */

/* Thresholds */
#define STAT_RMS_THRESH    0.05f
#define STAT_SPEED_THRESH  2.0f
#define DRIVE_SPEED_THRESH 15.0f
#define WALK_FREQ_LO       1.5f
#define WALK_FREQ_HI       3.0f

MotionResult_t motion_classify_from_result(float accel_rms_g,
                                           float fft_peak_hz,
                                           float speed_kmh) {
    MotionResult_t r = {
        .accel_rms_g = accel_rms_g,
        .fft_peak_hz = fft_peak_hz,
        .state       = MOTION_UNKNOWN,
    };

    if (accel_rms_g < STAT_RMS_THRESH && speed_kmh < STAT_SPEED_THRESH) {
        r.state = MOTION_STATIONARY;
    } else if (speed_kmh >= DRIVE_SPEED_THRESH) {
        r.state = MOTION_DRIVING;
    } else if (fft_peak_hz >= WALK_FREQ_LO && fft_peak_hz <= WALK_FREQ_HI) {
        r.state = MOTION_WALKING;
    }

    return r;
}
