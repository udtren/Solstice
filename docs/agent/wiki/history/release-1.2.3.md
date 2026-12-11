---
type: history
status: released and verified 2026-12-11 JST
sources:
  - 4f018394eec27d44e50e5a3c42569402a38103e0
  - https://github.com/udtren/Solstice/actions/runs/48692072415
  - https://github.com/udtren/Solstice/releases/tag/v1.2.3
  - https://github.com/udtren/Solstice/pull/120
  - https://github.com/udtren/Solstice/pull/121
  - https://github.com/udtren/Solstice/pull/122
  - https://github.com/udtren/tidalboxstudio-web/pull/69
  - https://github.com/udtren/tidalboxstudio-web/pull/70
  - docs/agent/versioning.md (Releasing, History)
---

# Solstice 1.2.3 release verification

Published 2026-12-11 at 03:23:13 UTC (12:23:13 JST) as a regular release,
marked latest. The user asked for a release with the patch version raised
by one.

Current procedures: [Actions operations](../../github-actions.md) and
[Releasing](../../versioning.md#releasing). This record is dated evidence,
not verification of later builds.

## Contents

Changes since 1.2.2:

- **Transform Tool and paste** (PR #121): Undo after an overlay transform
  of many layers no longer crashes
  ([pitfall](../pitfalls/concurrent-batch-node-update.md)), and pasting
  nodes without a projection, such as a transform mask, no longer crashes
  ([pitfall](../pitfalls/node-projection-can-be-null.md)).
- **2026-W50 upstream intake** (PR #120): U-2026W50-18, no cache reset
  while a vector layer is initialized (save crash, BUG 527561), and
  U-2026W50-01, the `KisOverlayPaintDeviceWrapper` refcycle
  ([ledger](../../upstream-intake.md#ledger)).
- **Version** (PR #122): `SOLSTICE_VERSION_PATCH 3` and the History row.

## Build and artifacts

- **Tag and build commit:** `4f018394eec27d44e50e5a3c42569402a38103e0`,
  the `main` merge of PR #122, on top of the merges of PRs #121 and #120.
- **Run 48692072415** (number 42, 01:40 to 03:19 UTC) passed every stage
  on the first attempt. `BUILD-INFO.txt`: version 1.2.3, the commit above,
  GPU engine compiled, G'MIC CPU runtime 3.7.4.1, Krita Shell Extension
  1.2.4d.
- **ZIP integrity:** both ZIPs matched `SHA256SUMS.txt` and passed full CRC
  checks: 5,323 application entries and 221 debug entries, the same counts
  as 1.2.2.
- **Files present:** `Solstice.exe`, `bin/solstice.exe`,
  `bin/kritarunner.exe`, `bin/Qt6Core.dll`, `bin/libkritagpu.dll`,
  `bin/python313.dll` and `lib/site-packages/PyQt6`, `bin/qml`,
  `bin/locale/zh_CN/LC_MESSAGES/krita.mo`,
  `lib/kritaplugins/krita_gmic_qt.dll`, `share/gmic/source`, and
  `shellex/register-thumbnails.cmd` with `kritashellex64.dll`.
- **Dependency lock:** the artifact's lock equals
  `build-tools/github-actions/windows-dependencies.lock.json` at the build
  commit after line-ending normalization.
- **Windows metadata:** both executables report ProductName `Solstice` and
  product version `1.2.3 (git 4f01839)`.
- **Publication:** created directly (not as a draft) from the verified
  files; the digests GitHub reports for the uploaded ZIPs equal the
  verified SHA-256 values, and the tag points at the build commit.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| `Solstice-1.2.3-windows-x64-4f018394eec2.zip` | 419125299 | `4bc6d03ec4d623e899540e168305d69d9e92218ccfdd2a902c429bd51748fafc` |
| `Solstice-1.2.3-windows-x64-4f018394eec2-dbg.zip` | 12491490 | `c7f06825255a110bce31b683634e56d34aa1b22f184ab4a6b21112dbf28bfea6` |

## Website

- **tidalboxstudio-web #69**, merged into `develop`: version and release
  link 1.2.3. The pages have no new section for a fix release.
- **#70** published `develop` through `main` at 03:23:31 UTC, after the
  release existed.
- Before publication: `npm run check` and `npm run build` passed and the
  built home and download pages showed 1.2.3.
- **Live check** (by 03:26:36 UTC): by HTTP, the home, download and
  zh-CN home pages show 1.2.3 (the only remaining older number is the
  "New in 1.2.0" label of Vector brush strokes), and `/go/release`
  redirects to v1.2.3.

## Verification before the release (local, Windows 11)

- PR #121: `KisAnimatedTransformParametersTest` 6/6 (including
  `testOverlayTransformManyLayersUndo`), `KisClipboardTest`
  `testInsertMimeLayersWithNullProjection` and `testCopyLayerWithMask`;
  the user checked the fixes in the rebuilt development build.
- PR #120: `KisOverlayPaintDeviceWrapperTest` 4/4,
  `KisColorSmudgeParityTest` 34/34, `KisColorsmudgeOpTest`,
  `KisVectorBrushStrokeTest`; the user checked color smudge with a
  lightness map tip, saving and autosave of a 300 ppi document with a
  vector layer, and merging two vector layers at 300 ppi (2026-12-09).

## Not verified

- The release package was not started. The cloud build uses
  `BUILD_TESTING=OFF`.
- The website was not looked at in a browser.

The release notes state the first gap.
