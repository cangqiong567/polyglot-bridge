package main

import (
	"log"
	"os"

	"github.com/polylink/api-gateway/internal/client"
	"github.com/polylink/api-gateway/internal/server"
)

func main() {
	coreAddr := os.Getenv("CORE_RUNTIME_ADDR")
	if coreAddr == "" {
		coreAddr = "[::1]:50051"
	}

	cc, err := client.NewComputeClient(coreAddr)
	if err != nil {
		log.Fatalf("failed to connect to core-runtime: %v", err)
	}
	defer cc.Close()

	addr := os.Getenv("API_GATEWAY_ADDR")
	if addr == "" {
		addr = ":8080"
	}

	srv := server.New(cc)
	log.Printf("api-gateway listening on %s", addr)
	if err := srv.ListenAndServe(addr); err != nil {
		log.Fatalf("server error: %v", err)
	}
}
