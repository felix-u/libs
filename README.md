# libs

A C11 base layer and accompanying app template.

| Light | Dark |
|---|---|
| <img src="screenshot_light.png" /> | <img src="screenshot_dark.png" /> |



Runs on Windows (Direct3D 11), Linux (Wayland, OpenGL ES 3) and web (WebGL 2). Assumes the following file structure:

```
repo/
    build.bat             (Windows)
    build.sh              (Linux)
    build.c
    serve.py              (web)
    src/
        main.c
        base/...
```

## Requirements

- **Windows:** `cl` must be on `PATH`, also for clang and web builds, because it compiles the build program. Without Visual Studio, you can install it with something like [PortableBuildTools](https://github.com/Data-Oriented-House/PortableBuildTools).
- **Linux:** `cc` must be on `PATH`, also for web builds, because it compiles the build program. The app needs `gcc`, `clang` or `tcc`. You don't need Wayland or OpenGL dev packages. To run, the app needs a Wayland compositor (no X11) and a graphics driver with `libEGL.so.1`.
- **Web:** `clang` and `wasm-ld` must be on `PATH` (no WASI or Emscripten used). The web build uses threads, so the server must send the `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp` headers. `serve.py` does this if you have Python 3 installed. For hosts that cannot send them, such as GitHub Pages, build with `single_thread`. `serve.py tailscale` also serves the page over HTTPS to your tailnet.

## Build arguments

(any order, e.g. `.\build.bat web release` or `./build.sh web release`)

| Argument | Effect |
|---|---|
| (none) | Debug build for the host |
| `web` | Builds for WebAssembly with clang |
| `release` | Release build |
| `msvc` / `gcc` / `tcc` / `clang` | Compiler. `msvc` builds only for Windows, `gcc` and `tcc` only for Linux, and `tcc` only in debug. Default: `msvc` on Windows, `clang` for web, `gcc` on Linux, or `tcc` for Linux debug builds if it is on `PATH` |
| `single_thread` | Web build without threads |

The build program rebuilds itself eagerly based on file timestamps.

## What the build checks and generates

`build.c` calls `build_default_everything` in `base.h`, which parses the program before it compiles it:

- Code rules are errors. Examples: a private function that is unused or called only once, an ignored result, recursion, a loop that cannot be proven to end. Files in `third_party/` are skipped.
- Shaders are written in C syntax inside `META(shader_code ...)`, and become HLSL or GLSL for the target.
- The app icon is an SVG, by default `src/base/placeholder_app_icon.svg`. To use your own, set `.icon_path` in the `Build_Options` passed to `build_default_everything`.

## Licences

All files in this repository are released into the public domain under the [Unlicense](LICENSE), **except** for these files:

| Path | Author | Licence | Conditions |
|---|---|---|---|
| `src/base/third_party/Inter/` (InterVariable.ttf, InterVariable-Italic.ttf) | The Inter Project Authors | [SIL Open Font License 1.1](src/base/third_party/Inter/LICENSE.txt) | The build embeds these fonts in each program. When you distribute a program, include the copyright notice and the licence text, for example as a text file or in an about screen. |
| `src/base/third_party/kb/kb_text_shape.h` | Jimmy Lefevre | [zlib](src/base/third_party/kb/LICENSE) | Keep the licence notice in source distributions. Mark changed versions as changed. Binary distributions have no conditions. |
| `src/base/slug/slug.c` | Eric Lengyel (original shaders), ported to C syntax in this repository | [MIT](src/base/slug/LICENSE) | A port of the Slug reference shaders. When you distribute a program, include the copyright notice and the MIT licence text. |
| `src/base/third_party/slug/` | Eric Lengyel | [MIT](src/base/third_party/slug/LICENSE-MIT), or [Apache 2.0](src/base/third_party/slug/LICENSE-APACHE) | The reference shaders, kept for reference only. Not compiled. See [LICENSE](src/base/third_party/slug/LICENSE) and [NOTICE](src/base/third_party/slug/NOTICE). |

Summary: a program built from this template contains code under the Unlicense, Inter (OFL 1.1), kb_text_shape (zlib), and Slug (MIT). To distribute it, include the Inter copyright notice and OFL text, and the Slug copyright notice and MIT text. These files are in `src/base/third_party/Inter/LICENSE.txt` and `src/base/slug/LICENSE`.

This summary is not legal advice.
