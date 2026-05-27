#ifndef POLYLINK_SIGNAL_H
#define POLYLINK_SIGNAL_H

#include "compute.h"

#ifdef __cplusplus
extern "C" {
#endif

PL_EXPORT pl_error_t pl_signal_create(pl_signal_t *out, int length, int sample_rate);
PL_EXPORT void      pl_signal_destroy(pl_signal_t *s);
PL_EXPORT pl_error_t pl_signal_apply_lowpass(pl_signal_t *s, float cutoff);
PL_EXPORT pl_error_t pl_signal_apply_highpass(pl_signal_t *s, float cutoff);
PL_EXPORT pl_error_t pl_signal_generate_sine(pl_signal_t *s, float freq, float amplitude);
PL_EXPORT pl_error_t pl_signal_fft(const pl_signal_t *in, float *out_real, float *out_imag);
PL_EXPORT pl_error_t pl_signal_bandpass(pl_signal_t *s, float low_cutoff, float high_cutoff);
PL_EXPORT pl_error_t pl_signal_moving_average(const pl_signal_t *in, pl_signal_t *out, int window_size);
PL_EXPORT pl_error_t pl_signal_convolve(const pl_signal_t *a, const pl_signal_t *b, pl_signal_t *out);

#ifdef __cplusplus
}
#endif

#endif /* POLYLINK_SIGNAL_H */
