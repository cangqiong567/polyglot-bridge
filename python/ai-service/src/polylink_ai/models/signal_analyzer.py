import math


class StubSignalAnalyzer:
    """Placeholder signal analyzer returning dummy results."""

    def analyze(self, signal):
        # signal has .length, .sample_rate, .samples (list of floats)
        # Dummy: detect anomaly based on max amplitude
        max_amp = max(abs(s) for s in signal.samples)
        detected = max_amp > 0.95
        return {
            "detected": detected,
            "score": max_amp,
            "description": "Anomaly detected: amplitude exceeds threshold"
                          if detected else "Signal normal",
        }
