#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# Pinned by digest, as the workflows pin their actions: the builder's clang and libc++ are what the targets compile with.
FROM gcr.io/oss-fuzz-base/base-builder@sha256:e67da2b0f6156b29b62734305a8c74db61aaf3158c7ab96386a07974fb33cdc8

# The builder carries CMake 3.29, below the project's floor: Kitware's release over it, checked against its SHA-256.
RUN curl -fsSL --retry 8 --retry-delay 5 https://github.com/Kitware/CMake/releases/download/v4.5.2/cmake-4.5.2-linux-x86_64.tar.gz -o /tmp/cmake.tar.gz \
        && echo "0a00a79ae6bf9f829d9b88a9b1a770db7a5d6fc188cc18cdec698916ec9c257a  /tmp/cmake.tar.gz" | sha256sum --check --quiet - \
        && tar -xzf /tmp/cmake.tar.gz -C /usr/local --strip-components=1 \
        && rm /tmp/cmake.tar.gz

COPY . $SRC/xstd-ints
WORKDIR $SRC/xstd-ints
COPY .clusterfuzzlite/build.sh $SRC/
