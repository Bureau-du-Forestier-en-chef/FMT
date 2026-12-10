FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
    && apt-get install --no-install-recommends -y \
        build-essential \
        ca-certificates \
        cmake \
        git \
        libboost-all-dev \
        libbz2-dev \
        libgtest-dev \
        ninja-build \
        zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*
