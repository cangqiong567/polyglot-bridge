#include "compute/signal.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

pl_error_t pl_signal_create(pl_signal_t *out, int length, int sample_rate)
{
    if (!out || length <= 0 || sample_rate <= 0)
        return PL_ERR_INVALID_PARAM;

    float *samples = (float *)calloc((size_t)length, sizeof(float));
    if (!samples)
        return PL_ERR_MEMORY;

    out->samples = samples;
    out->length = length;
    out->sample_rate = sample_rate;
    return PL_OK;
}

void pl_signal_destroy(pl_signal_t *s)
{
    if (s && s->samples) {
        free(s->samples);
        s->samples = NULL;
        s->length = 0;
        s->sample_rate = 0;
    }
}

/*
 * Simple low-pass filter using a basic recursive implementation:
 * y[n] = alpha * x[n] + (1 - alpha) * y[n-1]
 * alpha = cutoff / (sample_rate / 2), clamped to [0, 1]
 */
pl_error_t pl_signal_apply_lowpass(pl_signal_t *s, float cutoff)
{
    if (!s || !s->samples)
        return PL_ERR_NULL_PTR;
    if (cutoff <= 0)
        return PL_ERR_INVALID_PARAM;

    float dt = 1.0f / (float)s->sample_rate;
    float tau = 1.0f / (cutoff * 2.0f * (float)M_PI);
    float alpha = dt / (tau + dt);

    float prev = s->samples[0];
    for (int i = 1; i < s->length; i++) {
        prev = alpha * s->samples[i] + (1.0f - alpha) * prev;
        s->samples[i] = prev;
    }
    return PL_OK;
}

/*
 * Simple high-pass filter: y[n] = alpha * (y[n-1] + x[n] - x[n-1])
 * alpha = 1 / (1 + sample_rate / (2 * pi * cutoff))
 */
pl_error_t pl_signal_apply_highpass(pl_signal_t *s, float cutoff)
{
    if (!s || !s->samples)
        return PL_ERR_NULL_PTR;
    if (cutoff <= 0)
        return PL_ERR_INVALID_PARAM;

    float rc = 1.0f / (cutoff * 2.0f * (float)M_PI);
    float dt = 1.0f / (float)s->sample_rate;
    float alpha = rc / (rc + dt);

    float prev = s->samples[0];
    for (int i = 1; i < s->length; i++) {
        float cur = alpha * (prev + s->samples[i] - s->samples[i - 1]);
        s->samples[i] = cur;
        prev = cur;
    }
    return PL_OK;
}

pl_error_t pl_signal_generate_sine(pl_signal_t *s, float freq, float amplitude)
{
    if (!s || !s->samples)
        return PL_ERR_NULL_PTR;
    if (freq <= 0 || amplitude <= 0)
        return PL_ERR_INVALID_PARAM;

    for (int i = 0; i < s->length; i++) {
        float t = (float)i / (float)s->sample_rate;
        s->samples[i] = amplitude * (float)sin(2.0 * M_PI * freq * t);
    }
    return PL_OK;
}

/*
 * Cooley-Tukey radix-2 FFT (in-place, decimation-in-time).
 * Requires signal length to be a power of 2.
 * Output arrays (out_real, out_imag) must be pre-allocated with length elements.
 */
