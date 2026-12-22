FROM debian:trixie-slim

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      chromium chromium-driver fonts-liberation fonts-noto-core fonts-noto-color-emoji \
      webkit2gtk-driver xvfb libjavascriptcoregtk-bin \
      clang libc++-dev libc++abi-dev make zlib1g-dev \
 && rm -rf /var/lib/apt/lists/*

ENV CHROMEDRIVER=/usr/bin/chromedriver CHROMIUM_EXECUTABLE=/usr/bin/chromium HOME=/tmp
