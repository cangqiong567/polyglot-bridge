class StubClassifier:
    """Placeholder ML classifier returning dummy predictions."""

    def classify(self, image):
        # image has .width, .height, .pixels (list of floats)
        # In production: load a model, preprocess, run inference
        _ = image  # unused in stub
        return ["cat", "dog"], [0.85, 0.15]
