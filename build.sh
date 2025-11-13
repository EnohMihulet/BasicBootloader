#!/usr/bin/env bash
set -euo pipefail

CC="${CC:-clang}"
LINK="${LINK:-lld-link}"
TARGET="${TARGET:---target=aarch64-windows}"
CFLAGS="${CFLAGS:--ffreestanding -fshort-wchar -fno-stack-protector -fno-builtin -Wall -Wextra -O2}"

THIS_DIR="$( cd "$( dirname "${BASH_SOURCE[0]:-$0}" )" >/dev/null 2>&1 && pwd )"
ROOT_DIR="$(dirname "$THIS_DIR")"
OUT_DIR="$THIS_DIR/efiroot/EFI/BOOT"
OBJ_DIR="$THIS_DIR/.build"

INC_BOOT="-I$THIS_DIR/include"
INC_COMMON="-I$ROOT_DIR/common"
INC_KERNEL="-I$ROOT_DIR/kernel/include"
INCLUDES="$INC_BOOT $INC_COMMON $INC_KERNEL"

mkdir -p "$OBJ_DIR" "$OUT_DIR"

echo "Compiling bootloader sources"

find "$THIS_DIR/src" -type f -name '*.c' -print0 2>/dev/null | \
while IFS= read -r -d '' c; do
	base="$(basename "${c%.*}")"
	o="$OBJ_DIR/$base.o"
	echo "  CC  $c"
	$CC $TARGET $CFLAGS $INCLUDES -c "$c" -o "$o"
done

echo "Linking BOOTAA64.EFI"

$LINK \
	/nologo /subsystem:efi_application /entry:EfiMain \
	/nodefaultlib /base:0 /machine:ARM64 \
	/out:"$OUT_DIR/BOOTAA64.EFI" \
	"$OBJ_DIR"/*.o

echo "Bootloader built:"
echo "$OUT_DIR/BOOTAA64.EFI"
