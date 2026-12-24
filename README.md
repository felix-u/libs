# libs

A C11 base layer and accompanying app template.

| Light | Dark |
|---|---|
| <img src="https://github.com/user-attachments/assets/092dcbe8-4f3a-4190-a681-cb5cfb644ede" /> | <img src="https://github.com/user-attachments/assets/336bea01-1568-4510-9fad-98d3b607d91e" /> |



Currently only tested on Windows, compiling natively and for web. Assumes an MSVC toolchain (can be installed with something like [PortableBuildTools](https://github.com/Data-Oriented-House/PortableBuildTools)) and the following file structure:

```
repo/
    build.bat             (Windows)
    build.sh              (macOS, Linux)
    build.c
    serve.py              (web)
    src/
        main.c
        base/...
```

## Requirements

- **Windows:** `cl` must be on `PATH`.
- **Web:** `clang` and `wasm-ld` must be on `PATH` (no WASI or Emscripten used). The web build uses threads, so the server must send the `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp` headers. `serve.py` does this if you have Python 3 installed. For hosts that cannot send them, such as GitHub Pages, build with `single_thread`. `serve.py tailscale` also serves the page over HTTPS to your tailnet.

## Build arguments

(any order, e.g. `.\build.bat web release`)

| Argument | Effect |
|---|---|
| (none) | Debug build for the host |
| `web` | Builds for WebAssembly with clang |
| `release` | Release build |
| `clang` / `msvc` | Compiler |
| `single_thread` | Web build without threads |

The build program rebuilds itself eagerly based on file timestamps.

## Licences

All files in this repository are released into the public domain under the [Unlicense](LICENSE), **except** for these files:

| Path | Author | Licence | Conditions |
|---|---|---|---|
| `src/base/third_party/Inter/` (InterVariable.ttf, InterVariable-Italic.ttf) | The Inter Project Authors | [SIL Open Font License 1.1](src/base/third_party/Inter/LICENSE.txt) | The build embeds these fonts in each program. When you distribute a program, include the copyright notice and the licence text, for example as a text file or in an about screen. |
| `src/base/third_party/kb/kb_text_shape.h` | Jimmy Lefevre | [zlib](src/base/third_party/kb/LICENSE) | Keep the licence notice in source distributions. Mark changed versions as changed. Binary distributions have no conditions. |
| `src/base/slug/slug.c` | Eric Lengyel (original shaders), ported to GLSL in this repository | [MIT](src/base/slug/LICENSE) | A port of the Slug reference shaders. When you distribute a program, include the copyright notice and the MIT licence text. |
| `src/base/third_party/slug/` | Eric Lengyel | [MIT](src/base/third_party/slug/LICENSE-MIT), or [Apache 2.0](src/base/third_party/slug/LICENSE-APACHE) | The reference shaders, kept for reference only. Not compiled. See [LICENSE](src/base/third_party/slug/LICENSE) and [NOTICE](src/base/third_party/slug/NOTICE). |

Summary: a program built from this template contains code under the Unlicense, Inter (OFL 1.1), kb_text_shape (zlib), and Slug (MIT). To distribute it, include the Inter copyright notice and OFL text, and the Slug copyright notice and MIT text. These files are in `src/base/third_party/Inter/LICENSE.txt` and `src/base/slug/LICENSE`.

This summary is not legal advice.