pl_error_t pl_signal_fft(const pl_signal_t *in, float *out_real, float *out_imag)
{
    if (!in || !in->samples || !out_real || !out_imag)
        return PL_ERR_NULL_PTR;

    int n = in->length;

    // Check power of 2
    if (n <= 0 || (n & (n - 1)) != 0)
        return PL_ERR_INVALID_PARAM;

    // Copy input
    for (int i = 0; i < n; i++) {
        out_real[i] = in->samples[i];
        out_imag[i] = 0.0f;
    }

    // Bit-reversal permutation
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j) {
            float tmp_r = out_real[i]; out_real[i] = out_real[j]; out_real[j] = tmp_r;
            float tmp_i = out_imag[i]; out_imag[i] = out_imag[j]; out_imag[j] = tmp_i;
        }
    }

    // Cooley-Tukey butterfly
    for (int len = 2; len <= n; len <<= 1) {
        float angle = -2.0f * (float)M_PI / (float)len;
        float w_real = cosf(angle);
        float w_imag = sinf(angle);
        for (int i = 0; i < n; i += len) {
            float cur_real = 1.0f, cur_imag = 0.0f;
            for (int j = 0; j < len / 2; j++) {
                int even = i + j;
                int odd  = i + j + len / 2;
                float t_real = cur_real * out_real[odd] - cur_imag * out_imag[odd];
                float t_imag = cur_real * out_imag[odd] + cur_imag * out_real[odd];
                out_real[odd] = out_real[even] - t_real;
                out_imag[odd] = out_imag[even] - t_imag;
                out_real[even] += t_real;
                out_imag[even] += t_imag;
                // Rotate twiddle factor
                float nw_real = cur_real * w_real - cur_imag * w_imag;
                cur_imag = cur_real * w_imag + cur_imag * w_real;
                cur_real = nw_real;
            }
        }
    }
    return PL_OK;
}

/*
 * Band-pass filter: applies lowpass then highpass in series.
 */
pl_error_t pl_signal_bandpass(pl_signal_t *s, float low_cutoff, float high_cutoff)
{
    if (!s || !s->samples)
        return PL_ERR_NULL_PTR;
    if (low_cutoff <= 0 || high_cutoff <= 0 || low_cutoff >= high_cutoff)
        return PL_ERR_INVALID_PARAM;

    // Bandpass = lowpass + highpass on the result
    pl_error_t err = pl_signal_apply_lowpass(s, high_cutoff);
    if (err != PL_OK) return err;
    return pl_signal_apply_highpass(s, low_cutoff);
}

/*
 * Simple moving average filter.
 * out must be different from in (or call pl_signal_create on out first).
 */
pl_error_t pl_signal_moving_average(const pl_signal_t *in, pl_signal_t *out, int window_size)
{
    if (!in || !in->samples || !out)
        return PL_ERR_NULL_PTR;
    if (window_size <= 0)
        return PL_ERR_INVALID_PARAM;

    // Allocate output if needed
    if (!out->samples) {
        pl_error_t err = pl_signal_create(out, in->length, in->sample_rate);
        if (err != PL_OK) return err;
    } else if (out->length != in->length) {
        return PL_ERR_SIZE_MISMATCH;
    }

    int half = window_size / 2;
    for (int i = 0; i < in->length; i++) {
        float sum = 0.0f;
        int count = 0;
        for (int j = i - half; j <= i + half; j++) {
            if (j >= 0 && j < in->length) {
                sum += in->samples[j];
                count++;
            }
        }
        out->samples[i] = sum / (float)count;
    }
    return PL_OK;
}

/*
 * Discrete convolution: out[n] = sum_k a[k] * b[n-k]
 * Output length = a->length + b->length - 1.
 * out must be pre-created with sufficient length, or NULL to auto-create.
 */
pl_error_t pl_signal_convolve(const pl_signal_t *a, const pl_signal_t *b, pl_signal_t *out)
{
    if (!a || !b || !a->samples || !b->samples || !out)
        return PL_ERR_NULL_PTR;

    int out_len = a->length + b->length - 1;

    // Auto-create output if needed
    if (!out->samples) {
        pl_error_t err = pl_signal_create(out, out_len, a->sample_rate);
        if (err != PL_OK) return err;
    } else if (out->length != out_len) {
        return PL_ERR_SIZE_MISMATCH;
    }

    for (int i = 0; i < out_len; i++)
        out->samples[i] = 0.0f;

    for (int i = 0; i < a->length; i++) {
        for (int j = 0; j < b->length; j++) {
            out->samples[i + j] += a->samples[i] * b->samples[j];
        }
    }
    return PL_OK;
}
