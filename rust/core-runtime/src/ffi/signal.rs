use std::ptr;
use libc::c_int;

use super::types::PlSignal;
use super::error::{PlError, PlResult};
use super::bridge;

pub struct Signal {
    pub(crate) inner: PlSignal,
}

impl Signal {
    pub fn create(length: i32, sample_rate: i32) -> PlResult<Self> {
        let mut raw = PlSignal { samples: ptr::null_mut(), length: 0, sample_rate: 0 };
        let rc = unsafe { bridge::pl_signal_create(&mut raw, length, sample_rate) };
        if rc != 0 {
            return Err(PlError::from_code(rc));
        }
        Ok(Signal { inner: raw })
    }

    pub fn length(&self) -> i32 { self.inner.length }
    pub fn sample_rate(&self) -> i32 { self.inner.sample_rate }

    pub fn samples(&self) -> &[f32] {
        unsafe { std::slice::from_raw_parts(self.inner.samples, self.inner.length as usize) }
    }

    pub fn samples_mut(&mut self) -> &mut [f32] {
        unsafe { std::slice::from_raw_parts_mut(self.inner.samples, self.inner.length as usize) }
    }

    pub fn apply_lowpass(&mut self, cutoff: f32) -> PlResult<()> {
        let rc = unsafe { bridge::pl_signal_apply_lowpass(&mut self.inner, cutoff) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(())
    }

    pub fn apply_highpass(&mut self, cutoff: f32) -> PlResult<()> {
        let rc = unsafe { bridge::pl_signal_apply_highpass(&mut self.inner, cutoff) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(())
    }

    pub fn generate_sine(&mut self, freq: f32, amplitude: f32) -> PlResult<()> {
        let rc = unsafe { bridge::pl_signal_generate_sine(&mut self.inner, freq, amplitude) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(())
    }

    pub fn fft(&self) -> PlResult<(Vec<f32>, Vec<f32>)> {
        let n = self.inner.length as usize;
        let mut real = vec![0.0f32; n];
        let mut imag = vec![0.0f32; n];
        let rc = unsafe { bridge::pl_signal_fft(&self.inner, real.as_mut_ptr(), imag.as_mut_ptr()) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok((real, imag))
    }

    pub fn bandpass(&mut self, low_cutoff: f32, high_cutoff: f32) -> PlResult<()> {
        let rc = unsafe { bridge::pl_signal_bandpass(&mut self.inner, low_cutoff, high_cutoff) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(())
    }

    pub fn moving_average(&self, window_size: i32) -> PlResult<Self> {
        let mut raw = PlSignal { samples: ptr::null_mut(), length: 0, sample_rate: 0 };
        let rc = unsafe { bridge::pl_signal_moving_average(&self.inner, &mut raw, window_size) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Signal { inner: raw })
    }

    pub fn convolve(&self, other: &Signal) -> PlResult<Self> {
        let mut raw = PlSignal { samples: ptr::null_mut(), length: 0, sample_rate: 0 };
        let rc = unsafe { bridge::pl_signal_convolve(&self.inner, &other.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Signal { inner: raw })
    }
}

impl Drop for Signal {
    fn drop(&mut self) {
        unsafe { bridge::pl_signal_destroy(&mut self.inner); }
    }
}

impl From<Signal> for crate::pb::compute::v1::SignalData {
    fn from(s: Signal) -> Self {
        crate::pb::compute::v1::SignalData {
            length: s.length(),
            sample_rate: s.sample_rate(),
            samples: s.samples().to_vec(),
        }
    }
}
