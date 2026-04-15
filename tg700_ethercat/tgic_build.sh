#!/bin/bash

export PATH=$(pwd)/../prebuilts/gcc/linux-x86/aarch64/gcc-arm-10.3-2021.07-x86_64-aarch64-none-linux-gnu/bin:$PATH

./bootstrap

make distclean

./configure  --with-linux-dir=../kernel --prefix=$(pwd)/tgic_lib  CC=aarch64-none-linux-gnu-gcc --host=aarch64-none-linux-gnu --disable-8139too --disable-eoe --enable-generic=no --enable-wildcards=yes  --enable-stmmac-pci=yes  --enable-hrtimer

make

make ARCH=arm64  CROSS_COMPILE=aarch64-none-linux-gnu-  modules

make install

make INSTALL_MOD_PATH=$(pwd)/tgic_lib   modules_install


