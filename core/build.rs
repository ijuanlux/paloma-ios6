// compila Opus (audio de las notas de voz) desde las fuentes de ../opus
use std::fs;
fn main() { let r = "../vendor/opusic-sys-0.7.5/opus"; println!("cargo:rerun-if-changed=build.rs"); let mut b = cc::Build::new();
    for (f, q) in [("opus_sources.mk", &["OPUS_SOURCES", "OPUS_SOURCES_FLOAT"][..]), ("celt_sources.mk", &["CELT_SOURCES"]), ("silk_sources.mk", &["SILK_SOURCES", "SILK_SOURCES_FLOAT"])] {
        let t = fs::read_to_string(format!("{r}/{f}")).unwrap().replace("\\\n", " "); for l in t.lines() { if let Some((k, v)) = l.split_once('=') { if q.contains(&k.trim()) { for c in v.split_whitespace() { b.file(format!("{r}/{c}")); } } } } }
    for i in ["include", "celt", "silk", "silk/float", "src", ""] { b.include(format!("{r}/{i}")); }
    b.define("OPUS_BUILD", None).define("USE_ALLOCA", None).define("HAVE_LRINTF", "1").define("HAVE_LRINT", "1").define("PACKAGE_VERSION", "\"1.5\"").opt_level(2).warnings(false).compile("opus"); }
