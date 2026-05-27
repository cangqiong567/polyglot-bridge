#include "compute/image.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

pl_error_t pl_image_create(pl_image_t *out, int width, int height)
{
    if (!out || width <= 0 || height <= 0)
        return PL_ERR_INVALID_PARAM;

    float *pixels = (float *)calloc((size_t)(width * height), sizeof(float));
    if (!pixels)
        return PL_ERR_MEMORY;

    out->pixels = pixels;
    out->width = width;
    out->height = height;
    return PL_OK;
}

void pl_image_destroy(pl_image_t *img)
{
    if (img && img->pixels) {
        free(img->pixels);
        img->pixels = NULL;
        img->width = 0;
        img->height = 0;
    }
}

/* Bilinear interpolation resize */
pl_error_t pl_image_resize(const pl_image_t *in, pl_image_t *out, int new_w, int new_h)
{
    if (!in || !out || !in->pixels)
        return PL_ERR_NULL_PTR;
    if (new_w <= 0 || new_h <= 0)
        return PL_ERR_INVALID_PARAM;

    pl_error_t err = pl_image_create(out, new_w, new_h);
    if (err != PL_OK)
        return err;

    float x_ratio = (float)(in->width - 1) / (float)new_w;
    float y_ratio = (float)(in->height - 1) / (float)new_h;

    for (int y = 0; y < new_h; y++) {
        for (int x = 0; x < new_w; x++) {
            float fx = x * x_ratio;
            float fy = y * y_ratio;
            int ix = (int)fx;
            int iy = (int)fy;
            float dx = fx - (float)ix;
            float dy = fy - (float)iy;

            int ix1 = (ix + 1 < in->width)  ? ix + 1 : ix;
            int iy1 = (iy + 1 < in->height) ? iy + 1 : iy;

            float v00 = in->pixels[iy  * in->width  + ix];
            float v01 = in->pixels[iy  * in->width  + ix1];
            float v10 = in->pixels[iy1 * in->width  + ix];
            float v11 = in->pixels[iy1 * in->width  + ix1];

            float top = v00 + (v01 - v00) * dx;
            float bot = v10 + (v11 - v10) * dx;
            out->pixels[y * new_w + x] = top + (bot - top) * dy;
        }
    }
    return PL_OK;
}

/* 2D convolution with zero-padding */
pl_error_t pl_image_conv2d(const pl_image_t *in, const pl_matrix_t *kernel, pl_image_t *out)
{
    if (!in || !kernel || !out || !in->pixels || !kernel->data)
        return PL_ERR_NULL_PTR;
    if (kernel->rows % 2 == 0 || kernel->cols % 2 == 0)
        return PL_ERR_INVALID_PARAM;

    int kw = kernel->cols, kh = kernel->rows;
    int pad_x = kw / 2, pad_y = kh / 2;

    pl_error_t err = pl_image_create(out, in->width, in->height);
    if (err != PL_OK)
        return err;

    for (int y = 0; y < in->height; y++) {
        for (int x = 0; x < in->width; x++) {
            float sum = 0.0f;
            for (int ky = 0; ky < kh; ky++) {
                for (int kx = 0; kx < kw; kx++) {
                    int ix = x + kx - pad_x;
                    int iy = y + ky - pad_y;
                    if (ix >= 0 && ix < in->width && iy >= 0 && iy < in->height) {
                        sum += in->pixels[iy * in->width + ix]
                             * kernel->data[ky * kw + kx];
                    }
                }
            }
            out->pixels[y * in->width + x] = sum;
        }
    }
    return PL_OK;
}

pl_error_t pl_image_apply_threshold(const pl_image_t *in, pl_image_t *out, float threshold)
{
    if (!in || !out || !in->pixels)
        return PL_ERR_NULL_PTR;

    pl_error_t err = pl_image_create(out, in->width, in->height);
    if (err != PL_OK)
        return err;

    int n = in->width * in->height;
    for (int i = 0; i < n; i++)
        out->pixels[i] = (in->pixels[i] >= threshold) ? 1.0f : 0.0f;

    return PL_OK;
}

/*
 * Histogram equalization for grayscale images.
 * Computes the CDF and maps pixel values to achieve uniform distribution.
 */
