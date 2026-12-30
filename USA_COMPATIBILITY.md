# North American (USA) compatibility

# Current verified status (2026-12-30)

This section supersedes earlier status statements in the historical audit entries below.

- The USA base (`KTR-P-BD3E`, title ID `00040000001B8700`) and USA update (`KTR-U-BD3E`, title ID `0004000E001B8700`) are recognized by exact executable profiles.
- Complete base and update patch-profile tests pass, including IPS generation, IPS round-trip reconstruction, and modified/already-patched input rejection.
- Production-pipeline dry runs passed for both supplied USA inputs without `--allow-similar`.
- USA update CIA SHA-256: `4a8f834fa2f6f3cab246741da754eae3b530ad22faf690ca5f1f0d23337a3e57`. Extracted executable SHA-256: `7e58f876a531428b484a4a71bdca364413ce86c6bb63250ca375605e41f260f0`.
- Both USA IPS outputs target `/luma/titles/00040000001B8700/`; the update title ID is mapped to its application title ID.
- These results establish local software/profile validation only. They do not establish that the separate-title bootstrap is installable or that the merged NuMC3DS package works on physical Old 3DS hardware.
- Do not use the European title directory `000400000017CA00` for USA content. Do not use `--allow-similar` for the known USA profiles.

## Known USA inputs

The following original CIA files were supplied for compatibility investigation:

| Input | Title ID | Product code | CIA SHA-256 |
| --- | --- | --- | --- |
| Base game | `00040000001B8700` | `KTR-P-BD3E` | `a4e5972ee52adfc316606f6edba7d19228eba0fe9e828d9584acc752c876650b` |
| Official update | `0004000E001B8700` | `KTR-U-BD3E` | `4a8f834fa2f6f3cab246741da754eae3b530ad22faf690ca5f1f0d23337a3e57` |

The supplied CIA preflight reported valid IVFC integrity levels for both RomFS partitions. The base CIA reports version metadata separately from the update; the update reports CIA version 9408.

## Current status

**Historical status (superseded by the integration report below):** USA patch generation was not implemented at the time of this audit. The European profiles in `src/data/SignatureData.h` and `src/data/UpdatePatchData.h` contain executable signatures, expected original bytes, and layout assumptions specific to European builds. A matching title family or similar-looking disassembly is not sufficient to reuse those offsets safely.

The patcher now identifies the USA `BD3E` product-code suffix and stops with an explicit diagnostic before attempting European patch signatures. Unknown non-European regions are also rejected. Do not use `--allow-similar` as a substitute for a USA profile.

## Required work before enabling USA

1. Extract the USA base and update executables and extended headers from the original user-owned CIAs.
2. Record SHA-256 hashes for each `code.bin`, plus the relevant ExHeader and product metadata.
3. Build separate base and update signature profiles from those exact executables. Verify every patch anchor is unique and every expected-byte guard matches.
4. Check all patch targets, executable padding, BSS boundaries, branch destinations, heap layout, and injected payload capacity against each USA revision.
5. Add private-fixture tests for profile matching, IPS round trips, overlap detection, unknown revisions, and already-patched input rejection.
6. Validate bootstrap metadata and install behavior independently; do not assume a generated CIA is console-safe until checked.

No USA IPS or CIA is produced by this revision. European support remains unchanged.

## Executable signature audit (2026-12-30)

A masked-signature audit was run against the checked-in USA `code.bin` files using the same byte-mask comparison and four-byte scan alignment as `FindMatches` in `src/core/Signature.cpp`. For each signature, the scan also checked its expected original bytes with the profile's expected-byte mask.

| USA executable | Checked-in Git blob | EU signatures checked | Unique signature matches | Expected-byte guards passed |
| --- | --- | ---: | ---: | ---: |
| Base `code.bin` | `0b264d58cbdaa2c99106952ae9ff9229ad155eea` | 58 | 58 | 58 |
| Update `code.bin` | `0dd02244fcf24b7a885c8bfecb7679ca38694ac8` | 57 | 57 | 57 |

This is substantially stronger evidence than a title-family or partial-signature comparison: every current European profile anchor resolves exactly once in both checked-in USA executables, and every corresponding original-byte guard passes. The previous statement that only one base signature matched and no update signatures matched was incorrect; it came from an incomplete exact-byte-only scan that did not apply the profile masks. This masked audit supersedes that earlier result.

The USA extended headers were also inspected. Both have the expected 0x100000 text base and 0x40000 stack. Their executable layouts differ in size:

