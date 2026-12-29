#!/bin/zsh
# Fetches the two third-party sources Paloma is built from, at the exact versions it was tested with.
set -e; cd "${0:A:h}/.."; mkdir -p vendor; cd vendor
WA=670f15a4338b0ae6ff2effbf539cc79d0bbfa9d5
[ -d whatsapp-rust ] || { git clone -q https://github.com/oxidezap/whatsapp-rust whatsapp-rust; git -C whatsapp-rust checkout -q $WA; git -C whatsapp-rust apply ../../patches/whatsapp-rust.patch; }
[ -d opusic-sys-0.7.5 ] || { curl -fsSL https://static.crates.io/crates/opusic-sys/opusic-sys-0.7.5.crate -o opus.crate; echo "c9d1ecdf206421bc74343ab3bb2f30ad2abbfee41fa341f7181fecbaf957769a  opus.crate" | shasum -a 256 -c -; tar xzf opus.crate; }
command -v rustup >/dev/null || { echo "Install rustup first: https://rustup.rs"; exit 1; }
command -v ldid >/dev/null || echo "Install ldid too: brew install ldid"
rustup toolchain install 1.101.0 --profile minimal -c rust-src
