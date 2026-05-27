mod ffi;
mod pb;
mod server;

use pb::compute::v1::{
    matrix_service_server::MatrixServiceServer,
    signal_service_server::SignalServiceServer,
    image_service_server::ImageServiceServer,
};
use server::{
    matrix_service::MyMatrixService,
    signal_service::MySignalService,
    image_service::MyImageService,
    ai_client::AiClient,
};
use tonic::transport::Server;

#[tokio::main]
async fn main() -> Result<(), Box<dyn std::error::Error>> {
    let addr = std::env::var("CORE_RUNTIME_ADDR")
        .unwrap_or_else(|_| "[::1]:50051".to_string());
    let ai_addr = std::env::var("AI_SERVICE_ADDR")
        .unwrap_or_else(|_| "[::1]:50052".to_string());

    // Attempt to connect to AI service (non-fatal if unavailable)
    match AiClient::new(ai_addr).await {
        Ok(_client) => println!("Connected to AI service"),
        Err(_) => eprintln!("Warning: AI service not available (AI operations will fail)"),
    }

    println!("Core runtime listening on {}", addr);

    Server::builder()
        .add_service(MatrixServiceServer::new(MyMatrixService::default()))
        .add_service(SignalServiceServer::new(MySignalService::default()))
        .add_service(ImageServiceServer::new(MyImageService::default()))
        .serve(addr.parse()?)
        .await?;

    Ok(())
}
