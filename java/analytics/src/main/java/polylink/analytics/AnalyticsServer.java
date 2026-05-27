package polylink.analytics;

import io.grpc.Server;
import io.grpc.ServerBuilder;
import io.grpc.stub.StreamObserver;
import polylink.analytics.service.CorrelationService;
import polylink.analytics.service.ReportingService;
import polylink.analytics.service.StatisticsService;

// Protobuf-generated classes (from proto/polylink/analytics/v1/analytics.proto)
import polylink.analytics.v1.AnalyticsServiceGrpc;
import polylink.analytics.v1.MatrixAnalysis;
import polylink.analytics.v1.SignalAnalysis;
import polylink.analytics.v1.CorrelationRequest;
import polylink.analytics.v1.CorrelationResponse;

// Imported compute types
import polylink.compute.v1.MatrixData;
import polylink.compute.v1.SignalData;

import java.io.IOException;
import java.util.logging.Logger;

/**
 * gRPC server implementing the AnalyticsService.
 * Demonstrates: JVM gRPC integration, DI-style service composition.
 */
public class AnalyticsServer {
    private static final Logger LOG = Logger.getLogger(AnalyticsServer.class.getName());

    private final int port;
    private final Server server;
    private final StatisticsService statisticsService;
    private final CorrelationService correlationService;
    private final ReportingService reportingService;

    public AnalyticsServer(int port) {
        this.port = port;
        this.statisticsService = new StatisticsService();
        this.correlationService = new CorrelationService();
        this.reportingService = new ReportingService();

        this.server = ServerBuilder.forPort(port)
            .addService(new AnalyticsServiceImpl())
            .build();
    }

    public void start() throws IOException {
        server.start();
        LOG.info("AnalyticsServer started on port " + port);
        Runtime.getRuntime().addShutdownHook(new Thread(() -> {
            LOG.info("Shutting down AnalyticsServer...");
            AnalyticsServer.this.stop();
        }));
    }

    public void stop() {
        if (server != null) server.shutdown();
    }

    public void blockUntilShutdown() throws InterruptedException {
        if (server != null) server.awaitTermination();
    }

    public static void main(String[] args) throws Exception {
        int port = 50052; // default analytics service port
        if (args.length > 0) port = Integer.parseInt(args[0]);

        AnalyticsServer server = new AnalyticsServer(port);
        server.start();
        server.blockUntilShutdown();
    }

    /**
     * gRPC service implementation.
     * Converts between protobuf types and POJO model, delegates to analysis services.
     */
    private class AnalyticsServiceImpl extends AnalyticsServiceGrpc.AnalyticsServiceImplBase {

        @Override
        public void analyzeMatrix(MatrixData request,
                                   StreamObserver<MatrixAnalysis> responseObserver) {
            try {
                // Convert protobuf to primitive array
                float[] data = new float[request.getDataCount()];
                for (int i = 0; i < request.getDataCount(); i++) {
                    data[i] = request.getData(i);
                }

                // Run statistical analysis
                var stats = statisticsService.analyzeMatrix(data, request.getRows(), request.getCols());

                // Build protobuf response
                var response = MatrixAnalysis.newBuilder()
                    .setMean(stats.mean())
                    .setMedian(stats.median())
                    .setStddev(stats.stddev())
                    .setMin(stats.min())
                    .setMax(stats.max())
                    .setDeterminant(stats.determinant())
                    .setTrace(stats.trace())
                    .setRows(stats.rows())
                    .setCols(stats.cols())
                    .build();

                responseObserver.onNext(response);
                responseObserver.onCompleted();

                LOG.fine("analyzeMatrix: " + stats);
            } catch (Exception e) {
                LOG.severe("analyzeMatrix failed: " + e.getMessage());
                responseObserver.onError(
                    io.grpc.Status.INTERNAL
                        .withDescription(e.getMessage())
                        .asRuntimeException()
                );
            }
        }

        @Override
        public void analyzeSignal(SignalData request,
                                   StreamObserver<SignalAnalysis> responseObserver) {
            try {
                float[] samples = new float[request.getSamplesCount()];
                for (int i = 0; i < request.getSamplesCount(); i++) {
                    samples[i] = request.getSamples(i);
                }

                var stats = statisticsService.analyzeSignal(samples, request.getSampleRate());

                var response = SignalAnalysis.newBuilder()
                    .setMean(stats.mean())
                    .setStddev(stats.stddev())
                    .setMin(stats.min())
                    .setMax(stats.max())
                    .setRms(stats.rms())
                    .setSnrEstimate(stats.snrEstimate())
                    .setLength(stats.length())
                    .build();

                responseObserver.onNext(response);
                responseObserver.onCompleted();

                LOG.fine("analyzeSignal: " + stats);
            } catch (Exception e) {
                LOG.severe("analyzeSignal failed: " + e.getMessage());
                responseObserver.onError(
                    io.grpc.Status.INTERNAL
                        .withDescription(e.getMessage())
                        .asRuntimeException()
                );
            }
        }

        @Override
        public void pearsonCorrelation(CorrelationRequest request,
                                        StreamObserver<CorrelationResponse> responseObserver) {
            try {
                // Extract matrix data as arrays
                var matrixA = request.getA();
                var matrixB = request.getB();

                float[] dataA = new float[matrixA.getDataCount()];
                float[] dataB = new float[matrixB.getDataCount()];

                for (int i = 0; i < matrixA.getDataCount(); i++) dataA[i] = matrixA.getData(i);
                for (int i = 0; i < matrixB.getDataCount(); i++) dataB[i] = matrixB.getData(i);

                double r = correlationService.pearson(dataA, dataB);
                String interpretation = correlationService.interpret(r);

                var response = CorrelationResponse.newBuilder()
                    .setPearsonR(r)
                    .setInterpretation(interpretation)
                    .build();

                responseObserver.onNext(response);
                responseObserver.onCompleted();

                LOG.fine("pearsonCorrelation: r=" + r + " (" + interpretation + ")");
            } catch (Exception e) {
                LOG.severe("pearsonCorrelation failed: " + e.getMessage());
                responseObserver.onError(
                    io.grpc.Status.INTERNAL
                        .withDescription(e.getMessage())
                        .asRuntimeException()
                );
            }
        }
    }
}
