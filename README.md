# dos-snake

A Snake game for DOS. Renders directly into VGA mode 0x13 (320x200, 256
colors) under DJGPP protected mode, with a built-in GDB stub for debugging
(see the `.vscode` tasks).

## Build

Requires CMake, Ninja and a DJGPP toolchain file passed via
`CMAKE_TOOLCHAIN_FILE`:

    cmake -B build -DCMAKE_TOOLCHAIN_FILE=/path/to/toolchain-djgpp.cmake
    cmake --build build

There are two build directories for the two VS Code launch configurations:

- `build/` (Debug): contains the GDB stub, so the game prints
  "Waiting for debugger..." and halts until GDB connects to `localhost:5123`.
  Use the "DOS debug target" configuration.
- `build-release/` (Release, `NDEBUG`): the stub is compiled out and the game
  starts immediately. Use the "DOS run target (Release)" configuration, or
  build it manually with:

      cmake -B build-release -DCMAKE_TOOLCHAIN_FILE=/path/to/toolchain-djgpp.cmake -DCMAKE_BUILD_TYPE=Release
      cmake --build build-release

## Font

`src/font16x16.h` is a generated 16x16 bitmap font (ASCII 32..127), rendered
from a system TTF. Regenerate it with:

    python tools/gen_font.py [font_path] [size]

## License

BSD 2-Clause. Based on
[dos-dev-template](https://github.com/badlogic/dos-dev-template)
by Mario Zechner. See [LICENSE](LICENSE).