#ifndef POLYLINK_COMPUTE_H
#define POLYLINK_COMPUTE_H

#include <stddef.h>
#include <stdint.h>

/* Platform export macros */
#ifdef _WIN32
    #ifdef POLYLINK_COMPUTE_EXPORTS
        #define PL_EXPORT __declspec(dllexport)
    #else
        #define PL_EXPORT __declspec(dllimport)
    #endif
#else
    #define PL_EXPORT __attribute__((visibility("default")))
#endif

/* Error codes */
typedef enum {
    PL_OK = 0,
    PL_ERR_NULL_PTR = -1,
    PL_ERR_SIZE_MISMATCH = -2,
    PL_ERR_INVALID_PARAM = -3,
    PL_ERR_MEMORY = -4,
} pl_error_t;

/* Matrix structure */
typedef struct {
    float *data;
    int rows;
    int cols;
} pl_matrix_t;

/* Signal structure */
typedef struct {
    float *samples;
    int length;
    int sample_rate;
} pl_signal_t;

/* Image structure (grayscale) */
typedef struct {
    float *pixels;
    int width;
    int height;
} pl_image_t;

#ifdef __cplusplus
extern "C" {
#endif

/* =================== Matrix Operations =================== */

PL_EXPORT pl_error_t pl_matrix_create(pl_matrix_t *out, int rows, int cols);
PL_EXPORT void pl_matrix_destroy(pl_matrix_t *m);
PL_EXPORT pl_error_t pl_matrix_mul(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_add(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_sub(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_transpose(const pl_matrix_t *in, pl_matrix_t *out);
PL_EXPORT void pl_matrix_fill(pl_matrix_t *m, float val);
PL_EXPORT pl_error_t pl_matrix_trace(const pl_matrix_t *m, float *out);
PL_EXPORT pl_error_t pl_matrix_determinant(const pl_matrix_t *m, float *out);
PL_EXPORT pl_error_t pl_matrix_inverse(const pl_matrix_t *in, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_hadamard(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);

/* =================== Signal Processing =================== */

PL_EXPORT pl_error_t pl_signal_create(pl_signal_t *out, int length, int sample_rate);
PL_EXPORT void pl_signal_destroy(pl_signal_t *s);
PL_EXPORT pl_error_t pl_signal_apply_lowpass(pl_signal_t *s, float cutoff);
PL_EXPORT pl_error_t pl_signal_apply_highpass(pl_signal_t *s, float cutoff);
PL_EXPORT pl_error_t pl_signal_generate_sine(pl_signal_t *s, float freq, float amplitude);
PL_EXPORT pl_error_t pl_signal_fft(const pl_signal_t *in, float *out_real, float *out_imag);
PL_EXPORT pl_error_t pl_signal_bandpass(pl_signal_t *s, float low_cutoff, float high_cutoff);
PL_EXPORT pl_error_t pl_signal_moving_average(const pl_signal_t *in, pl_signal_t *out, int window_size);
PL_EXPORT pl_error_t pl_signal_convolve(const pl_signal_t *a, const pl_signal_t *b, pl_signal_t *out);

/* =================== Image Processing ===================== */

PL_EXPORT pl_error_t pl_image_create(pl_image_t *out, int width, int height);
PL_EXPORT void pl_image_destroy(pl_image_t *img);
PL_EXPORT pl_error_t pl_image_resize(const pl_image_t *in, pl_image_t *out, int new_w, int new_h);
PL_EXPORT pl_error_t pl_image_conv2d(const pl_image_t *in, const pl_matrix_t *kernel, pl_image_t *out);
PL_EXPORT pl_error_t pl_image_apply_threshold(const pl_image_t *in, pl_image_t *out, float threshold);
PL_EXPORT pl_error_t pl_image_histogram_equalize(const pl_image_t *in, pl_image_t *out);
PL_EXPORT pl_error_t pl_image_flip(const pl_image_t *in, pl_image_t *out, int direction);
PL_EXPORT pl_error_t pl_image_rotate(const pl_image_t *in, pl_image_t *out, float angle_deg);
PL_EXPORT pl_error_t pl_image_adjust_brightness(const pl_image_t *in, pl_image_t *out, float brightness, float contrast);

#ifdef __cplusplus
}
#endif

#endif /* POLYLINK_COMPUTE_H */
