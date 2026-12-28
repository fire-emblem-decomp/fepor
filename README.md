# Fire Emblem: Path of Radiance (PC port and decompilation)

- [What it is](#what-it-is)
- [Getting started](#getting-started)
  - [Pre-built releases](#pre-built-releases)
  - [Building from source - Windows](#building-from-source---windows)
  - [Building from source - Linux](#building-from-source---linux)
  - [Building from source - WSL](#building-from-source---wsl)
- [Running the game](#running-the-game)
- [Modding](#modding)
  - [Texture packs](#texture-packs)
  - [Custom code and disc mods](#custom-code-and-disc-mods)
- [Rebuilding the GameCube DOL](#rebuilding-the-gamecube-dol)
- [Licence and credits](#licence-and-credits)

## What it is

A 100% matching decompilation of *Fire Emblem: Path of Radiance* for the GameCube, plus a native PC port for Windows and Linux.

The port compiles the decompiled C/C++ source directly against [Aurora](https://github.com/encounter/aurora) (WebGPU and SDL3). Everything the port adds is optional and sits in the in-game **PC Settings** menu (under Options, the map menu or the File Menu) and the **F1** menu:

- **Display** - widescreen (with edge HUD and zoomed background options), resolution scaling, 4x MSAA and camera frame interpolation up to 240 Hz
- **Speed** - hold A for 2x speed, skip battles or the enemy phase with Start, battle and map speed multipliers, fast transitions and instant text
- **Controls** - full keyboard and controller remapping with automatic button icons (GameCube, Xbox, PlayStation, Switch or keyboard)
- **Audio and saves** - separate master, music and sound effects volume, plus Dolphin-compatible `.gci` saves stored beside the executable
- **Texture packs** - Dolphin-format PNG and DDS texture loading and dumping

Supported version:

- **`GFEP01`** - PAL (Europe), Rev 0, 5 languages (English, German, French, Spanish, Italian)

No copyrighted game files or DOL data are in this repo or in any pre-built release. You need your own `GFEP01` disc image (`.iso`, `.rvz` or `.nkit.iso`) to play.

## Getting started

### Pre-built releases

If you just want to play, grab the latest Windows (`.zip`) or Linux (`.tar.gz`) build from [Releases](https://github.com/fire-emblem-decomp/fepor/releases), extract it, double-click `fepor.exe` (or `fepor`) and pick your `GFEP01` disc image when asked.

The Linux build is compiled on Ubuntu 24.04 and needs glibc 2.39 or newer (Ubuntu 24.04+, Debian 13+, Fedora 40+, Arch) - older distros such as Ubuntu 22.04 or Debian 12 should build from source.

### Building from source - Windows

You'll need Visual Studio 2022 or Build Tools for Visual Studio with the **Desktop development with C++** (x64) workload (including C++ CMake tools), plus Git and Python 3. You don't need an ISO to build - CMake fetches Dawn and SDL3 on the first configure and generates the empty data schema automatically.

Open an **x64 Native Tools Command Prompt for VS** in the repo folder and run:

```bat
git clone https://github.com/encounter/aurora extern\aurora
cmake -S port -B port\build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl
cmake --build port\build
```

The finished binary is `port\build\fepor.exe`, with its runtime DLLs copied beside it automatically. Pass `-DAURORA_DIR=<path>` to CMake if you already have Aurora checked out somewhere else.

### Building from source - Linux

Needs GCC (`g++`), CMake 3.25+, [Ninja](https://github.com/ninja-build/ninja), `pkg-config`, Python 3, Git, Vulkan drivers for your GPU and the X11 dev headers.

On Debian or Ubuntu:

```bash
sudo apt install gcc g++ cmake ninja-build pkg-config python3 git \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev \
  libxi-dev libxss-dev libxtst-dev libxkbcommon-dev libvulkan1
```

Then clone Aurora and build:

```bash
git clone https://github.com/encounter/aurora extern/aurora
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build port/build
```

The finished binary is `port/build/fepor`.

### Building from source - WSL

Pick whichever side you want the binary to run on:

- **Windows `.exe` from WSL** - `tools/port_build.sh` syncs the repo to `C:\Users\<you>\fepor-port\port\` and builds with your Windows Visual Studio / Build Tools installation automatically (override with `FEPOR_WIN_DIR` or `FEPOR_VS_DIR` if needed):

  ```bash
  git clone https://github.com/encounter/aurora extern/aurora
  tools/port_build.sh build
  ```

  The finished executable is `C:\Users\<you>\fepor-port\port\port\build\fepor.exe`.

- **Linux binary inside WSL** - follow the [Linux](#building-from-source---linux) steps above. Runs under WSLg if Vulkan passthrough works on your setup, and is also handy for the GameCube decomp build.

## Running the game

Double-click `fepor.exe` (or `fepor` on Linux) to start. The port looks for your `GFEP01` disc image in this order:

1. The path saved in `user/iso.txt` from a previous run
2. A disc image placed beside the executable, in `orig/GFEP01/` or in `user/`
3. A file picker dialog - pick your `GFEP01` disc image once and the path is saved to `user/iso.txt` for next time (you can also drag and drop a disc image onto `fepor.exe`)

ISO, RVZ and NKit ISO all work - an uncompressed ISO loads fastest because the port reads files straight from it without unpacking.

To launch from a terminal with a specific disc image, pass `--iso`.

On Linux or WSL:

```bash
./port/build/fepor --iso /path/to/GFEP01.iso
```

On Windows:

```bat
port\build\fepor.exe --iso C:\path\to\GFEP01.iso
```

- **F1**, or Back on a controller, opens Controls, Textures and Help
- **PC Settings** (in Options, the map menu or the File Menu) holds display, speed and audio settings
- Saves (`.gci`), `options.json`, `input.json`, `textures/` and `options.txt` (every option explained) live in `user/` beside the executable (override with `FEPOR_USER_DIR`)
- Run `fepor --list-options` for every CLI option, and pass `--set name=value` to override one for a single run

## Modding

### Texture packs

Aurora loads Dolphin-format texture packs (PNG or DDS, including higher-resolution packs and subfolders) with no rebuild needed.

**Using a pack**

1. Put the pack files in `user/textures/` beside `options.json`.
2. Turn on **Texture Pack** in **PC Settings** or the **F1 -> Textures** tab.

It applies straight away. If you add or edit files whilst the game is running, hit **Read Folder Again** on the **F1 -> Textures** tab to reload them.

**Making your own pack**

1. Turn on **Texture Dump** in **PC Settings** (or launch with `--set graphics.texture_dump=1`) and restart.
2. Play through the screens or maps whose textures you want to edit, then close the game cleanly - dumped DDS files are moved to `user/texture_dump/` on exit, named `tex1_{w}x{h}_{texhash}[_{tluthash}]_{fmt}.dds`.
3. Paint over a copy, save as PNG or DDS with the same filename (apart from the extension), and drop it in `user/textures/`. Higher resolutions work automatically.
4. Turn **Texture Dump** off and **Texture Pack** on.

### Custom code and disc mods

Because the full game is decompiled to C/C++, you can change gameplay, menus or port behaviour directly in source:

- Game code lives in `src/game/` across 18 folders by subject (`battle/`, `unit/`, `item/`, `map/`, `bases/`, `menu/`, `script/`, `event/`, `ai/`, `gfx/`, `model/`, `text/`, `sound/`, `screen/`, `save/`, `widget/`, `system/`, `debug/`).
- Port code and options live in `port/src/host/`.
- [docs/port-overview.md](docs/port-overview.md) maps out the folders and explains how a frame runs.

Rebuild the PC port after editing with `cmake --build port/build`.

To build a modded GameCube `main.dol` (for Dolphin or console hardware), pass `--non-matching`:

```bash
python3 configure.py --non-matching
ninja
```

For disc-level mods (patched ISOs that edit maps, scripts or data tables): the port verifies the unpatched `GFEP01` `main.dol` (SHA-1 `1cf18d42d52c745d533715895c3a6649802324e9`) at startup to load static tables. Patched ISOs that only modify disc files work directly with `--iso`. If a mod also patched `main.dol`, pass your unpatched `main.dol` alongside it with `--dol /path/to/main.dol`.

## Rebuilding the GameCube DOL

All 9,342 functions match the original `GFEP01` binary byte-for-byte. You only need this if you're verifying the decompilation or building a GameCube `main.dol`.

Dependencies: Python 3 and [Ninja](https://github.com/ninja-build/ninja). On Linux and WSL, [wibo](https://github.com/decompals/wibo) runs the Metrowerks compilers and is downloaded automatically.

1. Put your `GFEP01` disc image (ISO, RVZ or NKit ISO) in `orig/GFEP01/`.
2. Run `python3 configure.py` then `ninja`.

A good build ends with `build/GFEP01/main.dol: OK`. After the first build, `main.dol` is extracted to `orig/GFEP01/sys/`, so you can delete the disc image from `orig/GFEP01/` if you need the space.

Use [objdiff](https://github.com/encounter/objdiff) on the repo folder to diff objects (`configure.py` writes `objdiff.json`). Under WSL, run the Linux build of objdiff inside WSL so it sees file changes. See [docs/decomp-workflow.md](docs/decomp-workflow.md) for the matching workflow.

## Licence and credits

Source code in this repo is released under [CC0 1.0](LICENSE.md). Borrowed library sources and their licences are listed in [SOURCES.md](SOURCES.md), and third-party libraries bundled in pre-built releases are listed in [THIRD_PARTY.md](THIRD_PARTY.md).

Built with [Aurora](https://github.com/encounter/aurora), [decomp-toolkit](https://github.com/encounter/decomp-toolkit) and [dtk-template](https://github.com/encounter/dtk-template).
