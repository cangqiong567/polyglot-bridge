package polylink.analytics.service;

import polylink.analytics.model.MatrixStats;
import polylink.analytics.model.SignalStats;
import java.util.Arrays;

/**
 * Statistical analysis service.
 * Demonstrates: Java Streams API, functional programming, clean separation.
 */
public class StatisticsService {

    /**
     * Analyze a flattened matrix (row-major float array).
     */
    public MatrixStats analyzeMatrix(float[] data, int rows, int cols) {
        if (data == null || data.length == 0)
            throw new IllegalArgumentException("Matrix data is empty");

        DoubleSummaryStatistics stats = Arrays.stream(data)
            .boxed()
            .collect(java.util.stream.Collectors.summarizingDouble(Double::valueOf));

        float[] sorted = data.clone();
        Arrays.sort(sorted);
        double median = sorted.length % 2 == 0
            ? (sorted[sorted.length / 2 - 1] + sorted[sorted.length / 2]) / 2.0
            : sorted[sorted.length / 2];

        double variance = Arrays.stream(data)
            .map(v -> (v - stats.getAverage()) * (v - stats.getAverage()))
            .average()
            .orElse(0);

        return new MatrixStats.Builder()
            .rows(rows)
            .cols(cols)
            .mean(stats.getAverage())
            .median(median)
            .stddev(Math.sqrt(variance))
            .min(stats.getMin())
            .max(stats.getMax())
            .determinant(0)  // placeholder — computed externally
            .trace(0)        // placeholder — computed externally
            .build();
    }

    /**
     * Analyze a signal sample array.
     */
    public SignalStats analyzeSignal(float[] samples, int sampleRate) {
        if (samples == null || samples.length == 0)
            throw new IllegalArgumentException("Signal data is empty");

        DoubleSummaryStatistics stats = Arrays.stream(samples)
            .boxed()
            .collect(java.util.stream.Collectors.summarizingDouble(Double::valueOf));

        double variance = Arrays.stream(samples)
            .map(v -> (v - stats.getAverage()) * (v - stats.getAverage()))
            .average()
            .orElse(0);

        // RMS (Root Mean Square)
        double rms = Math.sqrt(Arrays.stream(samples)
            .map(v -> v * v)
            .average()
            .orElse(0));

        // SNR estimate: 20 * log10(rms / noise_floor)
        // Using stddev as noise floor estimate
        double stddev = Math.sqrt(variance);
        double snr = stddev > 1e-10
            ? 20.0 * Math.log10(rms / stddev)
            : 100.0; // effectively infinite SNR

        return new SignalStats.Builder()
            .length(samples.length)
            .mean(stats.getAverage())
            .stddev(stddev)
            .min(stats.getMin())
            .max(stats.getMax())
            .rms(rms)
            .snrEstimate(snr)
            .build();
    }
}
