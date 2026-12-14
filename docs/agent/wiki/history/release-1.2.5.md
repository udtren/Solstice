---
type: history
status: released and verified 2026-12-14 JST
sources:
  - 7d85188d844753929cd750d82d0b44f9fe382c7a
  - https://github.com/udtren/Solstice/actions/runs/49239814508
  - https://github.com/udtren/Solstice/releases/tag/v1.2.5
  - https://github.com/udtren/Solstice/pull/127
  - https://github.com/udtren/Solstice/pull/129
  - https://github.com/udtren/Solstice/pull/130
  - https://github.com/udtren/Solstice/pull/131
  - https://github.com/udtren/Solstice/pull/132
  - https://github.com/udtren/Solstice/pull/133
  - https://github.com/udtren/tidalboxstudio-web/pull/73
  - https://github.com/udtren/tidalboxstudio-web/pull/74
  - docs/agent/versioning.md (Releasing, History)
---

# Solstice 1.2.5 release verification

Published 2026-12-14 as a regular release, marked latest. The user asked
for a release with the patch version raised by one.

Current procedures: [Actions operations](../../github-actions.md) and
[Releasing](../../versioning.md#releasing). This record is dated evidence,
not verification of later builds.

## Contents

Changes since 1.2.4:

- **Group with only masks** (PR #127): deleting the last layer of a group
  that keeps a mask clears the group's original
  ([pitfall](../pitfalls/group-with-only-masks.md)).
- **2026-W51 upstream intake** (PR #129): the null tool proxy crash
  (BUG 528462) and the interaction strategy cleared before its command
  (BUG 528799).
- **Brush, transform and layer stacks** (PR #130): isolated mirrored dab
  buffers, transform sampling comparison per mode, and tree-order dirty
  area aggregation (1,024 layers: 282 ms to about 0.47 ms).
- **Document close diagnostics** (PR #131): retained-image counts and
  `SOLSTICE_TRACE_IMAGE_REFS` stacks.
- **Selection border move** (PR #132): the pending offset is applied
  before the stroke ends.
- **Version** (PR #133): `SOLSTICE_VERSION_PATCH 5` and the History row.

## Build and artifacts

- **Tag and build commit:** `7d85188d844753929cd750d82d0b44f9fe382c7a`,
  the `main` merge of PR #133.
- **Run 49239814508** (number 44), first attempt, all stages passed.
- `BUILD-INFO.txt`: version 1.2.5, the commit above, GPU engine compiled,
  G'MIC CPU runtime 3.7.4.1, Krita Shell Extension 1.2.4d.
- **ZIP integrity:** both ZIPs matched `SHA256SUMS.txt` (after stripping
  its CRLF line endings, which `sha256sum -c` otherwise reads as part of
  the file name) and passed full CRC checks: 5,323 application entries and
  221 debug entries, the same counts as 1.2.4.
- **Files present:** `Solstice.exe`, `bin/solstice.exe`,
  `bin/kritarunner.exe`, `bin/libkritagpu.dll`, `bin/python313.dll`,
  PyQt6, `bin/qml`, `bin/locale/zh_CN/LC_MESSAGES/krita.mo`,
  `lib/kritaplugins/kritatooltransform.dll`,
  `lib/kritaplugins/krita_gmic_qt.dll`, and
  `shellex/register-thumbnails.cmd`.
- **Dependency lock:** equals
  `build-tools/github-actions/windows-dependencies.lock.json` at the build
  commit after line-ending normalization.
- **Windows metadata:** both executables report ProductName `Solstice` and
  product version `1.2.5 (git 7d85188)`.
- **Publication:** created directly from the verified files; the digests
  GitHub reports equal the verified values, and the tag points at the
  build commit.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| `Solstice-1.2.5-windows-x64-7d85188d8447.zip` | 419241419 | `66d9557ecfba48231b88dd9d2a5739ddd13561193e2e155aac8578d00c4509ff` |
| `Solstice-1.2.5-windows-x64-7d85188d8447-dbg.zip` | 12505418 | `c7396116c415adddbe0e6bb022844f4fa7adfb115aeb74176908f3cca5c7750f` |

## Website

- **tidalboxstudio-web #73**, merged into `develop`: version and release
  link 1.2.5. Before it, `npm run check` and `npm run build` passed and the
  built home and download pages showed 1.2.5.
- **#74** published `develop` through `main` after the release existed.

## Verification before the release

- The automated tests listed in each pull request (#127, #129 to #132).
  Manual checks in the application were not recorded for #127 and #129,
  and physical tablet input for #130 and #132 remains untested.

## Not verified

- The release package was not started. The cloud build uses
  `BUILD_TESTING=OFF`.
