# Shrapneloid

An Arkanoid-inspired brick breaker where blocks break into shrapnel that you catch to score points. Written in C++23
with [raylib](https://www.raylib.com).

![Gameplay of the first level](docs/gameplay.gif)

Each piece of shrapnel you catch chips a pixel off your paddle. Blocks also drop various power-ups you can catch.

There are three levels. Beat them all to set a high score and a best time, which are kept until you close the game.

## Controls

| | |
|---|---|
| Mouse, or Left and Right | Move the paddle |
| Click, or Space | Launch the balls |
| Escape | Pause |
| F1 | Cheat to complete the level |

F1 also works in release builds, for convenience. Using it means that playthrough can't set records.

## Building

### Windows

Open the folder in Visual Studio 2022 with the "Desktop development with C++" workload installed for vcpkg, pick the `release-windows` preset, and run `shrapneloid.exe`. vcpkg builds raylib and Catch2 the first time.

### Linux

This was developed and tested primarily on Linux. You need CMake 3.25 or later, Ninja, a recent clang (tested with 23), and [vcpkg](https://github.com/microsoft/vcpkg), with `VCPKG_ROOT` set to where it's installed. vcpkg builds raylib and Catch2 the first time. It may ask you to install a few X11 and OpenGL development packages.

```sh
cmake --preset release-linux
cmake --build build/release-linux
./build/release-linux/shrapneloid
```

Run the program from the root of the repository, because it loads `data/` from there.

## Exploring the code.

For the engine, I'd start at src/engine/engine.h. For the gameplay, src/game/states/gameplay.cpp update function is a good place to start.

## Credits

- Font: [Staatliches](https://github.com/googlefonts/staatliches), under the SIL Open Font License.
- Music: "Syzygy" (title screen) and "The Delusion of Illusion" (levels) by [Nihilore](https://www.nihilore.com),
  under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Trimmed, made quieter and converted to OGG.
- Sounds: From [Kenney](https://kenney.nl), under CC0.
- Libraries: [raylib](https://www.raylib.com) and [Catch2](https://github.com/catchorg/Catch2).
