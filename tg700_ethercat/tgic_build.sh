#!/bin/bash

#./bootstrap

#make distclean

./configure  --with-linux-dir=/home/chencan/RK3568/rk356x_linux_release_v1.3.1_20221120/kernel --prefix=/home/tgic/ectlib  CC=aarch64-none-linux-gnu-gcc --host=aarch64-none-linux-gnu --disable-8139too --disable-eoe --enable-generic=no --enable-wildcards=yes  --enable-stmmac-pci=yes  --enable-hrtimer

make

make ARCH=arm64  CROSS_COMPILE=aarch64-none-linux-gnu-  modules

make install

make INSTALL_MOD_PATH=/home/tgic/ectlib   modules_install


