package polylink.analytics.model;

/**
 * POJO for signal statistical analysis results.
 */
public class SignalStats {
    private final double mean;
    private final double stddev;
    private final double min;
    private final double max;
    private final double rms;
    private final double snrEstimate;
    private final int length;

    private SignalStats(Builder b) {
        this.mean = b.mean;
        this.stddev = b.stddev;
        this.min = b.min;
        this.max = b.max;
        this.rms = b.rms;
        this.snrEstimate = b.snrEstimate;
        this.length = b.length;
    }

    public double mean() { return mean; }
    public double stddev() { return stddev; }
    public double min() { return min; }
    public double max() { return max; }
    public double rms() { return rms; }
    public double snrEstimate() { return snrEstimate; }
    public int length() { return length; }

    @Override
    public String toString() {
        return String.format(
            "SignalStats{length=%d, mean=%.4f, stddev=%.4f, min=%.4f, max=%.4f, rms=%.4f, SNR=%.2f dB}",
            length, mean, stddev, min, max, rms, snrEstimate
        );
    }

    public static class Builder {
        private double mean;
        private double stddev;
        private double min;
        private double max;
        private double rms;
        private double snrEstimate;
        private int length;

        public Builder mean(double val) { this.mean = val; return this; }
        public Builder stddev(double val) { this.stddev = val; return this; }
        public Builder min(double val) { this.min = val; return this; }
        public Builder max(double val) { this.max = val; return this; }
        public Builder rms(double val) { this.rms = val; return this; }
        public Builder snrEstimate(double val) { this.snrEstimate = val; return this; }
        public Builder length(int val) { this.length = val; return this; }

        public SignalStats build() { return new SignalStats(this); }
    }
}
