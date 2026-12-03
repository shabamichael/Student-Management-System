FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04 AS devcontainer

RUN apt-get update && apt-get install -y --no-install-recommends \
    libsqlite3-dev \
    && rm -rf /var/lib/apt/lists/*