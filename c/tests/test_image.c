#include "compute/image.h"
#include "compute/matrix.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>

int main(void)
{
    pl_image_t img, resized, conv;
    pl_matrix_t kernel;

    /* Test: create 4x4 image */
    assert(pl_image_create(&img, 4, 4) == PL_OK);
    assert(img.width == 4 && img.height == 4);

    /* Fill with a gradient pattern */
    for (int y = 0; y < 4; y++)
        for (int x = 0; x < 4; x++)
            img.pixels[y * 4 + x] = (float)(y * 4 + x) / 15.0f;

    /* Test: resize 4x4 -> 2x2 */
    assert(pl_image_resize(&img, &resized, 2, 2) == PL_OK);
    assert(resized.width == 2 && resized.height == 2);

    pl_image_destroy(&resized);

    /* Test: conv2d with 3x3 edge detection kernel */
    assert(pl_matrix_create(&kernel, 3, 3) == PL_OK);
    float edge_data[9] = {-1, -1, -1, -1, 8, -1, -1, -1, -1};
    for (int i = 0; i < 9; i++)
        kernel.data[i] = edge_data[i];

    assert(pl_image_conv2d(&img, &kernel, &conv) == PL_OK);
    assert(conv.width == 4 && conv.height == 4);

    pl_image_destroy(&conv);

    /* Test: apply threshold */
    pl_image_t thresholded;
    assert(pl_image_apply_threshold(&img, &thresholded, 0.5f) == PL_OK);
    for (int i = 0; i < 16; i++) {
        float expected = (i / 15.0f >= 0.5f) ? 1.0f : 0.0f;
        assert(fabsf(thresholded.pixels[i] - expected) < 1e-6f);
    }

    pl_image_destroy(&thresholded);
    pl_image_destroy(&img);
    pl_matrix_destroy(&kernel);

    /* Null pointer tests */
    assert(pl_image_create(NULL, 1, 1) == PL_ERR_INVALID_PARAM);
    assert(pl_image_resize(NULL, &img, 1, 1) == PL_ERR_NULL_PTR);
    assert(pl_image_conv2d(NULL, &kernel, &conv) == PL_ERR_NULL_PTR);

    printf("All image tests passed!\n");
    return 0;
}
