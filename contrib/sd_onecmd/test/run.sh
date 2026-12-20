#!/bin/sh
# Builds onecmd_test.c with arm-none-eabi-gcc (newlib-nano, semihosting) and runs it
# on QEMU's mps2-an500 (Cortex-M7). From the repository's root:
#   contrib/sd_onecmd/test/run.sh
# GCC_PATH: the toolchain's bin/ (else arm-none-eabi-gcc on the PATH); QEMU: qemu-system-arm.
set -e
D=contrib/sd_onecmd
CC=${GCC_PATH:+$GCC_PATH/}arm-none-eabi-gcc
QEMU=${QEMU:-qemu-system-arm}
mkdir -p build/contrib
$CC -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard -O2 -Wall -Wextra \
    -DSD_ONECMD_SPI1\(\)=1 -I$D $D/sd_onecmd.c $D/sd_rdahead.c $D/test/onecmd_test.c \
    --specs=nano.specs --specs=rdimon.specs -nostartfiles -T $D/test/mps2.ld \
    -Wl,--wrap=_read,--wrap=_write -o build/contrib/onecmd_test.elf
$QEMU -M mps2-an500 -display none -monitor none -serial none \
    -semihosting-config enable=on,target=native -kernel build/contrib/onecmd_test.elf
