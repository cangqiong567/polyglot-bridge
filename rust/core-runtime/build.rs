use std::env;
use std::path::PathBuf;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let manifest_dir = PathBuf::from(env::var("CARGO_MANIFEST_DIR")?);
    let root_dir = manifest_dir.parent().unwrap().parent().unwrap();
    let proto_dir = root_dir.join("proto");
    let compute_dir = root_dir.join("c").join("build");

    // Link the C shared library
    println!("cargo:rustc-link-search={}", compute_dir.display());
    println!("cargo:rustc-link-lib=polylink_compute");
    println!("cargo:rerun-if-changed={}", compute_dir.display());

    // Compile protobuf definitions
    let protos = &[
        proto_dir.join("polylink/compute/v1/matrix.proto"),
        proto_dir.join("polylink/compute/v1/signal.proto"),
        proto_dir.join("polylink/compute/v1/image.proto"),
        proto_dir.join("polylink/ai/v1/ai_service.proto"),
        proto_dir.join("polylink/analytics/v1/analytics.proto"),
    ];
    let proto_strs: Vec<_> = protos.iter().map(|p| p.to_str().unwrap()).collect();
    let proto_include = proto_dir.to_str().unwrap();

    tonic_build::configure()
        .build_server(true)
        .build_client(true)
        .compile(&proto_strs, &[proto_include])?;

    Ok(())
}
