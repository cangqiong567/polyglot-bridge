package handler

import (
	"encoding/json"
	"net/http"

	pb "github.com/polylink/api-gateway/internal/pb/polylink/compute/v1"
	"github.com/polylink/api-gateway/internal/client"
)

type ImageHandler struct {
	client *client.ComputeClient
}

type imageDataJSON struct {
	Width  int32     `json:"width"`
	Height int32     `json:"height"`
	Pixels []float32 `json:"pixels"`
}

func (h *ImageHandler) Create(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Width  int32 `json:"width"`
		Height int32 `json:"height"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.CreateImageRequest{Width: req.Width, Height: req.Height}
	resp, err := h.client.Image.Create(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) Resize(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image    imageDataJSON `json:"image"`
		NewWidth int32         `json:"new_width"`
		NewHeigt int32         `json:"new_height"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.ResizeRequest{
		Image:     toProtoImage(&req.Image),
		NewWidth:  req.NewWidth,
		NewHeight: req.NewHeigt,
	}
	resp, err := h.client.Image.Resize(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) Conv2D(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image      imageDataJSON `json:"image"`
		Kernel     []float32     `json:"kernel"`
		KernelRows int32         `json:"kernel_rows"`
		KernelCols int32         `json:"kernel_cols"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.Conv2DRequest{
		Image:      toProtoImage(&req.Image),
		Kernel:     req.Kernel,
		KernelRows: req.KernelRows,
		KernelCols: req.KernelCols,
	}
	resp, err := h.client.Image.Conv2D(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) Threshold(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image     imageDataJSON `json:"image"`
		Threshold float32       `json:"threshold"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.ThresholdRequest{
		Image:     toProtoImage(&req.Image),
		Threshold: req.Threshold,
	}
	resp, err := h.client.Image.ApplyThreshold(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) HistogramEqualize(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image imageDataJSON `json:"image"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.HistogramEqualizeRequest{Image: toProtoImage(&req.Image)}
	resp, err := h.client.Image.HistogramEqualize(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) Flip(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image     imageDataJSON `json:"image"`
		Direction int32         `json:"direction"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.FlipRequest{
		Image:     toProtoImage(&req.Image),
		Direction: req.Direction,
	}
	resp, err := h.client.Image.Flip(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) Rotate(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image    imageDataJSON `json:"image"`
		AngleDeg float32       `json:"angle_deg"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.RotateRequest{
		Image:    toProtoImage(&req.Image),
		AngleDeg: req.AngleDeg,
	}
	resp, err := h.client.Image.Rotate(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *ImageHandler) AdjustBrightness(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Image      imageDataJSON `json:"image"`
		Brightness float32       `json:"brightness"`
		Contrast   float32       `json:"contrast"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.AdjustBrightnessRequest{
		Image:      toProtoImage(&req.Image),
		Brightness: req.Brightness,
		Contrast:   req.Contrast,
	}
	resp, err := h.client.Image.AdjustBrightness(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func toProtoImage(j *imageDataJSON) *pb.ImageData {
	return &pb.ImageData{
		Width: j.Width, Height: j.Height,
		Pixels: j.Pixels,
	}
}
