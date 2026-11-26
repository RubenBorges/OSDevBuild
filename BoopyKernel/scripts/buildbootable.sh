#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE}")" && pwd)"
KERNEL_DIR="$(dirname "$SCRIPT_DIR")"

# Select target architecture: ./buildbootable.sh [i386|x86_64] (defaults to x86_64)
ARCH="${1:-x86_64}"

case "$ARCH" in
    i386|x86_64) ;;
    *)
        echo "Usage: $0 [i386|x86_64]"
        exit 1
        ;;
esac

BUILD_DIR="$KERNEL_DIR/build/$ARCH"
ISO_DIR="$BUILD_DIR/isodir"

"$SCRIPT_DIR/build.sh" "$ARCH"

rm -rf "$ISO_DIR"
mkdir -p "$ISO_DIR/boot/grub"

# Copy boopykernel.bin as /boot/myos to match your grub.cfg entry
cp "$BUILD_DIR/boopykernel.bin" "$ISO_DIR/boot/myos"
cp "$KERNEL_DIR/arch/$ARCH/boot/grub.cfg" "$ISO_DIR/boot/grub/grub.cfg"

grub-mkrescue -o "$BUILD_DIR/boopykernel.iso" "$ISO_DIR"
echo "Created bootable ISO at $BUILD_DIR/boopykernel.iso"
