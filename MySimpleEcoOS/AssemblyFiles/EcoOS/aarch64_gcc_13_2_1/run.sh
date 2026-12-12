#!/bin/bash
set -eu
cd "$(dirname "$0")"
exec qemu-system-aarch64 -M raspi3b \
    -kernel kernel8.img -serial stdio \
    -d guest_errors,unimp -D qemu.log -trace 'enable=bcm2835_mbox*' \
    -display "${ECO_DISPLAY:-gtk}" "$@"
