# Minecraft Old 3DS Patcher

[Discord Server](https://discord.gg/6FCyzkDvX3)

This patcher makes a Luma `code.ips` file for Minecraft: New Nintendo 3DS Edition. It adds Old 3DS controls and memory changes, with in-game control, camera and visual settings for the update.

**New to this? Start with the [beginner guide](NOOB_GUIDE.md).** The [detailed setup guide](GUIDE.md) covers PC commands, source builds and release packaging.

You need your own original Minecraft base CIA and a console with CFW. The documented European BD3P and North American BD3E base/update executable profiles are supported by the PC IPS patcher. USA bootstrap/install compatibility has separate requirements; check [USA compatibility](USA_COMPATIBILITY.md) before installing anything. No game files, keys, or seeds are included.

Prefer a window? Run `mc3ds-gui.py` with Python and PySide6. The GUI walks through both the first-time CIA setup and later IPS updates. See the [GUI steps](GUIDE.md#use-the-gui) to get it running.

If your compatible European bootstrap update is installed, download the single `code.ips` asset from [Releases](https://github.com/s4ammy/3DSMinecraft/releases). Copy it to `/luma/titles/000400000017CA00/` with Luma game patching enabled. Keep the bootstrap titles installed. Later patch changes only need a new `code.ips`, not another FBI installation.

The release IPS includes all four input modes, including ABXY camera, in the dedicated **Mod Settings** menu. It includes customizable bindings, camera and touch controls, overlay and visual settings, and chunk/render-distance settings. No separate control-mode or overlay IPS is needed. This asset requires update v9.11.0; it does not support base-only installations.

The PC patcher still generates the earlier **Options > Controls** update payload and the two base-only control profiles. Use it for bootstrap CIA creation, then install the downloaded release IPS for the latest native menu and chunk settings. See the [setup guide](GUIDE.md#make-the-luma-patch).

The PC patcher recognizes the documented European BD3P profiles and exact North American BD3E base and v1.9.19 update executable profiles. Both USA profiles pass complete local patch/IPS round-trip tests and production-pipeline dry runs without `--allow-similar`. This is software validation, not confirmation of bootstrap installation or physical Old 3DS operation. Use the matching USA base/update pair; the USA update is CIA version 9408 and is not interchangeable with the European v9.11.0 update. USA Luma IPS files belong in `/luma/titles/00040000001B8700/`; European files belong in `/luma/titles/000400000017CA00/`. The patcher reports the detected destination. See [USA compatibility](USA_COMPATIBILITY.md).

The current controls revision adds persistent per-mode gameplay/menu button bindings, button chords, unbinding, and reset-to-defaults to the native update settings page. It preserves the existing performance patches and bootstrap layout. The base-only settings UI and physical Circle Pad Pro validation are not included in this revision. See [controls](INPUTS_EXPLAINED.md).

Version 0.4.19 includes the compact native settings UI, rendering fast paths and the latest stability fixes. User hardware testing confirms startup and settings navigation. The build remains experimental, with broader hardware and long-session testing outstanding. See [validation](PERFORMANCE.md#v0419-validation) and [crash investigations and resolutions](docs/crashes/README.md).

It retains v0.4.18's reduction of about 2.8 MiB in chunk-builder scratch reservations. This is memory headroom, not a proven FPS gain. See [chunk-builder validation](PERFORMANCE.md#v0418-chunk-builder-memory-headroom) and [allocation limits](docs/crashes/graphics-allocation.md).

For more detail, see [compatibility and tested hashes](COMPATIBILITY.md), [controls](INPUTS_EXPLAINED.md), [included patches](PATCHES.md), [performance results](PERFORMANCE.md), and [overlay details](DEBUG_OVERLAY.md). Source builds and release packaging are covered in the [guide](GUIDE.md#build-from-source).

## Source layout

The host patcher and the ARM code injected into the game are kept separate:

```text
src/
    app/           CLI entry point and CIA/IPS pipeline
    core/          Binary I/O, platform helpers and signature matching
    patching/      Patch selection, guards and installation
    data/          Embedded payload bytes, signatures and bootstrap data
patches/
    controls/      Input modes, bindings, saved settings and touch stick
    ui/            Native settings controls, prompts and menu hooks
    overlay/       In-game diagnostics and metrics
    rendering/     Visual settings, textures and rendering fast paths
    world/         Chunk, block, lighting and item-pickup patches
    performance/   Shared performance, allocation and worker hooks
    experimental/  Research candidates not enabled by the release
docs/
    crashes/       Incident causes, resolutions, evidence and open questions
```

Payload builders and ARM regression checks live in `scripts/`; host-side tests live in `tests/`. Regenerate embedded payload headers with their builders rather than editing the byte arrays in `src/data/`. Build instructions and script entry points are unchanged.

The patcher is [MIT licensed](LICENSE). See [dependencies and notices](THIRD_PARTY.md). This project is not affiliated with Mojang, Microsoft, or Nintendo.
