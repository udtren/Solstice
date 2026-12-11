---
type: history
status: released and verified 2026-12-11 JST
sources:
  - f98c4ba21d103dd449518f4963bae58b657c5dd0
  - https://github.com/udtren/Solstice/actions/runs/48725844240
  - https://github.com/udtren/Solstice/releases/tag/v1.2.4
  - https://github.com/udtren/Solstice/pull/124
  - https://github.com/udtren/Solstice/pull/125
  - https://github.com/udtren/tidalboxstudio-web/pull/71
  - https://github.com/udtren/tidalboxstudio-web/pull/72
  - docs/agent/versioning.md (Releasing, History)
---

# Solstice 1.2.4 release verification

Published 2026-12-11 at 08:58:17 UTC (17:58:17 JST) as a regular release,
marked latest. The user tried the fixes in the development build, then
asked for a push and a release with the patch version raised by one.

Current procedures: [Actions operations](../../github-actions.md) and
[Releasing](../../versioning.md#releasing). This record is dated evidence,
not verification of later builds.

## Contents

Changes since 1.2.3:

- **Transform Tool start** (PR #124): with the GPU engine and Instant
  Preview off, "Accurate with Instant Preview" no longer forces a level of
  detail in images the GPU engine composites, so the stroke no longer
  rebuilds and reads back the LoD planes of every layer
  ([benchmark](../benchmarks/transform-start.md)). The forcing and the
  whole-image LoD sync are upstream Krita code; the GPU read-back is what
  made them cost seconds.
- **Recent Images cells** (PR #124): each cell has the thumbnail width
  ([pitfall](../pitfalls/uniform-item-sizes-last-item.md)).
- **Version** (PR #125): `SOLSTICE_VERSION_PATCH 4` and the History row.

## Build and artifacts

- **Tag and build commit:** `f98c4ba21d103dd449518f4963bae58b657c5dd0`,
  the `main` merge of PR #125, on top of the merge of PR #124.
- **Run 48725844240** (number 43). Attempt 1 (06:07 to 07:17 UTC) compiled
  and installed everything, then stopped in "Create unsigned ZIP": the
  pre-ZIP hook `build-tools/windows-shellex/add-shellex.py` could not
  download `krita-nsis-v1.2.4d.zip` from files.kde.org (`WinError 10061`,
  connection refused). The URL answered again a few minutes later, and
  rerunning the failed job (attempt 2, 07:17 to 08:53 UTC) passed every
  stage. The script has no retry; a refused download fails the release
  build.
- `BUILD-INFO.txt`: version 1.2.4, the commit above, GPU engine compiled,
  G'MIC CPU runtime 3.7.4.1, Krita Shell Extension 1.2.4d.
- **ZIP integrity:** both ZIPs matched `SHA256SUMS.txt` and passed full CRC
  checks: 5,323 application entries and 221 debug entries, the same counts
  as 1.2.3.
- **Files present:** `Solstice.exe`, `bin/solstice.exe`,
  `bin/kritarunner.exe`, `bin/Qt6Core.dll`, `bin/libkritaui.dll`,
  `bin/libkritagpu.dll`, `bin/python313.dll` and `lib/site-packages/PyQt6`,
  `bin/qml`, `bin/locale/zh_CN/LC_MESSAGES/krita.mo`,
  `lib/kritaplugins/kritatooltransform.dll`,
  `lib/kritaplugins/krita_gmic_qt.dll`, `share/gmic/source`, and
  `shellex/register-thumbnails.cmd` with `kritashellex64.dll`.
- **Dependency lock:** the artifact's lock equals
  `build-tools/github-actions/windows-dependencies.lock.json` at the build
  commit after line-ending normalization.
- **Windows metadata:** both executables report ProductName `Solstice` and
  product version `1.2.4 (git f98c4ba)`.
- **Publication:** created directly (not as a draft) from the verified
  files. The ZIPs downloaded back from the release matched
  `SHA256SUMS.txt`, the digests GitHub reports equal the verified values,
  and the tag points at the build commit.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| `Solstice-1.2.4-windows-x64-f98c4ba21d10.zip` | 419126130 | `61d25656d1e6f059e4ecdf8a4360dd53d175952f834d2656950ecd50ca7577f6` |
| `Solstice-1.2.4-windows-x64-f98c4ba21d10-dbg.zip` | 12491705 | `b6d1a45165c61f0a4726af103b13c547e1b31e7d4fb6b2aed49246365f98862a` |

## Website

- **tidalboxstudio-web #71**, merged into `develop`: version and release
  link 1.2.4. Before it, `npm run check` and `npm run build` passed and the
  built home and download pages showed 1.2.4.
- On #71 the Cloudflare `solstice-site` check reported a failure; its log
  was not read (it is in the Cloudflare dashboard). The same site built
  without error from `main` after #72.
- **#72** published `develop` through `main` at 09:03:40 UTC, after the
  release existed. It was merged without waiting for its own checks (the
  watched list was #71's); the `solstice-site` production build of the
  merge passed.
- **Live check** (by HTTP): the home, download and zh-CN home pages show
  1.2.4 (the only older number is the "New in 1.2.0" label of Vector brush
  strokes), and `/go/release` redirects to v1.2.4.

## Verification before the release (local, Windows 11)

- PR #124: `KisAnimatedTransformParametersTest` 6/6, and
  `KisTransformStartBenchmark` on a scratch copy of a 110-node RGBA F16
  user document (GPU engine: start 2,330-2,438 ms first and 200-327 ms
  later, down to 6-9 ms, no tile downloads; CPU unchanged). The welcome
  page was checked in a scratch instance with a long last file name. The
  user tried the development build before asking for the release.

## Not verified

- The release package was not started. The cloud build uses
  `BUILD_TESTING=OFF`.
- The website was not looked at in a browser.

The release notes state the first gap.
