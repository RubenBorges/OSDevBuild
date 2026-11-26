#!/usr/bin/env bash
set -euo pipefail

# Resolve paths relative to the BoopyKernel root regardless of where the script is called from
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

# Select target architecture: ./build.sh [i386|x86_64] (defaults to x86_64)
ARCH="${1:-x86_64}"

case "$ARCH" in
    i386)
        TARGET="i686-elf"
        ARCH_CFLAGS=""
        ;;
    x86_64)
        TARGET="x86_64-elf"
        ARCH_CFLAGS="-mno-red-zone"
        ;;
    *)
        echo "Usage: $0 [i386|x86_64]"
        exit 1
        ;;
esac

AS="${TARGET}-as"
CC="${TARGET}-gcc"

ARCH_DIR="$ROOT_DIR/arch/$ARCH"
BUILD_DIR="$ROOT_DIR/build/$ARCH"

# Compiler & Linker flags
# Includes both shared headers (include/) and arch-specific headers (arch/$ARCH/include/)
CFLAGS="-std=gnu99 -ffreestanding -O2 -Wall -Wextra $ARCH_CFLAGS -I$ROOT_DIR/include -I$ARCH_DIR/include"
LDFLAGS="-T $ARCH_DIR/linker.ld -ffreestanding -O2 -nostdlib"
LIBS="-lgcc"

mkdir -p "$BUILD_DIR"

echo "=== Building BoopyKernel for $ARCH ($TARGET) ==="

echo "[1/3] Assembling architecture assembly sources..."
ASM_SOURCES=(
    "boot.s"
    "gdt_flush.s"
    "idt_flush.s"
)

OBJS=()

for asm in "${ASM_SOURCES[@]}"; do
    obj="$BUILD_DIR/$(basename "${asm%.s}.o")"
    echo "  AS arch/$ARCH/$asm"
    $AS "$ARCH_DIR/$asm" -o "$obj"
    OBJS+=("$obj")
done

echo "[2/3] Compiling C sources..."
SOURCES=(
    "arch/$ARCH/gdt.c"
    "arch/$ARCH/idt.c"
    "drivers/serial.c"
    "drivers/vga.c"
    "lib/format.c"
    "lib/snprintf.c"
    "kernel/printf.c"
    "kernel/kernel.c"
)

for src in "${SOURCES[@]}"; do
    obj="$BUILD_DIR/$(basename "${src%.c}.o")"
    echo "  CC $src"
    $CC $CFLAGS -c "$ROOT_DIR/$src" -o "$obj"
    OBJS+=("$obj")
done

echo "[3/3] Linking kernel binary..."
$CC $LDFLAGS -o "$BUILD_DIR/boopykernel.bin" "${OBJS[@]}" $LIBS

echo "Build complete: $BUILD_DIR/boopykernel.bin"