pl_error_t pl_image_histogram_equalize(const pl_image_t *in, pl_image_t *out)
{
    if (!in || !out || !in->pixels)
        return PL_ERR_NULL_PTR;

    pl_error_t err = pl_image_create(out, in->width, in->height);
    if (err != PL_OK) return err;

    int n = in->width * in->height;

    // Build histogram (256 bins, normalized to [0,1])
    int hist[256] = {0};
    for (int i = 0; i < n; i++) {
        int bin = (int)(in->pixels[i] * 255.0f);
        if (bin < 0) bin = 0;
        if (bin > 255) bin = 255;
        hist[bin]++;
    }

    // Compute CDF
    int cdf[256];
    int cum = 0;
    for (int i = 0; i < 256; i++) {
        cum += hist[i];
        cdf[i] = cum;
    }

    // Map pixels using CDF
    int cdf_min = 0;
    for (int i = 0; i < 256; i++) {
        if (cdf[i] > 0) { cdf_min = cdf[i]; break; }
    }

    float scale = 255.0f / (float)(n - cdf_min);
    for (int i = 0; i < n; i++) {
        int bin = (int)(in->pixels[i] * 255.0f);
        if (bin < 0) bin = 0;
        if (bin > 255) bin = 255;
        int mapped = (int)(((float)(cdf[bin] - cdf_min) * scale) + 0.5f);
        if (mapped < 0) mapped = 0;
        if (mapped > 255) mapped = 255;
        out->pixels[i] = (float)mapped / 255.0f;
    }

    return PL_OK;
}

/*
 * Flip image.
 * direction: 0 = horizontal (mirror left-right), 1 = vertical (mirror top-bottom).
 */
pl_error_t pl_image_flip(const pl_image_t *in, pl_image_t *out, int direction)
{
    if (!in || !out || !in->pixels)
        return PL_ERR_NULL_PTR;

    pl_error_t err = pl_image_create(out, in->width, in->height);
    if (err != PL_OK) return err;

    int w = in->width, h = in->height;

    if (direction == 0) {
        // Horizontal flip
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                out->pixels[y * w + x] = in->pixels[y * w + (w - 1 - x)];
            }
        }
    } else if (direction == 1) {
        // Vertical flip
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                out->pixels[y * w + x] = in->pixels[(h - 1 - y) * w + x];
            }
        }
    } else {
        pl_image_destroy(out);
        return PL_ERR_INVALID_PARAM;
    }

    return PL_OK;
}

/*
 * Rotate image by an arbitrary angle (degrees) using bilinear interpolation.
 * Output image has the same dimensions as input; corners may be clipped.
 */
pl_error_t pl_image_rotate(const pl_image_t *in, pl_image_t *out, float angle_deg)
{
    if (!in || !out || !in->pixels)
        return PL_ERR_NULL_PTR;

    pl_error_t err = pl_image_create(out, in->width, in->height);
    if (err != PL_OK) return err;

    int w = in->width, h = in->height;
    float rad = angle_deg * (float)M_PI / 180.0f;
    float cos_a = cosf(rad);
    float sin_a = sinf(rad);

    // Center of rotation
    float cx = (float)(w - 1) / 2.0f;
    float cy = (float)(h - 1) / 2.0f;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            // Rotate output coordinate back to input space
            float dx = (float)x - cx;
            float dy = (float)y - cy;
            float sx = cos_a * dx + sin_a * dy + cx;
            float sy = -sin_a * dx + cos_a * dy + cy;

            // Bilinear interpolation in input space
            int ix = (int)sx;
            int iy = (int)sy;
            if (ix < 0 || ix >= w - 1 || iy < 0 || iy >= h - 1) {
                out->pixels[y * w + x] = 0.0f;
                continue;
            }

            float fx = sx - (float)ix;
            float fy = sy - (float)iy;

            float v00 = in->pixels[iy * w + ix];
            float v01 = in->pixels[iy * w + ix + 1];
            float v10 = in->pixels[(iy + 1) * w + ix];
            float v11 = in->pixels[(iy + 1) * w + ix + 1];

            float top = v00 + (v01 - v00) * fx;
            float bot = v10 + (v11 - v10) * fx;
            out->pixels[y * w + x] = top + (bot - top) * fy;
        }
    }

    return PL_OK;
}

/*
 * Adjust brightness and contrast.
 * brightness: additive shift (-1.0 to 1.0). contrast: multiplicative factor (0.0+).
 * Result is clamped to [0, 1].
 */
pl_error_t pl_image_adjust_brightness(const pl_image_t *in, pl_image_t *out, float brightness, float contrast)
{
    if (!in || !out || !in->pixels)
        return PL_ERR_NULL_PTR;

    pl_error_t err = pl_image_create(out, in->width, in->height);
    if (err != PL_OK) return err;

    int n = in->width * in->height;

    // Apply: out = clamp((in - 0.5) * contrast + 0.5 + brightness, 0, 1)
    for (int i = 0; i < n; i++) {
        float val = (in->pixels[i] - 0.5f) * contrast + 0.5f + brightness;
        if (val < 0.0f) val = 0.0f;
        if (val > 1.0f) val = 1.0f;
        out->pixels[i] = val;
    }

    return PL_OK;
}
