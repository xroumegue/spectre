#! /bin/bash

# Adjust variables accordingly to your system
#KERNEL_BUILD_DIR=/srv/dev/imx8/buildroot/output/build/linux-custom
KERNEL_BUILD_DIR=/srv/dev/imx8/linux
TOOLCHAIN=/srv/dev/imx8/buildroot/output/host/bin/aarch64-linux-gnu-

make \
  -C "${KERNEL_BUILD_DIR}" \
  M=$PWD \
  ARCH=arm64 \
  CROSS_COMPILE="${TOOLCHAIN}" \
  modules

