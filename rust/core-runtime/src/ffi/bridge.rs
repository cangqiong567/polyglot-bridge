use libc::c_int;
use super::types::{PlMatrix, PlSignal, PlImage};

extern "C" {
    // === Matrix ===
    pub fn pl_matrix_create(out: *mut PlMatrix, rows: c_int, cols: c_int) -> c_int;
    pub fn pl_matrix_destroy(m: *mut PlMatrix);
    pub fn pl_matrix_mul(a: *const PlMatrix, b: *const PlMatrix, out: *mut PlMatrix) -> c_int;
    pub fn pl_matrix_add(a: *const PlMatrix, b: *const PlMatrix, out: *mut PlMatrix) -> c_int;
    pub fn pl_matrix_sub(a: *const PlMatrix, b: *const PlMatrix, out: *mut PlMatrix) -> c_int;
    pub fn pl_matrix_transpose(inp: *const PlMatrix, out: *mut PlMatrix) -> c_int;
    pub fn pl_matrix_fill(m: *mut PlMatrix, val: f32);
    pub fn pl_matrix_trace(m: *const PlMatrix, out: *mut f32) -> c_int;
    pub fn pl_matrix_determinant(m: *const PlMatrix, out: *mut f32) -> c_int;
    pub fn pl_matrix_inverse(inp: *const PlMatrix, out: *mut PlMatrix) -> c_int;
    pub fn pl_matrix_hadamard(a: *const PlMatrix, b: *const PlMatrix, out: *mut PlMatrix) -> c_int;

    // === Signal ===
    pub fn pl_signal_create(out: *mut PlSignal, length: c_int, sample_rate: c_int) -> c_int;
    pub fn pl_signal_destroy(s: *mut PlSignal);
    pub fn pl_signal_apply_lowpass(s: *mut PlSignal, cutoff: f32) -> c_int;
    pub fn pl_signal_apply_highpass(s: *mut PlSignal, cutoff: f32) -> c_int;
    pub fn pl_signal_generate_sine(s: *mut PlSignal, freq: f32, amplitude: f32) -> c_int;
    pub fn pl_signal_fft(inp: *const PlSignal, out_real: *mut f32, out_imag: *mut f32) -> c_int;
    pub fn pl_signal_bandpass(s: *mut PlSignal, low_cutoff: f32, high_cutoff: f32) -> c_int;
    pub fn pl_signal_moving_average(inp: *const PlSignal, out: *mut PlSignal, window_size: c_int) -> c_int;
    pub fn pl_signal_convolve(a: *const PlSignal, b: *const PlSignal, out: *mut PlSignal) -> c_int;

    // === Image ===
    pub fn pl_image_create(out: *mut PlImage, width: c_int, height: c_int) -> c_int;
    pub fn pl_image_destroy(img: *mut PlImage);
    pub fn pl_image_resize(inp: *const PlImage, out: *mut PlImage, new_w: c_int, new_h: c_int) -> c_int;
    pub fn pl_image_conv2d(inp: *const PlImage, kernel: *const PlMatrix, out: *mut PlImage) -> c_int;
    pub fn pl_image_apply_threshold(inp: *const PlImage, out: *mut PlImage, threshold: f32) -> c_int;
    pub fn pl_image_histogram_equalize(inp: *const PlImage, out: *mut PlImage) -> c_int;
    pub fn pl_image_flip(inp: *const PlImage, out: *mut PlImage, direction: c_int) -> c_int;
    pub fn pl_image_rotate(inp: *const PlImage, out: *mut PlImage, angle_deg: f32) -> c_int;
    pub fn pl_image_adjust_brightness(inp: *const PlImage, out: *mut PlImage, brightness: f32, contrast: f32) -> c_int;
}
