#!/usr/bin/env bash
set -euo pipefail

THIS_DIR="$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &>/dev/null && pwd )"
ROOT_DIR="$(dirname "$THIS_DIR")"

CODE="$THIS_DIR/AAVMF_CODE.fd"
VARS_BIN="$THIS_DIR/AAVMF_VARS.bin"
VARS="$THIS_DIR/AAVMF_VARS.fd"
EFIROOT="$THIS_DIR/efiroot"

exec qemu-system-aarch64 \
	-machine virt \
	-cpu host -accel hvf \
	-m 512M \
	-drive if=pflash,format=raw,readonly=on,file=./AAVMF_CODE.fd \
	-drive if=pflash,format=raw,file=./AAVMF_VARS.bin \
	-drive if=none,file=fat:rw:./efiroot,format=raw,id=ESP \
	-device virtio-blk-pci,drive=ESP \
	-device ramfb \
	-display cocoa \
	-parallel none \
	-serial mon:stdio
