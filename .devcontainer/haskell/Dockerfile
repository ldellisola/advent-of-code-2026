FROM mcr.microsoft.com/devcontainers/base:bookworm

# Native libs GHC needs to link programs
RUN apt-get update \
    && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends \
        build-essential curl libffi-dev libgmp-dev libncurses-dev zlib1g-dev pkg-config \
    && rm -rf /var/lib/apt/lists/*

# Login shells (bash -l) reset PATH from /etc/profile, so re-add the ghcup paths there too
RUN echo 'export PATH="$HOME/.ghcup/bin:$HOME/.cabal/bin:$PATH"' > /etc/profile.d/ghcup.sh

USER vscode

ENV PATH=/home/vscode/.ghcup/bin:/home/vscode/.cabal/bin:$PATH \
    GHCUP_SKIP_UPDATE_CHECK=1 \
    BOOTSTRAP_HASKELL_NONINTERACTIVE=1 \
    BOOTSTRAP_HASKELL_INSTALL_HLS=1 \
    BOOTSTRAP_HASKELL_INSTALL_NO_STACK=1 \
    BOOTSTRAP_HASKELL_ADJUST_BASHRC=1

# ghcup installs GHC, cabal and the Haskell Language Server ("recommended" versions,
# which work together). Pre-install a couple of libraries that come up a lot in AoC so
# `runghc` / `ghci` can `import Data.List.Split` etc. out of the box.
# Everything is done in one layer so the cleanup actually shrinks the image:
#   - HLS binaries for GHC versions we don't have (~2.5 GB)
#   - GHC profiling libraries
#   - the Hackage index (~1 GB; run `cabal update` if you want to install more packages)
RUN curl --proto '=https' --tlsv1.2 -sSf https://get-ghcup.haskell.org | sh \
    && cabal update \
    && cabal install --lib split containers \
    && ghcup gc --hls-no-ghc --profiling-libs --cache --tmpdirs \
    && rm -rf ~/.cabal/packages/hackage.haskell.org/01-index*
