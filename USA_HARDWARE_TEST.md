# Experimental USA base hardware test

This is the current route for preparing a **base-only** Original 3DS test CIA. USA update support is not ready. The USA base profile has fixture-level patch and IPS round-trip coverage, but it has not yet been validated on hardware.

## 1. Build the USA patcher on macOS

Install the build dependencies:

```bash
brew install cmake openssl@3
```

Clone and build:

```bash
git clone https://github.com/ByteOSDev/3DSMinecraft-USA.git
cd 3DSMinecraft-USA
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)"
cmake --build build --target mc3ds-patcher --parallel 2
```

Make sure a local `ctrtool` executable is in a tools folder. The folder passed to `--tools-dir` must contain a file named `ctrtool`.

## 2. Export the patched USA base components

Use your own dumped USA base CIA. This command does not modify the source CIA:

```bash
./build/mc3ds-patcher "/path/to/your/USA-base.cia" \
  --allow-similar --export-components \
  --tools-dir "$HOME/bin" \
  --output "$HOME/Desktop/MC3DS-USA-export"
```

The output folder should contain:

- `code.bin` — patched executable
- `exheader.bin` — patched extended header
- `icon.bin` — patched SMDH
- `romfs.bin` — original RomFS, unchanged
- `code.ips` and `report.txt` — patch and audit report

`--allow-similar` is required because this is an experimental USA profile. It does not bypass the guarded signature and ExHeader checks. The CLI only permits this experimental route for the USA base title, not the USA update.

## 3. Build the separate Old 3DS title CIA

Clone the desktop builder if you have not already:

```bash
git clone https://github.com/ByteOSDev/Minecraft3DS-O3DS-Patcher.git
cd Minecraft3DS-O3DS-Patcher
```

Run the packaging tool, adjusting the source CIA and tools paths:

```bash
python3 tools/build_cia.py --kind base \
  --source-cia "/path/to/your/USA-base.cia" \
  --code "$HOME/Desktop/MC3DS-USA-export/code.bin" \
  --exheader "$HOME/Desktop/MC3DS-USA-export/exheader.bin" \
  --romfs "$HOME/Desktop/MC3DS-USA-export/romfs.bin" \
  --icon "$HOME/Desktop/MC3DS-USA-export/icon.bin" \
  --makerom "$HOME/bin/makerom" \
  --ctrtool "$HOME/bin/ctrtool" \
  --output "$HOME/Desktop/Minecraft-Old-3DS-Edition.cia"
```

The builder refuses to overwrite an existing output and checks the rebuilt CIA's title IDs, ExHeader identity, and extracted code/icon/RomFS hashes. The intended base title ID is `000400000F4D434F`.

## 4. Before installing

- Confirm the output file was created and the builder printed `Verified separate-title CIA`.
- Confirm the title ID is `000400000F4D434F`.
- Check that this title ID is not already installed.
- Keep the original retail CIA and existing save data untouched.
- Do not install an update CIA yet; the USA update profile remains experimental and has not passed its complete test.

## 5. Hardware test

Install the base CIA using your usual homebrew title manager. Test first launch, title-screen entry, a new world, ordinary gameplay, returning to the HOME Menu, and relaunching. If the system reports a crash, save the Luma crash dump and note the exact on-screen error. A successful CIA extraction/metadata check is not proof of hardware compatibility.

## Status

This is an experimental base-only test path, not a stable release. The USA update and the in-game configurable-controls payload are not included in this hardware test. Do not distribute the resulting CIA or extracted game content.
