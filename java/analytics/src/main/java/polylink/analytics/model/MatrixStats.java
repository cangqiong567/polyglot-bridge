package polylink.analytics.model;

/**
 * POJO for matrix statistical analysis results.
 * Demonstrates: Java records pattern (immutable data), Builder pattern.
 */
public class MatrixStats {
    private final double mean;
    private final double median;
    private final double stddev;
    private final double min;
    private final double max;
    private final double determinant;
    private final double trace;
    private final int rows;
    private final int cols;

    private MatrixStats(Builder b) {
        this.mean = b.mean;
        this.median = b.median;
        this.stddev = b.stddev;
        this.min = b.min;
        this.max = b.max;
        this.determinant = b.determinant;
        this.trace = b.trace;
        this.rows = b.rows;
        this.cols = b.cols;
    }

    // Getters
    public double mean() { return mean; }
    public double median() { return median; }
    public double stddev() { return stddev; }
    public double min() { return min; }
    public double max() { return max; }
    public double determinant() { return determinant; }
    public double trace() { return trace; }
    public int rows() { return rows; }
    public int cols() { return cols; }

    @Override
    public String toString() {
        return String.format(
            "MatrixStats{rows=%d, cols=%d, mean=%.4f, median=%.4f, stddev=%.4f, min=%.4f, max=%.4f, det=%.4f, trace=%.4f}",
            rows, cols, mean, median, stddev, min, max, determinant, trace
        );
    }

    public static class Builder {
        private double mean;
        private double median;
        private double stddev;
        private double min;
        private double max;
        private double determinant;
        private double trace;
        private int rows;
        private int cols;

        public Builder mean(double val) { this.mean = val; return this; }
        public Builder median(double val) { this.median = val; return this; }
        public Builder stddev(double val) { this.stddev = val; return this; }
        public Builder min(double val) { this.min = val; return this; }
        public Builder max(double val) { this.max = val; return this; }
        public Builder determinant(double val) { this.determinant = val; return this; }
        public Builder trace(double val) { this.trace = val; return this; }
        public Builder rows(int val) { this.rows = val; return this; }
        public Builder cols(int val) { this.cols = val; return this; }

        public MatrixStats build() { return new MatrixStats(this); }
    }
}
