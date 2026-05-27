package handler

import (
	"encoding/json"
	"net/http"

	pb "github.com/polylink/api-gateway/internal/pb/polylink/compute/v1"
	"github.com/polylink/api-gateway/internal/client"
)

type MatrixHandler struct {
	client *client.ComputeClient
}

type createMatrixReq struct {
	Rows      int32    `json:"rows"`
	Cols      int32    `json:"cols"`
	FillValue *float32 `json:"fill_value,omitempty"`
}

func (h *MatrixHandler) Create(w http.ResponseWriter, r *http.Request) {
	var req createMatrixReq
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.CreateMatrixRequest{Rows: req.Rows, Cols: req.Cols, FillValue: req.FillValue}
	resp, err := h.client.Matrix.Create(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

type matrixDataJSON struct {
	Rows int32     `json:"rows"`
	Cols int32     `json:"cols"`
	Data []float32 `json:"data"`
}

func (h *MatrixHandler) Multiply(w http.ResponseWriter, r *http.Request) {
	var req struct {
		A matrixDataJSON `json:"a"`
		B matrixDataJSON `json:"b"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixMultiplyRequest{
		A: toProtoMatrix(&req.A),
		B: toProtoMatrix(&req.B),
	}
	resp, err := h.client.Matrix.Multiply(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Add(w http.ResponseWriter, r *http.Request) {
	var req struct {
		A matrixDataJSON `json:"a"`
		B matrixDataJSON `json:"b"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixBinaryOpRequest{
		A: toProtoMatrix(&req.A),
		B: toProtoMatrix(&req.B),
	}
	resp, err := h.client.Matrix.Add(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Subtract(w http.ResponseWriter, r *http.Request) {
	var req struct {
		A matrixDataJSON `json:"a"`
		B matrixDataJSON `json:"b"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixBinaryOpRequest{
		A: toProtoMatrix(&req.A),
		B: toProtoMatrix(&req.B),
	}
	resp, err := h.client.Matrix.Subtract(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Transpose(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Input matrixDataJSON `json:"input"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixTransposeRequest{Input: toProtoMatrix(&req.Input)}
	resp, err := h.client.Matrix.Transpose(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Fill(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Matrix matrixDataJSON `json:"matrix"`
		Value  float32        `json:"value"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.FillMatrixRequest{Matrix: toProtoMatrix(&req.Matrix), Value: req.Value}
	resp, err := h.client.Matrix.Fill(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Trace(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Matrix matrixDataJSON `json:"matrix"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixTraceRequest{Matrix: toProtoMatrix(&req.Matrix)}
	resp, err := h.client.Matrix.Trace(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Determinant(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Matrix matrixDataJSON `json:"matrix"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixDeterminantRequest{Matrix: toProtoMatrix(&req.Matrix)}
	resp, err := h.client.Matrix.Determinant(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Inverse(w http.ResponseWriter, r *http.Request) {
	var req struct {
		Input matrixDataJSON `json:"input"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.MatrixInverseRequest{Input: toProtoMatrix(&req.Input)}
	resp, err := h.client.Matrix.Inverse(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func (h *MatrixHandler) Hadamard(w http.ResponseWriter, r *http.Request) {
	var req struct {
		A matrixDataJSON `json:"a"`
		B matrixDataJSON `json:"b"`
	}
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, err.Error(), http.StatusBadRequest)
		return
	}
	pbReq := &pb.HadamardRequest{
		A: toProtoMatrix(&req.A),
		B: toProtoMatrix(&req.B),
	}
	resp, err := h.client.Matrix.Hadamard(r.Context(), pbReq)
	if err != nil {
		http.Error(w, err.Error(), http.StatusInternalServerError)
		return
	}
	json.NewEncoder(w).Encode(resp)
}

func toProtoMatrix(j *matrixDataJSON) *pb.MatrixData {
	return &pb.MatrixData{
		Rows: j.Rows,
		Cols: j.Cols,
		Data: j.Data,
	}
}