| Field | USA base | USA update |
| --- | ---: | ---: |
| Text size | `0x580214` | `0x818824` |
| RO size | `0xEBF34` | `0x10F464` |
| Data size | `0x83E4` | `0x10B70` |
| BSS size | `0x155EAC` | `0x1060C0` |

The second-stage audits below have now checked the additional structural requirements against both USA executables: segment layout, text padding, BSS boundaries, chunk-table references, branch relationships, and the container/worker/performance/overlay ABI guards. These checks pass for the supplied executable pair. The actual patch functions have not yet been executed end-to-end against the USA fixtures, and output/IPS round-trip tests remain outstanding. Both SMDH icon fixtures have since been added and validated; see the icon audit below.

**Historical status (superseded below):** the BD3E region gate was active at this audit stage.


## Which update should be used?

For the North American BD3E release, the correct source pair is the original USA base CIA and its matching official USA update CIA. The supplied USA update has title ID `0004000E001B8700`, product code `KTR-U-BD3E`, and CIA version `9408`. Do not replace it with the European update: the European profile targets a different executable revision and title family.

Using the correct USA update is necessary, but the current source still whitelists only the European v9.11.0 executable SHA-256 in `PatchUpdateGame`. The USA update now passes the separately audited signature, header-normalization, ABI, BSS/chunk-table, fixed-offset, branch, and payload-space checks documented below. It still needs its original SMDH icon fixture and end-to-end patch/IPS round-trip validation before the USA hash can be added to the supported update profile.

The USA update profile was not enabled at this audit stage; see the later integration report.## USA update second-stage audit (2026-12-30)

The checked-in USA update executable was also checked against deeper invariants in `PatchUpdateGame`, beyond the 57 signature matches above.

**Checks that passed:**

- All 13 named update anchors resolve uniquely.
- All 57 update patch signatures resolve uniquely, and all 57 expected-instruction guards pass.
- All 37 fixed-range SHA-256 ABI guards pass: 20 performance, 3 worker, and 14 overlay guards.
- ExHeader segment relationships and executable size are internally consistent. Text starts at `0x100000`; text size is `0x818824`; the 4 KiB-aligned text extent is `0x819000`. All 2,012 bytes between text end and aligned end are zero.
- The startup routine's two BSS boundary literals match the USA ExHeader.
- The chunk table pointer is `0xB161A8`, lies within BSS range `0xA39B70–0xB3FC30`, and its 57-entry allocation fits. Four consumer references plus the initializer literal account for the five aligned references to the table pointer.
- The native HID branch targets the matched accessory-status routine; the particle branch targets the matched particle-tick routine.
- The accessory initialization flag literal resolves into writable data.
- All fixed-offset instruction checks pass, including decompression flow, `CLayer::NextInt`, startup presentation values, nearby chunk rebuild dispatch, and overlay gates.
- Payload placement computes to performance address `0x918BC0`; the update payload ends at code offset `0x818E58`, inside the aligned text extent.

The USA update executable SHA-256 is `7e58f876a531428b484a4a71bdca364413ce86c6bb63250ca375605e41f260f0`, matching the extracted executable fingerprint (not the CIA file hash).

**Remaining blockers before enabling this profile:**

1. The update-specific header normalization in `PatchUpdateGame` clears ExHeader bytes `0x0E` and `0x0F` before hashing. Comparing the USA base and update headers after applying that exact normalization shows no remaining differences in the hashed `0x000–0x3FF` profile region. The earlier concern that the USA update profile hash differed was caused by omitting this update-specific normalization; it is not a blocker.
2. The update SMDH icon has since been checked and passes format and North American region-mask validation; see the icon audit below.
3. The Luma LayeredFS reservation is `0x114` bytes. The USA update's calculated remaining text padding after the update payload is `0x1A8` bytes, so the source's payload-space inequality is satisfied.
4. A private-fixture test must execute the complete patch function, generate the IPS, apply it to the original USA executable, and verify exact reconstruction and rejection of modified inputs.
5. The separate-title bootstrap CIA identity and installation path remain independent work; passing executable checks alone does not make a console-installable USA CIA.

This audit indicates that the USA update passes the executable-level structural, signature, ABI, branch, BSS, and payload-space checks inspected so far. It still does not enable USA patching: the icon check, complete patch-function execution, IPS round-trip tests, and separate-title bootstrap/install validation remain outstanding.


## USA base second-stage audit (2026-12-30)

