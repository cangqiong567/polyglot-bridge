#include "compute/signal.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>

int main(void)
{
    pl_signal_t s;

    /* Test: generate sine wave and apply lowpass */
    assert(pl_signal_create(&s, 1000, 44100) == PL_OK);
    assert(pl_signal_generate_sine(&s, 440.0f, 1.0f) == PL_OK);

    /* Verify sine wave amplitude */
    float max_val = 0.0f;
    for (int i = 0; i < s.length; i++) {
        float abs_v = fabsf(s.samples[i]);
        if (abs_v > max_val) max_val = abs_v;
    }
    assert(fabsf(max_val - 1.0f) < 0.01f);

    /* Apply lowpass filter */
    assert(pl_signal_apply_lowpass(&s, 500.0f) == PL_OK);

    /* Apply highpass filter */
    assert(pl_signal_apply_highpass(&s, 200.0f) == PL_OK);

    pl_signal_destroy(&s);

    /* Null pointer test */
    assert(pl_signal_create(NULL, 1, 1) == PL_ERR_INVALID_PARAM);
    assert(pl_signal_apply_lowpass(NULL, 100) == PL_ERR_NULL_PTR);

    printf("All signal tests passed!\n");
    return 0;
}
