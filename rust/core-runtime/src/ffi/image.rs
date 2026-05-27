use std::ptr;
use libc::c_int;

use super::types::{PlImage, PlMatrix};
use super::error::{PlError, PlResult};
use super::bridge;

pub struct Image {
    pub(crate) inner: PlImage,
}

impl Image {
    pub fn create(width: i32, height: i32) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_create(&mut raw, width, height) };
        if rc != 0 {
            return Err(PlError::from_code(rc));
        }
        Ok(Image { inner: raw })
    }

    pub fn width(&self) -> i32 { self.inner.width }
    pub fn height(&self) -> i32 { self.inner.height }

    pub fn pixels(&self) -> &[f32] {
        let len = (self.inner.width * self.inner.height) as usize;
        unsafe { std::slice::from_raw_parts(self.inner.pixels, len) }
    }

    pub fn pixels_mut(&mut self) -> &mut [f32] {
        let len = (self.inner.width * self.inner.height) as usize;
        unsafe { std::slice::from_raw_parts_mut(self.inner.pixels, len) }
    }

    pub fn resize(&self, new_w: i32, new_h: i32) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_resize(&self.inner, &mut raw, new_w, new_h) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }

    pub fn conv2d(&self, kernel: &Matrix) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_conv2d(&self.inner, &kernel.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }

    pub fn apply_threshold(&self, threshold: f32) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_apply_threshold(&self.inner, &mut raw, threshold) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }

    pub fn histogram_equalize(&self) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_histogram_equalize(&self.inner, &mut raw) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }

    pub fn flip(&self, direction: i32) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_flip(&self.inner, &mut raw, direction) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }

    pub fn rotate(&self, angle_deg: f32) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_rotate(&self.inner, &mut raw, angle_deg) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }

    pub fn adjust_brightness(&self, brightness: f32, contrast: f32) -> PlResult<Self> {
        let mut raw = PlImage { pixels: ptr::null_mut(), width: 0, height: 0 };
        let rc = unsafe { bridge::pl_image_adjust_brightness(&self.inner, &mut raw, brightness, contrast) };
        if rc != 0 { return Err(PlError::from_code(rc)); }
        Ok(Image { inner: raw })
    }
}

impl Drop for Image {
    fn drop(&mut self) {
        unsafe { bridge::pl_image_destroy(&mut self.inner); }
    }
}

impl From<Image> for crate::pb::compute::v1::ImageData {
    fn from(img: Image) -> Self {
        crate::pb::compute::v1::ImageData {
            width: img.width(),
            height: img.height(),
            pixels: img.pixels().to_vec(),
        }
    }
}
