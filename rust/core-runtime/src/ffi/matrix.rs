use std::ptr;
use libc::c_int;

use super::types::PlMatrix;
use super::error::{PlError, PlResult};
use super::bridge;

pub struct Matrix {
    pub(crate) inner: PlMatrix,
}

impl Matrix {
    pub fn create(rows: i32, cols: i32) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_create(&mut raw, rows, cols) };
        if rc != 0 {
            return Err(PlError::from_code(rc));
        }
        Ok(Matrix { inner: raw })
    }

    pub fn rows(&self) -> i32 { self.inner.rows }
    pub fn cols(&self) -> i32 { self.inner.cols }

    pub fn data(&self) -> &[f32] {
        let len = (self.inner.rows * self.inner.cols) as usize;
        unsafe { std::slice::from_raw_parts(self.inner.data, len) }
    }

    pub fn data_mut(&mut self) -> &mut [f32] {
        let len = (self.inner.rows * self.inner.cols) as usize;
        unsafe { std::slice::from_raw_parts_mut(self.inner.data, len) }
    }

    pub fn mul(&self, other: &Matrix) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_mul(&self.inner, &other.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Matrix { inner: raw })
    }

    pub fn add(&self, other: &Matrix) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_add(&self.inner, &other.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Matrix { inner: raw })
    }

    pub fn sub(&self, other: &Matrix) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_sub(&self.inner, &other.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Matrix { inner: raw })
    }

    pub fn transpose(&self) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_transpose(&self.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Matrix { inner: raw })
    }

    pub fn fill(&mut self, val: f32) {
        unsafe { bridge::pl_matrix_fill(&mut self.inner, val); }
    }

    pub fn trace(&self) -> PlResult<f32> {
        let mut val: f32 = 0.0;
        let rc = unsafe { bridge::pl_matrix_trace(&self.inner, &mut val) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(val)
    }

    pub fn determinant(&self) -> PlResult<f32> {
        let mut val: f32 = 0.0;
        let rc = unsafe { bridge::pl_matrix_determinant(&self.inner, &mut val) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(val)
    }

    pub fn inverse(&self) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_inverse(&self.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Matrix { inner: raw })
    }

    pub fn hadamard(&self, other: &Matrix) -> PlResult<Self> {
        let mut raw = PlMatrix { data: ptr::null_mut(), rows: 0, cols: 0 };
        let rc = unsafe { bridge::pl_matrix_hadamard(&self.inner, &other.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Matrix { inner: raw })
    }
}

impl Drop for Matrix {
    fn drop(&mut self) {
        unsafe { bridge::pl_matrix_destroy(&mut self.inner); }
    }
}

impl From<Matrix> for crate::pb::compute::v1::MatrixData {
    fn from(m: Matrix) -> Self {
        crate::pb::compute::v1::MatrixData {
            rows: m.rows(),
            cols: m.cols(),
            data: m.data().to_vec(),
        }
    }
}
