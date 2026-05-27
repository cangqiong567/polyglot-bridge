use tonic::{Request, Response, Status};

use crate::ffi::Signal;
use crate::pb::compute::v1::signal_service_server::SignalService;
use crate::pb::compute::v1::{
    SignalData, CreateSignalRequest, LowPassRequest, HighPassRequest, GenerateSineRequest,
    BandpassRequest, MovingAverageRequest, ConvolveRequest, FftResult,
};

#[derive(Default)]
pub struct MySignalService;

#[tonic::async_trait]
impl SignalService for MySignalService {
    async fn create(&self, req: Request<CreateSignalRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let s = Signal::create(inner.length, inner.sample_rate)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(s.into()))
    }

    async fn low_pass(&self, req: Request<LowPassRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let mut s = signal_from_proto(inner.signal.ok_or_else(|| Status::invalid_argument("missing signal"))?)?;
        s.apply_lowpass(inner.cutoff).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(s.into()))
    }

    async fn high_pass(&self, req: Request<HighPassRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let mut s = signal_from_proto(inner.signal.ok_or_else(|| Status::invalid_argument("missing signal"))?)?;
        s.apply_highpass(inner.cutoff).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(s.into()))
    }

    async fn generate_sine(&self, req: Request<GenerateSineRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let mut s = Signal::create(inner.length, inner.sample_rate)
            .map_err(|e| e.to_grpc_status())?;
        s.generate_sine(inner.frequency, inner.amplitude)
            .map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(s.into()))
    }

    async fn fft(&self, req: Request<SignalData>) -> Result<Response<FftResult>, Status> {
        let s = signal_from_proto(req.into_inner())?;
        let (real, imag) = s.fft().map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(FftResult { real, imag }))
    }

    async fn bandpass(&self, req: Request<BandpassRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let mut s = signal_from_proto(inner.signal.ok_or_else(|| Status::invalid_argument("missing signal"))?)?;
        s.bandpass(inner.low_cutoff, inner.high_cutoff).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(s.into()))
    }

    async fn moving_average(&self, req: Request<MovingAverageRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let s = signal_from_proto(inner.signal.ok_or_else(|| Status::invalid_argument("missing signal"))?)?;
        let result = s.moving_average(inner.window_size).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn convolve(&self, req: Request<ConvolveRequest>) -> Result<Response<SignalData>, Status> {
        let inner = req.into_inner();
        let a = signal_from_proto(inner.a.ok_or_else(|| Status::invalid_argument("missing a"))?)?;
        let b = signal_from_proto(inner.b.ok_or_else(|| Status::invalid_argument("missing b"))?)?;
        let result = a.convolve(&b).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }
}

fn signal_from_proto(data: SignalData) -> Result<Signal, Status> {
    let mut s = Signal::create(data.length, data.sample_rate)
        .map_err(|e| e.to_grpc_status())?;
    let buf = s.samples_mut();
    let src = data.samples;
    if src.len() != buf.len() {
        return Err(Status::invalid_argument("sample count does not match length"));
    }
    buf.copy_from_slice(&src);
    Ok(s)
}
