use libc::c_int;

/// #[repr(C)] mirror of C's pl_matrix_t
#[repr(C)]
#[derive(Debug, Clone)]
pub struct PlMatrix {
    pub data: *mut f32,
    pub rows: c_int,
    pub cols: c_int,
}

/// #[repr(C)] mirror of C's pl_signal_t
#[repr(C)]
#[derive(Debug, Clone)]
pub struct PlSignal {
    pub samples: *mut f32,
    pub length: c_int,
    pub sample_rate: c_int,
}

/// #[repr(C)] mirror of C's pl_image_t
#[repr(C)]
#[derive(Debug, Clone)]
pub struct PlImage {
    pub pixels: *mut f32,
    pub width: c_int,
    pub height: c_int,
}

unsafe impl Send for PlMatrix {}
unsafe impl Send for PlSignal {}
unsafe impl Send for PlImage {}
