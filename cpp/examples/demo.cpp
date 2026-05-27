/**
 * PolyLink C++ Demo
 *
 * Compares C-style usage with C++ RAII wrappers.
 * Build: see CMakeLists.txt
 */
#include <polylink/cpp/matrix.hpp>
#include <polylink/cpp/signal.hpp>
#include <polylink/cpp/image.hpp>
#include <compute/compute.h>
#include <iostream>
#include <iomanip>

using namespace polylink::cpp;

void demo_matrix() {
    std::cout << "\n=== C++ Matrix Demo ===\n\n";

    // --- C++ style: RAII + operator overloading ---
    Matrix<float> a(2, 3), b(3, 2);

    // Fill with values
    a(0, 0) = 1; a(0, 1) = 2; a(0, 2) = 3;
    a(1, 0) = 4; a(1, 1) = 5; a(1, 2) = 6;

    b(0, 0) = 7;  b(0, 1) = 8;
    b(1, 0) = 9;  b(1, 1) = 10;
    b(2, 0) = 11; b(2, 1) = 12;

    a.print("A (2x3)");
    b.print("B (3x2)");

    // Operator overloading: A * B
    auto c = a * b;
    c.print("C = A * B");

    // Chaining: transpose
    auto ct = c.transpose();
    ct.print("C^T");

    // Square matrix for trace, determinant, inverse
    Matrix<float> sq(3, 3);
    sq(0,0)=4; sq(0,1)=3; sq(0,2)=2;
    sq(1,0)=1; sq(1,1)=5; sq(1,2)=3;
    sq(2,0)=2; sq(2,1)=4; sq(2,2)=6;
    sq.print("S (3x3)");

    std::cout << "trace(S) = " << sq.trace() << "\n";
    std::cout << "det(S)   = " << sq.determinant() << "\n";

    auto inv = sq.inverse();
    inv.print("S^{-1}");

    // Verify: S * S^{-1} ≈ I
    auto check = sq * inv;
    check.print("S * S^{-1}");

    // Hadamard (element-wise)
    auto h = sq.hadamard(sq);
    h.print("S ∘ S (Hadamard)");

    // Copy semantics
    Matrix<float> copied = sq;
    copied(0, 0) = 999;
    std::cout << "Original[0,0]=" << sq(0,0)
              << " Copy[0,0]=" << copied(0,0)
              << " (deep copy)\n";
}

void demo_signal() {
    std::cout << "\n=== C++ Signal Demo ===\n\n";

    // Fluent API: generate → filter in one chain
    Signal s(1000, 44100);
    s.generateSine(440.0f, 1.0f);
    std::cout << "Generated sine wave: " << s.length()
              << " samples @ " << s.sample_rate() << " Hz\n";

    // Method chaining
    s.lowPass(500.0f);
    std::cout << "After low-pass filter (500 Hz cutoff)\n";

    // FFT
    auto spectrum = s.fft();
    std::cout << "FFT bins: " << spectrum.size() << "\n";
    std::cout << "DC component magnitude: "
              << std::abs(spectrum[0]) << "\n";
    std::cout << "Peak bin magnitude (first 10): ";
    for (int i = 0; i < 10; ++i)
        std::cout << std::abs(spectrum[i]) << " ";
    std::cout << "\n";

    // Bandpass
    Signal s2(1000, 44100);
    s2.generateSine(440.0f).bandpass(300.0f, 600.0f);
    std::cout << "Bandpass filtered (300-600 Hz)\n";

    // Convolution
    auto conv = s.convolve(s);
    std::cout << "Self-convolution length: " << conv.length() << "\n";

    // Vector interop
    auto vec = s.toVector();
    auto restored = Signal::fromVector(vec, 44100);
    std::cout << "Vector round-trip: "
              << (restored.length() == s.length() ? "OK" : "FAIL") << "\n";
}

void demo_image() {
    std::cout << "\n=== C++ Image Demo ===\n\n";

    // Builder pattern
    auto img = ImageBuilder()
        .size(4, 4)
        .fill(0.0f)
        .set(1, 1, 1.0f)
        .set(2, 2, 1.0f)
        .build();

    std::cout << "Created " << img.width() << "x" << img.height()
              << " image with builder pattern\n";

    // Operations return new images (immutable style)
    auto flipped = img.flip(0);  // horizontal flip
    auto rotated = img.rotate(90.0f);
    auto bright = img.adjustBrightness(0.3f, 1.2f);
    auto equalized = img.histogramEqualize();

    std::cout << "Flipped: " << flipped.width() << "x" << flipped.height() << "\n";
    std::cout << "Rotated: " << rotated.width() << "x" << rotated.height() << "\n";
    std::cout << "Brightness adjusted\n";
    std::cout << "Histogram equalized\n";

    // Threshold
    auto thresh = img.applyThreshold(0.5f);
    std::cout << "Threshold applied at 0.5\n";
}

extern "C" {
void c_style_demo() {
    std::cout << "\n=== C-Style (for comparison) ===\n\n";

    // C-style matrix multiply
    pl_matrix_t a, b, c;
    pl_matrix_create(&a, 2, 3);
    pl_matrix_create(&b, 3, 2);
    pl_matrix_create(&c, 0, 0);

    a.data[0]=1; a.data[1]=2; a.data[2]=3; a.data[3]=4; a.data[4]=5; a.data[5]=6;
    b.data[0]=7; b.data[1]=8; b.data[2]=9; b.data[3]=10; b.data[4]=11; b.data[5]=12;

    pl_matrix_mul(&a, &b, &c);
    std::cout << "C-style: A*B = ["
              << c.data[0] << " " << c.data[1] << "; "
              << c.data[2] << " " << c.data[3] << "]\n";

    pl_matrix_destroy(&a);
    pl_matrix_destroy(&b);
    pl_matrix_destroy(&c);
}
}

int main() {
    std::cout << std::fixed << std::setprecision(4);

    demo_matrix();
    demo_signal();
    demo_image();
    c_style_demo();

    std::cout << "\nAll demos completed successfully.\n";
    return 0;
}
