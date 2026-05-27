#ifndef POLYLINK_IMAGE_H
#define POLYLINK_IMAGE_H

#include "compute.h"

#ifdef __cplusplus
extern "C" {
#endif

PL_EXPORT pl_error_t pl_image_create(pl_image_t *out, int width, int height);
PL_EXPORT void      pl_image_destroy(pl_image_t *img);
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

#endif /* POLYLINK_IMAGE_H */