The checked-in USA base executable was checked against the structural invariants in `PatchGame`.

**Checks that passed:**

- All 58 base patch signatures resolve uniquely and all 58 expected-byte guards pass.
- The USA base `code.bin` SHA-256 matches the recorded USA base executable fingerprint.
- The normalized ExHeader system profile matches the accepted profile hash.
- Segment layout and executable size are consistent: text address `0x100000`, text size `0x580214`, aligned text extent `0x581000`, RO address `0x681000`, RO size `0xEBF34`, data address `0x76D000`, and data size `0x83E4`.
- The 3,564 bytes of text padding are zero-filled. The startup BSS boundary instructions match the USA ExHeader, with BSS spanning `0x7753E4–0x8CB290`.
- All six chunk-table consumers resolve to the same BSS pointer `0x8911C8`; all six aligned references to that pointer are accounted for by the profile.
- The pickup hook's continuation branch resolves to its expected next instruction. The particle tick branch targets the routine associated with the unique pickup loop, and its stack-frame guard is consistent.
- All six container-cancel routine hash guards pass: action handler, callback, dispatch, and all three derived callbacks.
- The base hook layout leaves `0xC50` bytes of aligned text padding after its hooks, exceeding the `0x114`-byte Luma LayeredFS reservation.

**Remaining blockers:** the base icon file was not included in the checked-in fixture, so the SMDH format and platform-flags check is unverified. The complete C++ patch function has not yet been executed against the USA fixture, and its output/IPS round trip has not been tested. The pipeline's BD3E region gate is still active.

The base executable is therefore a strong profile candidate, but this audit does not yet authorize generating or installing a USA CIA.


## USA SMDH icon audit (2026-12-30)

The original ExeFS icon sections were extracted from the supplied USA base and update executables and checked into the repository:

| Fixture | Path | Size | SHA-256 |
| --- | --- | ---: | --- |
| Base | `testing_files/base/USA_base_icon.bin` | 14,016 bytes | `0365a29ab9780eda57903c63576890d933540b01c5d9274c28f97a5462426f02` |
| Update | `testing_files/update/USA_update_icon.bin` | 14,016 bytes | `ff156583a012c962475909b01daadec5c356afa634a36f4c80a19bc4817b15972` |

Both fixtures have the expected SMDH size (`0x36C0`) and magic (`SMDH`). Both report SMDH version 0, region-lockout mask `0x00000002` (North America), zero match-maker identifiers, zero flags, EULA version 0, and StreetPass ID `0x000011C1`. The SHA-256 values match the ExeFS icon-section hashes recorded during extraction.

This closes the missing-icon fixture and SMDH header/region-mask audit items. It does not establish that the complete USA patch functions work or that a generated CIA is installable. The BD3E region gate remained active at this audit stage; later end-to-end tests are recorded below.


## End-to-end test harness added (2026-12-30)

A dedicated optional CMake test target, `usaBaseProfileTests`, has been added. It loads the private USA base fixture files (`code.bin`, `exheader.bin`, and `USA_base_icon.bin`), invokes the complete `PatchGame` function using the guarded similar-profile path, generates an IPS, and verifies that applying the IPS exactly reconstructs the patched executable. It also checks that already-patched input and a modified signature target are rejected.

