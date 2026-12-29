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
