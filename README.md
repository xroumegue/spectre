# Spectre replication on imx6

Checkout a imx6 kernel on imx_4.9.11_1.0.0_ga, and apply the patches in
patches folder.

Compile spectre for arm v7:
CC=arm-linux-gnueabihf-gcc make

Compile spectre for x86:
make
