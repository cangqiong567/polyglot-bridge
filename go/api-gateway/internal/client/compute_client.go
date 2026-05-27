package client

import (
	pbcompute "github.com/polylink/api-gateway/internal/pb/polylink/compute/v1"
	pbai "github.com/polylink/api-gateway/internal/pb/polylink/ai/v1"
	"google.golang.org/grpc"
	"google.golang.org/grpc/credentials/insecure"
)

type ComputeClient struct {
	Matrix pbcompute.MatrixServiceClient
	Signal pbcompute.SignalServiceClient
	Image  pbcompute.ImageServiceClient
	AI     pbai.AIServiceClient
	conn   *grpc.ClientConn
}

func NewComputeClient(addr string) (*ComputeClient, error) {
	conn, err := grpc.NewClient(addr,
		grpc.WithTransportCredentials(insecure.NewCredentials()))
	if err != nil {
		return nil, err
	}
	return &ComputeClient{
		Matrix: pbcompute.NewMatrixServiceClient(conn),
		Signal: pbcompute.NewSignalServiceClient(conn),
		Image:  pbcompute.NewImageServiceClient(conn),
		AI:     pbai.NewAIServiceClient(conn),
		conn:   conn,
	}, nil
}

func (c *ComputeClient) Close() error {
	return c.conn.Close()
}
