use tonic::{Request, Response, Status};

use crate::ffi::{Image, Matrix};
use crate::pb::compute::v1::image_service_server::ImageService;
use crate::pb::compute::v1::{
    ImageData, CreateImageRequest, ResizeRequest, Conv2DRequest, ThresholdRequest,
    FlipRequest, RotateRequest, AdjustBrightnessRequest,
};

#[derive(Default)]
pub struct MyImageService;

#[tonic::async_trait]
impl ImageService for MyImageService {
    async fn create(&self, req: Request<CreateImageRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = Image::create(inner.width, inner.height)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(img.into()))
    }

    async fn resize(&self, req: Request<ResizeRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = image_from_proto(inner.image.ok_or_else(|| Status::invalid_argument("missing image"))?)?;
        let result = img.resize(inner.new_width, inner.new_height)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn conv2d(&self, req: Request<Conv2DRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = image_from_proto(inner.image.ok_or_else(|| Status::invalid_argument("missing image"))?)?;

        let mut kernel = Matrix::create(inner.kernel_rows, inner.kernel_cols)
            .map_err(|e| e.to_grpc_status())?;
        let buf = kernel.data_mut();
        let src = inner.kernel;
        if src.len() != buf.len() {
            return Err(Status::invalid_argument("kernel data length does not match kernel_rows*kernel_cols"));
        }
        buf.copy_from_slice(&src);

        let result = img.conv2d(&kernel)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn apply_threshold(&self, req: Request<ThresholdRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = image_from_proto(inner.image.ok_or_else(|| Status::invalid_argument("missing image"))?)?;
        let result = img.apply_threshold(inner.threshold)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn histogram_equalize(&self, req: Request<ImageData>) -> Result<Response<ImageData>, Status> {
        let img = image_from_proto(req.into_inner())?;
        let result = img.histogram_equalize().map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn flip(&self, req: Request<FlipRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = image_from_proto(inner.image.ok_or_else(|| Status::invalid_argument("missing image"))?)?;
        let result = img.flip(inner.direction).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn rotate(&self, req: Request<RotateRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = image_from_proto(inner.image.ok_or_else(|| Status::invalid_argument("missing image"))?)?;
        let result = img.rotate(inner.angle_deg).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn adjust_brightness(&self, req: Request<AdjustBrightnessRequest>) -> Result<Response<ImageData>, Status> {
        let inner = req.into_inner();
        let img = image_from_proto(inner.image.ok_or_else(|| Status::invalid_argument("missing image"))?)?;
        let result = img.adjust_brightness(inner.brightness, inner.contrast)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }
}

fn image_from_proto(data: ImageData) -> Result<Image, Status> {
    let mut img = Image::create(data.width, data.height)
        .map_err(|e| e.to_grpc_status())?;
    let buf = img.pixels_mut();
    let src = data.pixels;
    if src.len() != buf.len() {
        return Err(Status::invalid_argument("pixel count does not match width*height"));
    }
    buf.copy_from_slice(&src);
    Ok(img)
}
