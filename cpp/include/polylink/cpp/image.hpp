#ifndef POLYLINK_CPP_IMAGE_HPP
#define POLYLINK_CPP_IMAGE_HPP

#include <compute/compute.h>
#include <memory>
#include <stdexcept>
#include <cstring>

namespace polylink::cpp {

/**
 * Builder-style RAII wrapper around pl_image_t.
 *
 * Demonstrates: builder pattern, fluent API, RAII.
 */
class Image {
    pl_image_t img_{nullptr, 0, 0};

    void release() noexcept {
        if (img_.pixels) {
            pl_image_destroy(&img_);
            img_ = {nullptr, 0, 0};
        }
    }

    friend class ImageBuilder;

    explicit Image(pl_image_t img) noexcept : img_(img) {}

public:
    Image() = default;

    Image(int width, int height) {
        pl_image_t tmp{nullptr, 0, 0};
        auto err = pl_image_create(&tmp, width, height);
        if (err != PL_OK)
            throw std::runtime_error("Image::create failed");
        img_ = tmp;
    }

    ~Image() { release(); }

    // Move
    Image(Image&& other) noexcept : img_(other.img_) {
        other.img_ = {nullptr, 0, 0};
    }
    Image& operator=(Image&& other) noexcept {
        if (this != &other) {
            release();
            img_ = other.img_;
            other.img_ = {nullptr, 0, 0};
        }
        return *this;
    }

    // Copy (deep)
    Image(const Image& other) : Image(other.width(), other.height()) {
        std::memcpy(img_.pixels, other.img_.pixels,
                    width() * height() * sizeof(float));
    }
    Image& operator=(const Image& other) {
        if (this != &other) {
            Image tmp(other);
            *this = std::move(tmp);
        }
        return *this;
    }

    // Access
    int width() const noexcept { return img_.width; }
    int height() const noexcept { return img_.height; }
    float* pixels() noexcept { return img_.pixels; }
    const float* pixels() const noexcept { return img_.pixels; }

    float& at(int x, int y) { return img_.pixels[y * width() + x]; }
    const float& at(int x, int y) const { return img_.pixels[y * width() + x]; }

    // --- Operations (return new Image) ---

    Image resize(int new_w, int new_h) const {
        Image out(new_w, new_h);
        auto err = pl_image_resize(&img_, &out.img_, new_w, new_h);
        if (err != PL_OK)
            throw std::runtime_error("Image::resize failed");
        return out;
    }

    // conv2d with raw kernel array (avoids dependency on Matrix's internal layout)
    Image conv2d(const float* kernel_data, int k_rows, int k_cols) const {
        pl_matrix_t kernel{nullptr, k_rows, k_cols};
        // The C API expects kernel to have been allocated — but since conv2d
        // is read-only on the kernel, we can cast away const on the data pointer.
        kernel.data = const_cast<float*>(kernel_data);
        Image out(width(), height());
        auto err = pl_image_conv2d(&img_, &kernel, &out.img_);
        kernel.data = nullptr; // prevent accidental use
        if (err != PL_OK)
            throw std::runtime_error("Image::conv2d failed");
        return out;
    }

    Image applyThreshold(float threshold) const {
        Image out(width(), height());
        auto err = pl_image_apply_threshold(&img_, &out.img_, threshold);
        if (err != PL_OK)
            throw std::runtime_error("Image::applyThreshold failed");
        return out;
    }

    Image histogramEqualize() const {
        Image out(width(), height());
        auto err = pl_image_histogram_equalize(&img_, &out.img_);
        if (err != PL_OK)
            throw std::runtime_error("Image::histogramEqualize failed");
        return out;
    }

    Image flip(int direction) const {
        Image out(width(), height());
        auto err = pl_image_flip(&img_, &out.img_, direction);
        if (err != PL_OK)
            throw std::runtime_error("Image::flip failed");
        return out;
    }

    Image rotate(float angle_deg) const {
        Image out(width(), height());
        auto err = pl_image_rotate(&img_, &out.img_, angle_deg);
        if (err != PL_OK)
            throw std::runtime_error("Image::rotate failed");
        return out;
    }

    Image adjustBrightness(float brightness, float contrast) const {
        Image out(width(), height());
        auto err = pl_image_adjust_brightness(&img_, &out.img_, brightness, contrast);
        if (err != PL_OK)
            throw std::runtime_error("Image::adjustBrightness failed");
        return out;
    }
};

/**
 * Builder for creating images with initial pixel data.
 */
class ImageBuilder {
    int w_ = 0, h_ = 0;
    std::unique_ptr<float[]> pixels_;

public:
    ImageBuilder& size(int w, int h) {
        w_ = w; h_ = h;
        pixels_ = std::make_unique<float[]>(w * h);
        return *this;
    }

    ImageBuilder& fill(float val) {
        if (!pixels_) throw std::logic_error("call size() first");
        std::fill(pixels_.get(), pixels_.get() + w_ * h_, val);
        return *this;
    }

    ImageBuilder& set(int x, int y, float val) {
        if (!pixels_) throw std::logic_error("call size() first");
        pixels_[y * w_ + x] = val;
        return *this;
    }

    Image build() {
        if (!pixels_) throw std::logic_error("call size() first");
        pl_image_t raw{nullptr, 0, 0};
        auto err = pl_image_create(&raw, w_, h_);
        if (err != PL_OK)
            throw std::runtime_error("ImageBuilder::build failed");
        std::copy(pixels_.get(), pixels_.get() + w_ * h_, raw.pixels);
        return Image(raw);
    }
};

} // namespace polylink::cpp

#endif // POLYLINK_CPP_IMAGE_HPP
