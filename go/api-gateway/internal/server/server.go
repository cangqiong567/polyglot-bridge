package server

import (
	"log"
	"net/http"
	"time"

	"github.com/polylink/api-gateway/internal/client"
	"github.com/polylink/api-gateway/internal/handler"
	"github.com/polylink/api-gateway/internal/middleware"
)

type Server struct {
	cc *client.ComputeClient
}

func New(cc *client.ComputeClient) *Server {
	return &Server{cc: cc}
}

func (s *Server) ListenAndServe(addr string) error {
	mux := handler.NewRouter(s.cc)

	// Wrap with middleware
	var h http.Handler = mux
	h = middleware.CORS(h)
	h = middleware.Logging(h)

	srv := &http.Server{
		Addr:         addr,
		Handler:      h,
		ReadTimeout:  10 * time.Second,
		WriteTimeout: 30 * time.Second,
		IdleTimeout:  60 * time.Second,
	}

	log.Printf("server configured with timeouts (read=%v, write=%v, idle=%v)",
		srv.ReadTimeout, srv.WriteTimeout, srv.IdleTimeout)

	return srv.ListenAndServe()
}
