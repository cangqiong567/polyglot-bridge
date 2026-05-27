package polylink.analytics.service;

import polylink.analytics.model.MatrixStats;
import polylink.analytics.model.SignalStats;

/**
 * Reporting service for formatted output.
 * Demonstrates: Java text blocks (Java 15+), string formatting.
 */
public class ReportingService {

    public String formatMatrixReport(MatrixStats stats) {
        return """
            ╔══════════════════════════════════╗
            ║     Matrix Analysis Report        ║
            ╚══════════════════════════════════╝
            Dimensions: %d x %d (%d elements)
            Mean:       %.6f
            Median:     %.6f
            Std Dev:    %.6f
            Min:        %.6f
            Max:        %.6f
            Determinant: %.6f
            Trace:       %.6f
            """.formatted(
                stats.rows(), stats.cols(), stats.rows() * stats.cols(),
                stats.mean(), stats.median(), stats.stddev(),
                stats.min(), stats.max(),
                stats.determinant(), stats.trace()
            );
    }

    public String formatSignalReport(SignalStats stats) {
        return """
            ╔══════════════════════════════════╗
            ║     Signal Analysis Report        ║
            ╚══════════════════════════════════╝
            Length:     %d samples
            Mean:       %.6f
            Std Dev:    %.6f
            Min:        %.6f
            Max:        %.6f
            RMS:        %.6f
            SNR:        %.2f dB
            """.formatted(
                stats.length(),
                stats.mean(), stats.stddev(),
                stats.min(), stats.max(),
                stats.rms(), stats.snrEstimate()
            );
    }
}
