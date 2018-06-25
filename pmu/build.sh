#! /bin/bash

# Adjust variables accordingly to your system
#KERNEL_BUILD_DIR=/srv/dev/imx8/buildroot/output/build/linux-custom
KERNEL_BUILD_DIR=/srv/dev/roumegue/imx8/linux
#TOOLCHAIN=/srv/dev/imx8/buildroot/output/host/bin/aarch64-linux-gnu-
CROSS_COMPILE=/opt/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_aarch64-linux-gnu/bin/aarch64-linux-gnu-
NFS_ROOT=/srv/nfs/yocto/aarch64

make \
  -C "${KERNEL_BUILD_DIR}" \
  M=$PWD \
  ARCH=arm64 \
  CROSS_COMPILE="${CROSS_COMPILE}" \
  modules

sudo make \
  -C "${KERNEL_BUILD_DIR}" \
  M=$PWD \
  ARCH=arm64 \
  CROSS_COMPILE="${CROSS_COMPILE}" \
  INSTALL_MOD_PATH=${NFS_ROOT} \
  modules_install

