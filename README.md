# mjm-gamejam-2024

A game for a small game jam

![](screenshot.png)

Play it in the browser: https://mls-m5.github.io/sand/

## Build

Native (needs SDL2):

    git submodule update --init
    cmake -S . -B build && cmake --build build

Web (needs [emsdk](https://emscripten.org/)):

    emcmake cmake -S . -B build/web -DCMAKE_BUILD_TYPE=Release
    cmake --build build/web

The result is `build/web/index.html` with `index.js` and `index.wasm`.

GitHub Actions (`.github/workflows/pages.yml`) builds the web version on every
push and publishes it on GitHub Pages. Set Pages > Source to "GitHub Actions"
in the repository settings once.
