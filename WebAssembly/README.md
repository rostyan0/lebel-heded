# WebAssembly scaffold

This is a buildable Emscripten/web UI scaffold, not a working ROM randomizer.
The current application depends on Qt and on companion code and data repositories
that are not present in this checkout. The WebAssembly target deliberately does
not pretend to randomize a ROM or offer an unchanged ROM as a successful output.

Build the scaffold with Emscripten:

```sh
emcmake cmake -S WebAssembly -B WebAssembly/build -G Ninja
cmake --build WebAssembly/build
```

Serve `WebAssembly/index.html` from the repository root over HTTP. Browsers do
not load the generated WebAssembly module reliably from a `file://` URL. The
page accepts a `.nes` file but reports that randomization is unavailable until
the Qt-dependent CLI and its companion dependencies are ported and linked.
