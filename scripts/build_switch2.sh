#!/bin/bash
set -e

BUILD_DIR=cmake-build-switch2

# cd to wiliwili
cd "$(dirname $0)/.."
git config --global --add safe.directory `pwd`

# Install Switch 2 devkit
curl -sL https://raw.githubusercontent.com/ouncebrew/ounce-devkit/main/install.sh | bash

BASE_URL="https://github.com/dragonflylee/mpv-build/releases/download/switch-portlibs/"

PKGS=(
    "drako3d-0.5.1-1-any.pkg.tar.zst"
    "libuam2-master-1-any.pkg.tar.zst"
    "switch-curl-8.14.1-2-any.pkg.tar.zst"
    "switch2-ffmpeg-7.1.6-5-any.pkg.tar.zst"
    "switch2-libmpv-drako3d-0.36.0-2-any.pkg.tar.zst"
)
dkp-pacman -R --noconfirm switch-libmpv switch-ffmpeg
for PKG in "${PKGS[@]}"; do
    [ -f "${PKG}" ] || curl -LO ${BASE_URL}${PKG}
    dkp-pacman -U --noconfirm ${PKG}
done

cmake -B ${BUILD_DIR} -DCMAKE_BUILD_TYPE=Release -DPLATFORM_SWITCH2=ON -DUSE_DEKO3D=ON -DBRLS_UNITY_BUILD=OFF
make -C ${BUILD_DIR} wiliwili.nro -j$(nproc)