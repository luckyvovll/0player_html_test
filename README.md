# 0PLAYER Web

Mobile-friendly web/PWA port of the 0PLAYER puzzle game, based on the supplied 0.5players C++ implementation.

## Status

This repository currently contains the source port and web shell. The WebAssembly build and browser gameplay are not yet verified. A successful GitHub Actions run is required before this can be considered playable.

## Build

The GitHub Actions workflow builds raylib 5.5 for WebGL2, then runs `build-web.sh` with Emscripten. The generated `web/` directory is uploaded as the `0PLAYER-Web` workflow artifact.

## Local checks

Run `bash scripts/check-source.sh` with Node.js, Python 3, g++, and the original raylib headers available. These source checks do not replace an Emscripten build or browser test.

## License

See `src/LICENSE` and the upstream project license notices before redistribution.
