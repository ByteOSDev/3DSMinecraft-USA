# North American (USA) compatibility

## Known USA inputs

The following original CIA files were supplied for compatibility investigation:

| Input | Title ID | Product code | CIA SHA-256 |
| --- | --- | --- | --- |
| Base game | `00040000001B8700` | `KTR-P-BD3E` | `a4e5972ee52adfc316606f6edba7d19228eba0fe9e828d9584acc752c876650b` |
| Official update | `0004000E001B8700` | `KTR-U-BD3E` | `7e58f876a531428b484a4a71bdca364413ce86c6bb63250ca375605e41f260f0` |

The supplied CIA preflight reported valid IVFC integrity levels for both RomFS partitions. The base CIA reports version metadata separately from the update; the update reports CIA version 9408.

## Current status

**USA patch generation is not implemented yet.** The European profiles in `src/data/SignatureData.h` and `src/data/UpdatePatchData.h` contain executable signatures, expected original bytes, and layout assumptions specific to European builds. A matching title family or similar-looking disassembly is not sufficient to reuse those offsets safely.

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
| Text size | `0x57F2B4` | `0x818164` |
| RO size | `0xEC054` | `0x10F404` |
| Data size | `0x83E4` | `0x10BD0` |
| BSS size | `0x155D2C` | `0x105F40` |

Matching all anchors and guards does not, by itself, prove the complete patcher can safely patch these inputs. The patch engine has additional requirements: normalized ExHeader profile hash, segment layout consistency, zero-filled text padding and sufficient payload room, BSS/chunk-table relationships, branch continuation targets, pickup-loop relationships, and all cross-reference invariants. Those checks still need to be run against both USA files through the actual patch engine before the USA region gate is removed.

**Current runtime status remains unchanged:** USA patch generation is still deliberately disabled until the complete engine checks and automated output/IPS round-trip tests pass for both base and update. Do not remove the region guard based only on this signature audit, and do not install an experimental CIA.


## Which update should be used?

For the North American BD3E release, the correct source pair is the original USA base CIA and its matching official USA update CIA. The supplied USA update has title ID `0004000E001B8700`, product code `KTR-U-BD3E`, and CIA version `9408`. Do not replace it with the European update: the European profile targets a different executable revision and title family.

Using the correct USA update does **not** make the existing European patch profile compatible. The current update patcher explicitly requires the European v9.11.0 executable SHA-256 and European normalized ExHeader profile. USA support requires a separately validated USA update profile, including all 13 named update anchors, the 57 patch signatures and byte guards, performance/worker/overlay ABI guards, BSS/chunk-table references, fixed-offset instruction checks, branch relationships, and injected-payload space checks. The masked signature audit above is only the first stage; it does not pass those complete checks.

The USA update profile has not been enabled. Keep the region gate in place until those checks and automated patch/IPS round-trip tests pass.
