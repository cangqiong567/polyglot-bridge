use std::fmt;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum PlError {
    Ok,
    NullPtr,
    SizeMismatch,
    InvalidParam,
    Memory,
}

impl PlError {
    pub fn from_code(code: i32) -> Self {
        match code {
            0 => PlError::Ok,
            -1 => PlError::NullPtr,
            -2 => PlError::SizeMismatch,
            -3 => PlError::InvalidParam,
            -4 => PlError::Memory,
            _ => PlError::InvalidParam,
        }
    }

    pub fn to_grpc_status(&self) -> tonic::Status {
        let msg = self.to_string();
        match self {
            PlError::Ok => unreachable!(),
            PlError::NullPtr | PlError::InvalidParam | PlError::SizeMismatch => {
                tonic::Status::invalid_argument(msg)
            }
            PlError::Memory => tonic::Status::resource_exhausted(msg),
        }
    }
}

impl fmt::Display for PlError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            PlError::Ok => write!(f, "ok"),
            PlError::NullPtr => write!(f, "null pointer"),
            PlError::SizeMismatch => write!(f, "size mismatch"),
            PlError::InvalidParam => write!(f, "invalid parameter"),
            PlError::Memory => write!(f, "memory allocation failed"),
        }
    }
}

impl std::error::Error for PlError {}

pub type PlResult<T> = Result<T, PlError>;
