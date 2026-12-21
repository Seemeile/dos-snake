# dos-snake

A Snake game for DOS. Renders directly into VGA mode 0x13 (320x200, 256
colors) under DJGPP protected mode, with a built-in GDB stub for debugging
(see the `.vscode` tasks).

## Build

Requires CMake, Ninja and a DJGPP toolchain file passed via
`CMAKE_TOOLCHAIN_FILE`:

    cmake -B build -DCMAKE_TOOLCHAIN_FILE=/path/to/toolchain-djgpp.cmake
    cmake --build build

## Font

`src/font16x16.h` is a generated 16x16 bitmap font (ASCII 32..127), rendered
from a system TTF. Regenerate it with:

    python tools/gen_font.py [font_path] [size]

## License

BSD 2-Clause. Based on
[dos-dev-template](https://github.com/badlogic/dos-dev-template)
by Mario Zechner. See [LICENSE](LICENSE).