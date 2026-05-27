package handler

import (
	"encoding/json"
	"net/http"

	pbai "github.com/polylink/api-gateway/internal/pb/polylink/ai/v1"
	pbcompute "github.com/polylink/api-gateway/internal/pb/polylink/compute/v1"
	"github.com/polylink/api-gateway/internal/client"
)

type AIHandler struct {
	client *client.ComputeClient
}

func (h *AIHandler) ClassifyImage(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image struct {
			Width  int32     `json:"width"`
			Height int32     `json:"height"`
			Pixels []float32 `json:"pixels"`
		} `json:"image"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pbai.ClassifyImageRequest{
		Image: &pbcompute.ImageData{
			Width: req.Image.Width, Height: req.Image.Height,
			Pixels: req.Image.Pixels,
		},
	}
	resp, err := h.client.AI.ClassifyImage(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *AIHandler) AnalyzeSignal(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Signal struct {
			Length     int32     `json:"length"`
			SampleRate int32     `json:"sample_rate"`
			Samples    []float32 `json:"samples"`
		} `json:"signal"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pbai.AnalyzeSignalRequest{
		Signal: &pbcompute.SignalData{
			Length: req.Signal.Length, SampleRate: req.Signal.SampleRate,
			Samples: req.Signal.Samples,
		},
	}
	resp, err := h.client.AI.AnalyzeSignal(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}
