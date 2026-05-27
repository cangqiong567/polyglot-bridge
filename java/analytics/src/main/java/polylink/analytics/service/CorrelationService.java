package polylink.analytics.service;

/**
 * Correlation analysis service.
 * Demonstrates: mathematical computation with Java 8 streams.
 */
public class CorrelationService {

    /**
     * Compute Pearson correlation coefficient between two arrays.
     * @return r in [-1, 1] where 1 = perfect positive, -1 = perfect negative
     */
    public double pearson(float[] a, float[] b) {
        if (a.length != b.length || a.length == 0)
            throw new IllegalArgumentException("Arrays must have same non-zero length");

        int n = a.length;

        double sumA = 0, sumB = 0, sumAB = 0;
        double sumA2 = 0, sumB2 = 0;

        for (int i = 0; i < n; i++) {
            sumA  += a[i];
            sumB  += b[i];
            sumAB += a[i] * b[i];
            sumA2 += a[i] * a[i];
            sumB2 += b[i] * b[i];
        }

        double num = n * sumAB - sumA * sumB;
        double den = Math.sqrt((n * sumA2 - sumA * sumA) * (n * sumB2 - sumB * sumB));

        if (den == 0) return 0;

        double r = num / den;

        // Clamp to [-1, 1] to handle floating-point edge cases
        return Math.max(-1.0, Math.min(1.0, r));
    }

    /**
     * Interpret the correlation coefficient.
     */
    public String interpret(double r) {
        double abs = Math.abs(r);
        if (abs > 0.9)  return "Very strong " + (r > 0 ? "positive" : "negative") + " correlation";
        if (abs > 0.7)  return "Strong " + (r > 0 ? "positive" : "negative") + " correlation";
        if (abs > 0.5)  return "Moderate " + (r > 0 ? "positive" : "negative") + " correlation";
        if (abs > 0.3)  return "Weak " + (r > 0 ? "positive" : "negative") + " correlation";
        return "Very weak or no correlation";
    }
}
