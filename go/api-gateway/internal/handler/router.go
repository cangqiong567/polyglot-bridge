package handler

import (
	"net/http"

	"github.com/polylink/api-gateway/internal/client"
)

func NewRouter(cc *client.ComputeClient) http.Handler {
	mux := http.NewServeMux()

	mh := &MatrixHandler{client: cc}
	mux.HandleFunc("POST /api/v1/matrix/create", mh.Create)
	mux.HandleFunc("POST /api/v1/matrix/multiply", mh.Multiply)
	mux.HandleFunc("POST /api/v1/matrix/add", mh.Add)
	mux.HandleFunc("POST /api/v1/matrix/subtract", mh.Subtract)
	mux.HandleFunc("POST /api/v1/matrix/transpose", mh.Transpose)
	mux.HandleFunc("POST /api/v1/matrix/fill", mh.Fill)
	mux.HandleFunc("POST /api/v1/matrix/trace", mh.Trace)
	mux.HandleFunc("POST /api/v1/matrix/determinant", mh.Determinant)
	mux.HandleFunc("POST /api/v1/matrix/inverse", mh.Inverse)
	mux.HandleFunc("POST /api/v1/matrix/hadamard", mh.Hadamard)

	sh := &SignalHandler{client: cc}
	mux.HandleFunc("POST /api/v1/signal/create", sh.Create)
	mux.HandleFunc("POST /api/v1/signal/lowpass", sh.LowPass)
	mux.HandleFunc("POST /api/v1/signal/highpass", sh.HighPass)
	mux.HandleFunc("POST /api/v1/signal/generate-sine", sh.GenerateSine)
	mux.HandleFunc("POST /api/v1/signal/fft", sh.Fft)
	mux.HandleFunc("POST /api/v1/signal/bandpass", sh.Bandpass)
	mux.HandleFunc("POST /api/v1/signal/moving-average", sh.MovingAverage)
	mux.HandleFunc("POST /api/v1/signal/convolve", sh.Convolve)

	ih := &ImageHandler{client: cc}
	mux.HandleFunc("POST /api/v1/image/create", ih.Create)
	mux.HandleFunc("POST /api/v1/image/resize", ih.Resize)
	mux.HandleFunc("POST /api/v1/image/conv2d", ih.Conv2D)
	mux.HandleFunc("POST /api/v1/image/threshold", ih.Threshold)
	mux.HandleFunc("POST /api/v1/image/histogram-equalize", ih.HistogramEqualize)
	mux.HandleFunc("POST /api/v1/image/flip", ih.Flip)
	mux.HandleFunc("POST /api/v1/image/rotate", ih.Rotate)
	mux.HandleFunc("POST /api/v1/image/adjust-brightness", ih.AdjustBrightness)

	ah := &AIHandler{client: cc}
	mux.HandleFunc("POST /api/v1/ai/classify-image", ah.ClassifyImage)
	mux.HandleFunc("POST /api/v1/ai/analyze-signal", ah.AnalyzeSignal)

	return mux
}
