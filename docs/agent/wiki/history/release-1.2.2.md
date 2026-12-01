---
type: history
status: released and verified 2026-12-01 JST
sources:
  - 4ad00d2c3aabeae8fcd1ffa84bb378229559ddaa
  - https://github.com/udtren/Solstice/actions/runs/46577223132
  - https://github.com/udtren/Solstice/releases/tag/v1.2.2
  - https://github.com/udtren/Solstice/pull/117
  - https://github.com/udtren/Solstice/pull/118
  - https://github.com/udtren/tidalboxstudio-web/pull/49
  - https://github.com/udtren/tidalboxstudio-web/pull/50
  - docs/agent/versioning.md (Releasing, History)
---

# Solstice 1.2.2 release verification

Published 2026-12-01 at 06:26:03 UTC (15:26:03 JST) as a regular release,
marked latest. The user asked for the Clipping Mask fixes to be merged
and released with the patch version raised by one.

Current procedures: [Actions operations](../../github-actions.md) and
[Releasing](../../versioning.md#releasing). This record is dated evidence,
not verification of later builds.

## Contents

Changes since 1.2.1:

- **Clipping Mask** (PR #117): hidden layers take no part in clipping. A
  clipped layer above a hidden layer or group clips to the nearest visible
  non-clipped layer below instead of disappearing, and a clip stack that
  stays in use is redrawn when a layer leaves it by a visibility, clipping
  or structure change, including a new empty layer and undo
  ([plan, Phase 5](../../clipping-mask-plan.md#phase-5-hidden-layers-take-no-part-2026-12-01)).
- **Version** (PR #118): `SOLSTICE_VERSION_PATCH 2` and the History row.

## Build and artifacts

- **Tag and build commit:** `4ad00d2c3aabeae8fcd1ffa84bb378229559ddaa`,
  the `main` merge of PR #118, on top of the merge of PR #117.
- **Run 46577223132** (number 41, 04:38 to 06:21 UTC) passed every stage
  on the first attempt. `BUILD-INFO.txt`: version 1.2.2, the commit above,
  GPU engine compiled, G'MIC CPU runtime 3.7.4.1, Krita Shell Extension
  1.2.4d.
- **ZIP integrity:** both ZIPs matched `SHA256SUMS.txt` and passed full CRC
  checks: 5,323 application entries and 221 debug entries, the same counts
  as 1.2.1.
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
  product version `1.2.2 (git 4ad00d2)`.
- **Publication:** created directly (not as a draft) from the verified
  files; the digests GitHub reports for the uploaded ZIPs equal the
  verified SHA-256 values, and the tag points at the build commit.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| `Solstice-1.2.2-windows-x64-4ad00d2c3aab.zip` | 419124530 | `a7bedabd82d91c9d79e4a9a5be1477a60cb6150af6a3f4d016756bc0765da2bc` |
| `Solstice-1.2.2-windows-x64-4ad00d2c3aab-dbg.zip` | 12491505 | `f52132024adab21d33dbd57e57f2321f788d04323ad77f1eb82447f1ae89d4e0` |

## Website

- **tidalboxstudio-web #49**, merged into `develop`: version and release
  link 1.2.2. The pages have no new section for a fix release.
- **#50** published `develop` through `main` at 06:26:42 UTC, after the
  release existed.
- Before publication: `npm run check` and `npm run build` passed and the
  built pages showed 1.2.2.
- **Live check** (after the Workers build finished at 06:28:08 UTC): by
  HTTP, the home, download and zh-CN home pages show 1.2.2 (the only
  remaining older number is the "New in 1.2.0" label of Vector brush
  strokes), and `/go/release` redirects to v1.2.2.

## Verification before the release (local, Windows 11)

- `KisClippingTest` 25/25, and `kis_layer_test`, `kis_group_layer_test`,
  `kis_image_commands_test`, `kis_image_test`,
  `kis_layer_style_projection_plane_test`, `kis_projection_leaf_test`,
  `kis_walkers_test`, `kis_async_merger_test` and `KisGpuProjectionTest`.
- The user checked the fixes in the development build: visibility toggles
  in clip stacks, hiding the top clipped layer, and adding, painting on
  and undoing a new empty layer inside a clip run.

## Not verified

- The release package was not started. The cloud build uses
  `BUILD_TESTING=OFF`.
- The website was not looked at in a browser.

The release notes state the first gap.
