#ifndef POLYLINK_CPP_SIGNAL_HPP
#define POLYLINK_CPP_SIGNAL_HPP

#include <compute/compute.h>
#include <memory>
#include <stdexcept>
#include <vector>
#include <complex>

namespace polylink::cpp {

/**
 * RAII wrapper around pl_signal_t with method chaining.
 *
 * Demonstrates: RAII, fluent interface (method chaining),
 *               C++ standard library interop.
 */
class Signal {
    pl_signal_t sig_{nullptr, 0, 0};

    void release() noexcept {
        if (sig_.samples) {
            pl_signal_destroy(&sig_);
            sig_ = {nullptr, 0, 0};
        }
    }

public:
    Signal() = default;

    Signal(int length, int sample_rate = 44100) {
        pl_signal_t tmp{nullptr, 0, 0};
        auto err = pl_signal_create(&tmp, length, sample_rate);
        if (err != PL_OK)
            throw std::runtime_error("Signal::create failed");
        sig_ = tmp;
    }

    ~Signal() { release(); }

    // Move
    Signal(Signal&& other) noexcept : sig_(other.sig_) {
        other.sig_ = {nullptr, 0, 0};
    }
    Signal& operator=(Signal&& other) noexcept {
        if (this != &other) {
            release();
            sig_ = other.sig_;
            other.sig_ = {nullptr, 0, 0};
        }
        return *this;
    }

    // Copy (deep)
    Signal(const Signal& other) : Signal(other.length(), other.sample_rate()) {
        std::copy(other.sig_.samples, other.sig_.samples + other.length(),
                  sig_.samples);
    }
    Signal& operator=(const Signal& other) {
        if (this != &other) {
            Signal tmp(other);
            *this = std::move(tmp);
        }
        return *this;
    }

    // Access
    int length() const noexcept { return sig_.length; }
    int sample_rate() const noexcept { return sig_.sample_rate; }
    float* data() noexcept { return sig_.samples; }
    const float* data() const noexcept { return sig_.samples; }

    float& operator[](int i) { return sig_.samples[i]; }
    const float& operator[](int i) const { return sig_.samples[i]; }

    // --- Fluent API (returns *this for chaining) ---

    Signal& generateSine(float freq, float amplitude = 1.0f) {
        auto err = pl_signal_generate_sine(&sig_, freq, amplitude);
        if (err != PL_OK)
            throw std::runtime_error("Signal::generateSine failed");
        return *this;
    }

    Signal& lowPass(float cutoff) {
        auto err = pl_signal_apply_lowpass(&sig_, cutoff);
        if (err != PL_OK)
            throw std::runtime_error("Signal::lowPass failed");
        return *this;
    }

    Signal& highPass(float cutoff) {
        auto err = pl_signal_apply_highpass(&sig_, cutoff);
        if (err != PL_OK)
            throw std::runtime_error("Signal::highPass failed");
        return *this;
    }

    Signal& bandpass(float low, float high) {
        auto err = pl_signal_bandpass(&sig_, low, high);
        if (err != PL_OK)
            throw std::runtime_error("Signal::bandpass failed");
        return *this;
    }

    Signal& movingAverage(int window_size) {
        Signal out(length(), sample_rate());
        auto err = pl_signal_moving_average(&sig_, &out.sig_, window_size);
        if (err != PL_OK)
            throw std::runtime_error("Signal::movingAverage failed");
        *this = std::move(out);
        return *this;
    }

    // Returns new signal (convolution)
    Signal convolve(const Signal& b) const {
        Signal out(length() + b.length() - 1, sample_rate());
        auto err = pl_signal_convolve(&sig_, &b.sig_, &out.sig_);
        if (err != PL_OK)
            throw std::runtime_error("Signal::convolve failed");
        return out;
    }

    // FFT: returns vector of complex numbers
    std::vector<std::complex<float>> fft() const {
        auto n = static_cast<size_t>(length());
        std::vector<float> real(n), imag(n);
        auto err = pl_signal_fft(&sig_, real.data(), imag.data());
        if (err != PL_OK)
            throw std::runtime_error("Signal::fft failed");

        std::vector<std::complex<float>> result(n);
        for (size_t i = 0; i < n; ++i)
            result[i] = {real[i], imag[i]};
        return result;
    }

    // To/from vector
    std::vector<float> toVector() const {
        return {sig_.samples, sig_.samples + length()};
    }

    static Signal fromVector(const std::vector<float>& v, int sample_rate = 44100) {
        Signal s(static_cast<int>(v.size()), sample_rate);
        std::copy(v.begin(), v.end(), s.sig_.samples);
        return s;
    }
};

} // namespace polylink::cpp

#endif // POLYLINK_CPP_SIGNAL_HPP
