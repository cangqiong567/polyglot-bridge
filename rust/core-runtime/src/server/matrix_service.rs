use tonic::{Request, Response, Status};

use crate::ffi::Matrix;
use crate::pb::compute::v1::matrix_service_server::MatrixService;
use crate::pb::compute::v1::{
    MatrixData, CreateMatrixRequest, MatrixMultiplyRequest,
    MatrixBinaryOpRequest, MatrixTransposeRequest, FillMatrixRequest,
    MatrixTraceRequest, MatrixDeterminantRequest, MatrixInverseRequest,
    HadamardRequest, ScalarResult,
};

#[derive(Default)]
pub struct MyMatrixService;

#[tonic::async_trait]
impl MatrixService for MyMatrixService {
    async fn create(&self, req: Request<CreateMatrixRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let mut m = Matrix::create(inner.rows, inner.cols)
            .map_err(|e| e.to_grpc_status())?;
        if let Some(fill) = inner.fill_value {
            m.fill(fill);
        }
        Ok(Response::new(m.into()))
    }

    async fn multiply(&self, req: Request<MatrixMultiplyRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let a = matrix_from_proto(inner.a.ok_or_else(|| Status::invalid_argument("missing a"))?)?;
        let b = matrix_from_proto(inner.b.ok_or_else(|| Status::invalid_argument("missing b"))?)?;
        let result = a.mul(&b).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn add(&self, req: Request<MatrixBinaryOpRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let a = matrix_from_proto(inner.a.ok_or_else(|| Status::invalid_argument("missing a"))?)?;
        let b = matrix_from_proto(inner.b.ok_or_else(|| Status::invalid_argument("missing b"))?)?;
        let result = a.add(&b).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn subtract(&self, req: Request<MatrixBinaryOpRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let a = matrix_from_proto(inner.a.ok_or_else(|| Status::invalid_argument("missing a"))?)?;
        let b = matrix_from_proto(inner.b.ok_or_else(|| Status::invalid_argument("missing b"))?)?;
        let result = a.sub(&b).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn transpose(&self, req: Request<MatrixTransposeRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let input = matrix_from_proto(inner.input.ok_or_else(|| Status::invalid_argument("missing input"))?)?;
        let result = input.transpose().map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn fill(&self, req: Request<FillMatrixRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let mut m = matrix_from_proto(inner.matrix.ok_or_else(|| Status::invalid_argument("missing matrix"))?)?;
        m.fill(inner.value);
        Ok(Response::new(m.into()))
    }

    async fn trace(&self, req: Request<MatrixTraceRequest>) -> Result<Response<ScalarResult>, Status> {
        let inner = req.into_inner();
        let m = matrix_from_proto(inner.matrix.ok_or_else(|| Status::invalid_argument("missing matrix"))?)?;
        let val = m.trace().map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(ScalarResult { value: val }))
    }

    async fn determinant(&self, req: Request<MatrixDeterminantRequest>) -> Result<Response<ScalarResult>, Status> {
        let inner = req.into_inner();
        let m = matrix_from_proto(inner.matrix.ok_or_else(|| Status::invalid_argument("missing matrix"))?)?;
        let val = m.determinant().map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(ScalarResult { value: val }))
    }

    async fn inverse(&self, req: Request<MatrixInverseRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let input = matrix_from_proto(inner.input.ok_or_else(|| Status::invalid_argument("missing input"))?)?;
        let result = input.inverse().map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }

    async fn hadamard(&self, req: Request<HadamardRequest>) -> Result<Response<MatrixData>, Status> {
        let inner = req.into_inner();
        let a = matrix_from_proto(inner.a.ok_or_else(|| Status::invalid_argument("missing a"))?)?;
        let b = matrix_from_proto(inner.b.ok_or_else(|| Status::invalid_argument("missing b"))?)?;
        let result = a.hadamard(&b).map_err(|e| e.to_grpc_status())?;
        Ok(Response::new(result.into()))
    }
}

fn matrix_from_proto(data: MatrixData) -> Result<Matrix, Status> {
    let mut m = Matrix::create(data.rows, data.cols)
        .map_err(|e| e.to_grpc_status())?;
    let buf = m.data_mut();
    let src = data.data;
    if src.len() != buf.len() {
        return Err(Status::invalid_argument("data length does not match rows*cols"));
    }
    buf.copy_from_slice(&src);
    Ok(m)
}
