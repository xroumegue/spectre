#! /bin/bash

# Adjust variables accordingly to your system
#KERNEL_BUILD_DIR=/srv/dev/imx8/buildroot/output/build/linux-custom
KERNEL_BUILD_DIR=/srv/dev/imx8/linux
#TOOLCHAIN=/srv/dev/imx8/buildroot/output/host/bin/aarch64-linux-gnu-
CROSS_COMPILE=/opt/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_aarch64-linux-gnu/bin/aarch64-linux-gnu-

make \
  -C "${KERNEL_BUILD_DIR}" \
  M=$PWD \
  ARCH=arm64 \
  CROSS_COMPILE="${CROSS_COMPILE}" \
  modules

