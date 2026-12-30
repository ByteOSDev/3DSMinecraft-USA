# USA Old 3DS hardware test path

## Current validation

- USA base profile: fixture structural checks and IPS round-trip pass.
- USA 1.9.19 update profile: exact executable fingerprint, structural guards, and IPS round-trip pass.
- NuMC3DS 1.10 source: pinned to upstream build b2333 as a Git submodule.
- Separate-title CIA packaging: implemented in the companion desktop repository, but not yet verified against complete real USA CIA components.
- No CIA from this project has been installed or tested on an Original 3DS.

## 1. Build the USA patcher on macOS

Install build dependencies:

```bash
brew install cmake openssl@3
```

Clone/update and build:

```bash
git clone https://github.com/ByteOSDev/3DSMinecraft-USA.git
cd 3DSMinecraft-USA
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)" -DMC3DS_FETCH_TOOLS=ON
cmake --build build --target mc3ds-patcher --parallel 2
```

## 2. Export patched USA base and update components

Use your own dumped USA base and USA 1.9.19 update CIAs. These commands do not modify the source CIAs.

Base:

```bash
./build/mc3ds-patcher "/path/to/USA-base.cia" \
  --allow-similar --export-components \
  --tools-dir ./build/tools \
  --output "$HOME/Desktop/MC3DS-USA-base-export"
```

USA 1.9.19 update:

```bash
./build/mc3ds-patcher "/path/to/USA-update-1.9.19.cia" \
  --export-components \
  --tools-dir ./build/tools \
  --output "$HOME/Desktop/MC3DS-USA-update-export"
```

The update is accepted only when its executable SHA-256 matches the pinned USA 1.9.19 profile and its structural guards pass. Other update revisions are rejected. The USA update profile omits the European-only configurable-controls payload.

Each export should contain `code.bin`, `exheader.bin`, `icon.bin`, `romfs.bin`, `code.ips`, and `report.txt`.

## 3. Build the separate-title CIAs

In the companion [Minecraft3DS-O3DS-Patcher](https://github.com/ByteOSDev/Minecraft3DS-O3DS-Patcher) checkout, use `tools/build_cia.py` with `--kind base` and `--kind update`. The exact commands and required local inputs are in its [CIA builder guide](https://github.com/ByteOSDev/Minecraft3DS-O3DS-Patcher/blob/main/docs/CIA_BUILD.md).

The intended identities are:

- Base: `000400000F4D434F`
- Update: `0004000E0F4D434F`

The builder performs metadata and extracted-content checks, but a successful build is not yet proof of installability. Do not treat a CIA as hardware-ready until its verification output has been reviewed.

## 4. Build and stage the 1.10 community update

The `community/numc3ds` submodule is pinned to NuMC3DS build b2333. It builds an Old-3DS Luma IPS and ROMFS for the USA 1.9.19 update.

```bash
cd community/numc3ds
python3 -m venv .venv
.venv/bin/python -m pip install pyelftools
make PYTHON=.venv/bin/python BUILD_NUMBER=2333 BASE_CODE="/path/to/original-USA-update/code.bin"
```

Then, from the companion desktop patcher checkout:

```bash
python3 tools/package_numc3ds.py \
  --base-code "/path/to/original-USA-update/code.bin" \
  --compat-ips "/path/to/MC3DS-USA-update-export/code.ips" \
  --community-build "/path/to/3DSMinecraft-USA/community/numc3ds/build/out/00040000001B8700" \
  --output "build/numc3ds-1.10-old3ds"
```

The packager requires the exact USA 1.9.19 executable and merges the compatibility and NuMC3DS IPS patches only when their writes do not conflict. It stages the community ROMFS under `luma/titles/000400000F4D434F/`, the separate Old 3DS application title ID. If the merge reports a conflict, stop; do not concatenate the IPS files or guess which patch should win.

## 5. Hardware test order

After the separate-title CIA output has passed all local verification:

1. Back up existing saves and keep the retail title untouched.
2. Test the separate base CIA alone first.
3. Test the matching separate USA 1.9.19 update CIA.
4. Test NuMC3DS 1.10 last, using a separate test world.
5. Test HOME-menu suspend/resume only after normal gameplay works.

Keep 1.10 test worlds separate from 1.9 worlds; newer world data may not load correctly in the older version. If the console reports a crash, save the Luma crash dump and note the exact on-screen error.

Do not distribute CIAs, decrypted game executables, or copyrighted game assets.