To run it in a local source checkout:

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DMC3DS_USA_BASE_FIXTURE=/path/to/testing_files/base
cmake --build build --target usaBaseProfileTests
ctest --test-dir build -R usaBasePatchProfile --output-on-failure
```

**This test has been added but has not yet been built or executed.** Its existence is not evidence that the patch function passes. It deliberately does not change the runtime BD3E gate or declare the USA base profile supported.

The update path has a separate hard blocker in `PatchUpdateGame`: it currently requires the exact European update executable hash before any signature or structural checks. The USA update hash must not be admitted until a corresponding update-profile test exercises the full function and validates the generated IPS. The base test does not cover the update, bootstrap CIA metadata, title identity, or installation.

---

## USA integration progress report (2026-12-30)

This section supersedes earlier status statements where subsequent tests
have completed additional validation. It does not imply hardware validation.

### 1. USA base identification

The selected base CIA is:

`~/Downloads/MC_N3DS.cia`

Verified CIA metadata:

- Product code: `KTR-P-BD3E`
- Title ID: `00040000001B8700`
- CIA SHA-256:
  `e6f65604a23bbcc8dda0db1d284262448b6240d5c99919eab09bc50cd8e9b0e4`

Extracted base executable:

- SHA-256:
  `a4e5972ee52adfc316606f6edba7d19228eba0fe9e828d9584acc752c876650b`
- Matches `testedCodeHash` in `src/patching/Patches.h`.

The USA base executable is therefore recognized by its exact fingerprint.
The complete base patch test was changed to call `PatchGame` with
`allowSimilar=false` and passed.

### 2. USA base pipeline integration

Updated `src/app/Pipeline.cpp`:

- USA base recognition no longer requires `--allow-similar`.
- The USA base region gate recognizes `KTR-P-BD3E`.
- Unknown executable fingerprints remain subject to the normal
  `PatchGame` rejection unless the user explicitly enables
  `--allow-similar`.
- The separate USA update recognition condition remains unchanged.

The following command completed successfully without `--allow-similar`:

`./build/mc3ds-patcher "$HOME/Downloads/MC_N3DS.cia" --tools-dir "$HOME/MC-O3DS-Test/tools" --dry-run`

The patcher reported:

- Profile: tested executable
- Control mode: l-circle-pad
- Patched executable SHA-256:
  `a1c746e9efbf8bd8d26deb5abe33e1944c9cfd579f8233239536d0166e3b5740`
- Dry run passed; no replacement files were written.

### 3. Automated test status

A full CMake build completed successfully.

All four CTest tests passed:

1. `runtimeControlSettings`
2. `extendedSettings`
3. `usaUpdateCandidateProfile`
4. `usaBasePatchProfile`

The USA base test verifies:

- Complete patch-function execution.
- IPS generation and round-trip reconstruction.
- Expected output changes.
- Rejection of already-patched executable input.
- Rejection when a guarded signature is modified.
- Exact USA base fingerprint recognition without `--allow-similar`.

The USA update candidate test verifies its exact executable fingerprint,
structural checks, IPS generation, round-trip reconstruction, and
modified-input rejection.

These are executable-level and software tests, not console tests.

### 4. USA update executable

The checked-in USA update fixture is:

`testing_files/update/code.bin`

Its SHA-256 is:

`7e58f876a531428b484a4a71bdca364413ce86c6bb63250ca375605e41f260f0`

This matches `usaUpdateOriginalCodeHash` in
`src/patching/UpdatePatches.cpp` / `src/patching/Patches.h`.

The update candidate profile test passes.

The previously inspected `Update - Minecraft - New Nintendo 3DS Edition.legit.cia`
was identified by the patcher as a European v9.11.0 update, not the USA
update. It must not be used as the USA compatibility input.

A verified USA update CIA still needs to be supplied and tested through
the complete production pipeline.

### 5. NuMC3DS community build

The NuMC3DS submodule build completed successfully on macOS.

Build location:

`community/numc3ds/build/out/00040000001B8700/`

Produced files include:

- `code.ips`
- `romfs/`
- `romfs/numc3ds/native.bin`

The community IPS and ROMFS have not yet been merged with a USA
compatibility IPS.

### 6. Separate-title package design

The packager is:

`Minecraft3DS-O3DS-Patcher/tools/package_numc3ds.py`

It targets the separate Old 3DS title:

`000400000F4D434F`

It requires:

- Original USA 1.9.19 update `code.bin`.
- Compatibility IPS generated by the USA patcher.
- NuMC3DS community build directory.

The packager verifies the original update executable against:

`7e58f876a531428b484a4a71bdca364413ce86c6bb63250ca375605e41f260f0`

It merges the compatibility IPS and community IPS, rejects conflicting
byte writes, applies the merged writes to the original executable, and
stages the result under:

`luma/titles/000400000F4D434F/`

It also copies the community ROMFS and writes `PACKAGE-INFO.txt`.

The packager has not yet been run with a real USA compatibility IPS.
Its output and merged executable have therefore not yet been validated.

### 7. Remaining work

- Obtain and verify the correct USA update CIA.
- Run the USA update through the production patcher without
  `--allow-similar`.
- Generate its compatibility IPS.
- Verify the update's separate-title bootstrap/install metadata.
- Run the NuMC3DS IPS merger against the verified USA update executable.
- Confirm the merged IPS round trip and inspect the resulting package.
- Update stale CLI help and documentation that still describe the USA
  base as experimental or reference the European Luma title ID.
- Validate the complete installation on an original 3DS with Luma.

### Current safety boundary

No experimental CIA has been declared install-ready.
No merged USA community package has been validated on hardware.
The successful USA base dry run does not establish that the USA update
or complete separate-title installation works.
