use crate::pb::ai::v1::ai_service_client::AiServiceClient;
use crate::pb::ai::v1::{ClassifyImageRequest, ClassifyImageResponse,
                        AnalyzeSignalRequest, AnalyzeSignalResponse};

pub struct AiClient {
    client: AiServiceClient<tonic::transport::Channel>,
}

impl AiClient {
    pub async fn new(addr: String) -> Result<Self, tonic::transport::Error> {
        let client = AiServiceClient::connect(addr).await?;
        Ok(AiClient { client })
    }

    pub async fn classify_image(
        &mut self,
        req: ClassifyImageRequest,
    ) -> Result<ClassifyImageResponse, tonic::Status> {
        self.client.classify_image(req).await.map(|r| r.into_inner())
    }

    pub async fn analyze_signal(
        &mut self,
        req: AnalyzeSignalRequest,
    ) -> Result<AnalyzeSignalResponse, tonic::Status> {
        self.client.analyze_signal(req).await.map(|r| r.into_inner())
    }
}
