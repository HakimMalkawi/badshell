ARG REGISTRY=mcr
ARG HOST=microsoft
FROM ${REGISTRY}.${HOST}.com/devcontainers/base:ubuntu-24.04

ENV VCPKG_ROOT=/opt/vcpkg

RUN rm -f /etc/dpkg/dpkg.cfg.d/excludes \
    && apt-get update \
    && export DEBIAN_FRONTEND=noninteractive \
    && apt-get -y install --no-install-recommends \
        build-essential \
        cmake \
        ninja-build \
        lldb \
        clangd \
        clang-format \
        libreadline-dev \
        man-db \
        manpages \
        manpages-dev \
        manpages-posix \
        manpages-posix-dev \
        pkg-config \
        ca-certificates \
        curl \
        git \
    && update-alternatives --install /usr/bin/clangd clangd /usr/bin/clangd-18 100 \
    && mkdir -p ${VCPKG_ROOT}/scripts/buildsystems \
    && touch ${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*
