import os
from concurrent import futures

import grpc

from .servicer import AiServicer
from .pb.ai.v1 import ai_service_pb2_grpc


def serve() -> None:
    port = os.environ.get("AI_SERVICE_PORT", "50052")
    server = grpc.server(futures.ThreadPoolExecutor(max_workers=10))
    ai_service_pb2_grpc.add_AiServiceServicer_to_server(AiServicer(), server)
    server.add_insecure_port(f"[::]:{port}")
    print(f"AI service listening on port {port}")
    server.start()
    server.wait_for_termination()
