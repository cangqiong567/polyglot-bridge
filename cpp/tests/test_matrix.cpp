#include <polylink/cpp/matrix.hpp>
#include <polylink/cpp/signal.hpp>
#include <polylink/cpp/image.hpp>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace polylink::cpp;

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name, expr) do { \
    if (!(expr)) { \
        std::cerr << "FAIL: " << name << "\n"; \
        ++tests_failed; \
    } else { \
        std::cout << "PASS: " << name << "\n"; \
        ++tests_passed; \
    } \
} while(0)

void test_matrix_basics() {
    Matrix<float> m(3, 4);
    TEST("create 3x4", m.rows() == 3 && m.cols() == 4);
    TEST("size 12", m.size() == 12);

    m(1, 2) = 3.14f;
    TEST("element access", std::abs(m(1, 2) - 3.14f) < 1e-6f);

    m.fill(0.0f);
    TEST("fill zero", std::abs(m(1, 2)) < 1e-6f);
}

void test_matrix_arithmetic() {
    Matrix<float> a(2, 2), b(2, 2);
    a(0,0)=1; a(0,1)=2; a(1,0)=3; a(1,1)=4;
    b(0,0)=5; b(0,1)=6; b(1,0)=7; b(1,1)=8;

    auto sum = a + b;
    TEST("add", sum(0,0) == 6 && sum(1,1) == 12);

    auto diff = a - b;
    TEST("sub", diff(0,0) == -4 && diff(1,1) == -4);

    auto prod = a * b;
    TEST("mul", prod(0,0) == 19 && prod(1,1) == 37);

    auto t = a.transpose();
    TEST("transpose", t(0,1) == 3 && t(1,0) == 2);
}

void test_matrix_scalars() {
    Matrix<float> m(3, 3);
    m(0,0)=1; m(0,1)=2; m(0,2)=3;
    m(1,0)=4; m(1,1)=5; m(1,2)=6;
    m(2,0)=7; m(2,1)=8; m(2,2)=10; // det ≠ 0

    auto t = m.trace();
    TEST("trace", std::abs(t - 16.0f) < 1e-4f);

    auto d = m.determinant();
    TEST("det non-zero", std::abs(d) > 1e-6f);

    auto inv = m.inverse();
    auto check = m * inv;
    TEST("inverse: (0,0)≈1", std::abs(check(0,0) - 1.0f) < 1e-4f);
    TEST("inverse: (0,1)≈0", std::abs(check(0,1)) < 1e-4f);
    TEST("inverse: (1,0)≈0", std::abs(check(1,0)) < 1e-4f);
    TEST("inverse: (1,1)≈1", std::abs(check(1,1) - 1.0f) < 1e-4f);

    auto h = m.hadamard(m);
    TEST("hadamard: (0,0)==1", std::abs(h(0,0) - 1.0f) < 1e-4f);
    TEST("hadamard: (1,1)==25", std::abs(h(1,1) - 25.0f) < 1e-4f);
}

void test_matrix_copy_move() {
    Matrix<float> a(2, 2);
    a(0,0) = 42;

    Matrix<float> b = a; // copy
    TEST("copy", b(0,0) == 42);
    b(0,0) = 99;
    TEST("copy deep", a(0,0) == 42);

    Matrix<float> c = std::move(a);
    TEST("move", c(0,0) == 42);
}

void test_signal() {
    Signal s(100, 1000);
    TEST("signal create", s.length() == 100 && s.sample_rate() == 1000);

    s.generateSine(50.0f, 1.0f);
    TEST("sine generated", std::abs(s[0]) < 2.0f);

    auto vec = s.toVector();
    TEST("toVector", vec.size() == 100);

    auto restored = Signal::fromVector(vec, 1000);
    TEST("fromVector", restored.length() == 100);

    auto fft_result = s.fft();
    TEST("fft", fft_result.size() == 100);
}

void test_image() {
    auto img = ImageBuilder()
        .size(4, 4)
        .fill(0.0f)
        .set(1, 1, 0.5f)
        .build();

    TEST("image create", img.width() == 4 && img.height() == 4);
    TEST("image pixel", std::abs(img.at(1, 1) - 0.5f) < 1e-6f);

    auto flipped = img.flip(0);
    TEST("flip", flipped.width() == 4 && flipped.height() == 4);

    auto rotated = img.rotate(90.0f);
    TEST("rotate", rotated.width() == 4 && rotated.height() == 4);
}

int main() {
    test_matrix_basics();
    test_matrix_arithmetic();
    test_matrix_scalars();
    test_matrix_copy_move();
    test_signal();
    test_image();

    std::cout << "\n" << tests_passed << " passed, "
              << tests_failed << " failed\n";
    return tests_failed > 0 ? 1 : 0;
}
