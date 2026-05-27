from .pb.ai.v1 import ai_service_pb2_grpc, ai_service_pb2
from .models.classifier import StubClassifier
from .models.signal_analyzer import StubSignalAnalyzer


class AiServicer(ai_service_pb2_grpc.AiServiceServicer):
    def __init__(self):
        self._classifier = StubClassifier()
        self._analyzer = StubSignalAnalyzer()

    def ClassifyImage(self, request, context):
        labels, confidences = self._classifier.classify(request.image)
        return ai_service_pb2.ClassifyImageResponse(
            labels=labels,
            confidences=confidences,
        )

    def AnalyzeSignal(self, request, context):
        result = self._analyzer.analyze(request.signal)
        return ai_service_pb2.AnalyzeSignalResponse(
            anomaly_detected=result["detected"],
            anomaly_score=result["score"],
            description=result["description"],
        )
