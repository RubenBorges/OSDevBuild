#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE}")" && pwd)"
KERNEL_DIR="$(dirname "$SCRIPT_DIR")"

# Select target architecture: ./qemu.sh [i386|x86_64] (defaults to x86_64)
ARCH="${1:-x86_64}"

case "$ARCH" in
    i386)
        QEMU_BIN="qemu-system-i386"
        ;;
    x86_64)
        QEMU_BIN="qemu-system-x86_64"
        ;;
    *)
        echo "Usage: $0 [i386|x86_64]"
        exit 1
        ;;
esac

BUILD_DIR="$KERNEL_DIR/build/$ARCH"

# Always rebuild the kernel & ISO so code changes take effect immediately
"$SCRIPT_DIR/buildbootable.sh" "$ARCH"

"$QEMU_BIN" -cdrom "$BUILD_DIR/boopykernel.iso" -serial stdio
