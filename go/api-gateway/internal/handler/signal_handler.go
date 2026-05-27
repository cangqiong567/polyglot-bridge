package handler

import (
	"encoding/json"
	"net/http"

	pb "github.com/polylink/api-gateway/internal/pb/polylink/compute/v1"
	"github.com/polylink/api-gateway/internal/client"
)

type SignalHandler struct {
	client *client.ComputeClient
}

type signalDataJSON struct {
	Length     int32     `json:"length"`
	SampleRate int32     `json:"sample_rate"`
	Samples    []float32 `json:"samples"`
}

func (h *SignalHandler) Create(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Length     int32 `json:"length"`
		SampleRate int32 `json:"sample_rate"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.CreateSignalRequest{Length: req.Length, SampleRate: req.SampleRate}
	resp, err := h.client.Signal.Create(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) LowPass(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Signal signalDataJSON `json:"signal"`
		Cutoff float32        `json:"cutoff"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.LowPassRequest{
		Signal: toProtoSignal(&req.Signal),
		Cutoff: req.Cutoff,
	}
	resp, err := h.client.Signal.LowPass(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) HighPass(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Signal signalDataJSON `json:"signal"`
		Cutoff float32        `json:"cutoff"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.HighPassRequest{
		Signal: toProtoSignal(&req.Signal),
		Cutoff: req.Cutoff,
	}
	resp, err := h.client.Signal.HighPass(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) GenerateSine(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Length     int32   `json:"length"`
		SampleRate int32   `json:"sample_rate"`
		Frequency  float32 `json:"frequency"`
		Amplitude  float32 `json:"amplitude"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.GenerateSineRequest{
		Length: req.Length, SampleRate: req.SampleRate,
		Frequency: req.Frequency, Amplitude: req.Amplitude,
	}
	resp, err := h.client.Signal.GenerateSine(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) Fft(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Signal signalDataJSON `json:"signal"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.FftRequest{Signal: toProtoSignal(&req.Signal)}
	resp, err := h.client.Signal.Fft(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) Bandpass(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Signal      signalDataJSON `json:"signal"`
		LowCutoff   float32        `json:"low_cutoff"`
		HighCutoff  float32        `json:"high_cutoff"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.BandpassRequest{
		Signal: toProtoSignal(&req.Signal),
		LowCutoff: req.LowCutoff,
		HighCutoff: req.HighCutoff,
	}
	resp, err := h.client.Signal.Bandpass(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) MovingAverage(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Signal     signalDataJSON `json:"signal"`
		WindowSize int32          `json:"window_size"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MovingAverageRequest{
		Signal: toProtoSignal(&req.Signal),
		WindowSize: req.WindowSize,
	}
	resp, err := h.client.Signal.MovingAverage(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *SignalHandler) Convolve(w http.ResponseWriter, r *http.Request) {
	var req struct {
		A signalDataJSON `json:"a"`
		B signalDataJSON `json:"b"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.ConvolveRequest{
		A: toProtoSignal(&req.A),
		B: toProtoSignal(&req.B),
	}
	resp, err := h.client.Signal.Convolve(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func toProtoSignal(j *signalDataJSON) *pb.SignalData {
	return &pb.SignalData{
		Length: j.Length, SampleRate: j.SampleRate,
		Samples: j.Samples,
	}
}
