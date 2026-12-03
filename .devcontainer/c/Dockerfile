# Debian image with gcc, gdb, make, cmake, valgrind preinstalled
FROM mcr.microsoft.com/devcontainers/cpp:1-bookworm

# clangd: fast language server (completion, errors, go-to-definition)
RUN apt-get update \
    && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends clangd \
    && rm -rf /var/lib/apt/lists/*
