FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV TZ=Asia/Singapore

# System Dependencies (CMake, Xvfb, Python, etc.)
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    git \
    curl \
    wget \
    unzip \
    pkg-config \
    libc++1-14 \
    libc++abi1-14 \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libx11-dev \
    libxrandr-dev \
    libyaml-cpp-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev \
    libxxf86vm-dev \
    libegl1-mesa-dev \
    libgles2-mesa-dev \
    xvfb \
    libgtest-dev \
    python3 \
    python3-pip \
    && rm -rf /var/lib/apt/lists/*

# Build and install Open3D
RUN cd /usr/src/googletest && cmake . && make -j$(nproc) && make install

# Install pre-built release of Open3D
ARG OPEN3D_VERSION=0.18.0

# Download the pre-built Open3D C++ package for Ubuntu 22.04
RUN wget -q \
    "https://github.com/isl-org/Open3D/releases/download/v${OPEN3D_VERSION}/open3d-devel-linux-x86_64-cxx11-abi-${OPEN3D_VERSION}.tar.xz" \
    -O /tmp/open3d.tar.xz && \
    mkdir -p /opt/open3d && \
    tar -xf /tmp/open3d.tar.xz -C /opt/open3d --strip-components=1 && \
    rm /tmp/open3d.tar.xz

ENV Open3D_DIR=/opt/open3d/lib/cmake/Open3D

# Install Open3D Python
RUN pip3 install open3d --quiet

# Instantiate working directory
WORKDIR /workspace
