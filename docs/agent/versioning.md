# Versioning: technical notes

User guide: [`../versioning.md`](../versioning.md). Decision record:
[`wiki/decisions/versioning.md`](wiki/decisions/versioning.md).

Added 2026-10-07 at the user's request: Solstice shows its own version,
starting at `0.1.0-alpha`.

## Two versions

| Version | Value | Defined in | Used for |
| --- | --- | --- | --- |
| Solstice version | `1.2.5` | top-level `CMakeLists.txt`: `SOLSTICE_VERSION_MAJOR/MINOR/PATCH/LABEL/BUILD` -> `SOLSTICE_VERSION_STRING` | everything shown to users |
| Krita compatibility version | `6.0.5-prealpha` | top-level `CMakeLists.txt`: `KRITA_VERSION_STRING` and related | file formats, resources, scripting, library versions |

`libs/version/kritaversion.h.cmake` defines both. `KritaVersionWrapper`
provides:

- `versionString(checkGit)`: the Krita compatibility version (unchanged API);
- `solsticeVersionString(checkGit)`: the Solstice version, with
  `" (git <sha>)"` when `checkGit` is true and the build has a git hash.

## Where each is used

**Solstice version:**

- `KAboutData` in `krita/main.cc`, and so `qApp->applicationVersion()`: the
  splash screen and About dialog, the KBugReport dialog, the network
  User-Agent, Spriter export's `generator_version`;
- bug information (`plugins/extensions/buginfo/dlg_buginfo.cpp`) and the usage
  log (`libs/global/KisUsageLogger.cpp`), each followed by
  "Based on Krita: <compatibility version>";
- XMP `CreatorTool` of exported images ("Solstice <version>",
  `libs/metadata/kis_meta_data_filter_p.cc`);
- Windows `versioninfo.rc`:
  - `FILEVERSION`/`PRODUCTVERSION` are `MAJOR,MINOR,PATCH,BUILD`;
  - the version strings carry the label and git hash;
- the application manifests (`krita/krita*.exe.manifest.in`,
  `kritarunner*.exe.manifest.in`).

**Krita compatibility version (keep it):**

- `.kra` `kritaVersion` attribute. `plugins/impex/libkra/kra_converter.cpp`
  writes it, and `KisKraLoader` chooses compatibility behavior from it. A
  lower number would make files look like they came from an old Krita, in
  Solstice and in Krita.
- `KRITA_RESOURCE_VERSION` in the resource folder
  (`libs/resources/KisResourceLocator.cpp`): bundled resources are
  reinstalled only when the application version is greater than the stored
  one.
- The resource database `version_information` table
  (`KisResourceCacheDb.cpp`) and bundle `generator` metadata.
- Python `Krita.version()` (`libs/libkis/Krita.cpp`): scripts compare it.
- Library `VERSION`/`SOVERSION` (`GENERIC_KRITA_LIB_VERSION*`), the
  `kritaversion` command-line tool, `KisManualUpdater`. The updater compares
  with krita.org releases, is not used for Solstice, and is left unchanged.
- The unused NSIS/MSIX/AppImage packaging inputs.

## Bumping the version

Edit only the `SOLSTICE_VERSION_*` values in the top-level `CMakeLists.txt`:

- `MINOR` for a milestone, `PATCH` for fixes only;
- `MAJOR` only when the user asks for it. The user chose 1.0.0 on
  2026-11-13, which ended the 0.x series; no rule for 2.0.0 was given;
- `LABEL`: empty for a release (including 0.3.0); use `alpha`, `beta.N`
  or `rc.N` only for an explicitly designated prerelease;
- `BUILD`: the fourth Windows file-version digit, for rebuilds of the same
  version; otherwise 0.

Do not change `KRITA_VERSION_STRING` unless the compatibility consequences
above are intended. The Windows file version is numeric, so the label only
appears in the version strings.

## Releasing

1. On a feature branch based on `main`, bump the version (above), record it
   under History, commit and push that branch. Merge its pull request into
   `main`. Do not push directly to `main` (user decision, 2026-10-16).
2. Run the "Windows x64 trial build" workflow on `main`
   (`gh workflow run windows-build.yml --ref main`) and wait for it to
   succeed (`docs/agent/github-actions.md`).
3. Create the GitHub Release `v<version>` at the built commit, as a
   prerelease while the version has a label. Attach the run's application
   ZIP, `-dbg.zip`, `SHA256SUMS.txt`, `BUILD-INFO.txt` and
   `windows-dependencies.lock.json`, and follow the previous release's
   notes (what's new, download, highlights, supported environment, build
   commit, run and SHA-256).
   Verify the downloaded ZIPs and checksums before publishing. Keep README's
   new-feature summary marked `In development` until the release exists;
   then replace it with the released version and link, update the user-guide
   index, and publish those documentation changes through another feature-branch
   pull request. Keep only the latest release
   summary in README; older release notes remain in GitHub Releases.
4. Update the website the same day (user decision, 2026-10-14), in
   `https://github.com/udtren/tidalboxstudio-web`:
   - on `develop`, set `links.release`, `version` and `versionName` in
     `solstice/src/site.ts` (the only place the version appears);
   - in `solstice/`, run `npm run check` and `npm run build`, and confirm
     the new version in `dist/index.html` and `dist/download/index.html`;
   - commit and push `develop`, then, after the GitHub Release exists,
     merge its pull request into `main`. Cloudflare Workers Builds
     publishes `main` to `https://solstice.tidalboxstudio.com`; check the
     live Download page shows the new version and its link opens the
     release.

## History

| Version | Date | Reason |
| --- | --- | --- |
| `1.2.5` | 2026-12-14 | Fixes requested by the user (`PATCH`: fixes only): a group that keeps only masks after its last layer is deleted is cleared instead of showing its old pixels (PR #127), the 2026-W51 upstream intake (no crash when a tool shortcut arrives without an active tool proxy; the shape interaction strategy cleared before its command is created; PR #129), mirrored brush dabs no longer share buffers, transform edits keep their state and large layer stacks update faster (PR #130), retained-image diagnostics when a document closes (PR #131), and the final selection border move applied on release before Undo is recorded (PR #132). Regular GitHub Release `v1.2.5` at `7d85188d8447` (merge of PR #133, run 49239814508); [package verification](wiki/history/release-1.2.5.md). Krita compatibility version is unchanged. |
| `1.2.4` | 2026-12-11 | Fixes requested by the user (`PATCH`: fixes only), who tried them in the development build: with the GPU engine and Instant Preview off, the Transform Tool starts at once instead of rebuilding the reduced-resolution planes of every layer and reading them back from the GPU (2.4 s at the first transform after loading a 110-layer RGBA F16 document), and the welcome page's Recent Images cells keep the thumbnail width when a long file name is last in the list (PR #124). Regular GitHub Release `v1.2.4` at `f98c4ba21d10` (merge of PR #125, run 48725844240, second attempt); [package verification](wiki/history/release-1.2.4.md). Krita compatibility version is unchanged. |
| `1.2.3` | 2026-12-11 | Crash and leak fixes, requested by the user (`PATCH`: fixes only), who checked them in the application: Undo after a Transform Tool overlay transform of many layers no longer crashes (concurrent writes to the batch update list in `TransformStrokeStrategy`), pasting nodes without a projection such as a transform mask no longer crashes `KisMimeData` (PR #121), and the 2026-W50 upstream intake: no cache reset while a vector layer is initialized (a crash when saving an image with a vector layer) and the `KisOverlayPaintDeviceWrapper` refcycle (PR #120). Regular GitHub Release `v1.2.3` at `4f018394eec2` (merge of PR #122, run 48692072415); [package verification](wiki/history/release-1.2.3.md). Krita compatibility version is unchanged. |
| `1.2.2` | 2026-12-01 | Clipping Mask fixes, requested by the user (`PATCH`: fixes only), who checked them in the application: hidden layers take no part in clipping, so a clipped layer above a hidden layer or group clips to the nearest visible non-clipped layer below instead of disappearing, and a clip stack that stays in use is redrawn when a layer leaves it by a visibility, clipping or structure change (PR #117). Regular GitHub Release `v1.2.2` at `4ad00d2c3aab` (merge of PR #118, run 46577223132); [package verification](wiki/history/release-1.2.2.md). Krita compatibility version is unchanged. |
| `1.2.1` | 2026-11-21 | The Docker Tray: right-click with a painting tool or the Show Docker Tray shortcut opens the chosen dockers, hidden ones included, in columns with their own sizes, with a settings dialog and drag resizing; the dockers that depended on their own visibility follow their content (Layers, Quick Brush Adjustments, Quick Access, Rest Note). With the HueSVC popup fix for a hovering pen (PR #112). Version requested by the user as 1.2.1, although it adds a feature (`PATCH` by the user's choice); the user checked every Docker Tray phase and the pen fix in the application. Regular GitHub Release `v1.2.1` at `948ac276816b` (merge of PR #113, run 44880267082); [package verification](wiki/history/release-1.2.1.md). Krita compatibility version is unchanged. |
| `1.2.0` | 2026-11-20 | Vector Brush Strokes: the brush tools paint on vector layers, each stroke an object, with the vector eraser and the Edit Brush Strokes Tool (PR #106), the fixes and additions from the user's manual test (canvas-mirror lines, leftover ink after a resize, the Multibrush eraser, the Apply Background Color message, assistants from vector shapes; PR #107), the 2026-W47 upstream intake (PR #104) and the Test Control busy-read fix (PR #105); requested by the user (`MINOR`), who checked the feature in the application. The README presents it at the same rank as the GPU engine. Regular GitHub Release `v1.2.0` at `f4041d71cfc1` (merge of PR #108, run 44678851678); [package verification](wiki/history/release-1.2.0.md). Krita compatibility version is unchanged. |
| `1.1.1` | 2026-11-13 | Performance work on the CPU side and one fix, all confirmed by the user in the application; requested by the user (`PATCH`: no new features). A layer's exact bounds are found tile by tile (PR #94), the Text Properties docker loads its QML on first show, about a second less at every start (PR #95), Quick Brush Adjustments polls only while shown (PR #96), brush setting changes skip the closed Brush Editor (PR #97), the resource database drops the preset text old versions stored in thumbnails (PR #98), and Reload Original Preset no longer reloads every stroke preview (PR #99). README corrections and restructuring, with new benchmark rows (PRs #100, #101). Regular GitHub Release `v1.1.1` at `ac468d986539` (merge of PR #102, run 43391326431); [package verification](wiki/history/release-1.1.1.md). Krita compatibility version is unchanged. |
| `1.1.0` | 2026-11-13 | Fast Image Export saved exports that each export one Layer Comp, Layer Comp names renamed in place by double-click, the configured export folder as the default Destination (PR #90), and Show in File Explorer in the Recent Images and Asset Library menus (PR #89); requested by the user (`MINOR`). Regular GitHub Release `v1.1.0` at `9c6299a73fe5` (PR #91, run 43359604919); [package verification](wiki/history/release-1.1.0.md). Krita compatibility version is unchanged. |
| `1.0.0` | 2026-11-13 | Requested by the user as 1.0.0 (`MAJOR`: the first version outside the 0.x series). GPU engine work since 0.9.1: moved layers and groups composited on the GPU and a faster Move Tool (PR #79), transparency masks (PR #80), the Stroke layer style (PR #81), filter layers and the Copy blend mode (PR #82), filter masks and the Color Reference filter (PR #83), the crash fix for a mask added to a layer off the tile grid (PR #85), and the engine starting by itself only on NVIDIA Blackwell, other GPUs by an option (PR #86). The user ran manual checks 19 to 24 before the release. Regular GitHub Release `v1.0.0` at `0bb81c7190dd` (PR #87, run 43246462782); [package verification](wiki/history/release-1.0.0.md). Krita compatibility version is unchanged. |
| `0.9.1` | 2026-11-12 | The device extent keeps up with tiles added from several threads at once (`KisTiledExtentManager`, a race in upstream Krita code): an extent that stayed too small made compositing skip a layer there, in whole tiles, until Undo/Redo (PR #76). Found while looking for the cause of a rare white rectangle during painting; not shown to be that cause. Requested by the user (`PATCH`: a fix only). Regular GitHub Release `v0.9.1` at `02090017a7f7` (PR #77, run 43134758192); [package verification](wiki/history/release-0.9.1.md). Krita compatibility version is unchanged. |
| `0.9.0` | 2026-11-11 | The Freehand Brush At least 1 pixel option (on by default), which keeps thin pressure-tapered lines at least 1 pixel wide (PR #72), with the Asset Library docker and welcome page settings sync fix (PR #68), Test Control `gpu_fault` (PR #70), the GPU projection stress test (PR #71) and the GPU failure UI acceptance record (PR #73); requested by the user (`MINOR`). Regular GitHub Release `v0.9.0` at `eb169f073da7` (PR #74, run 43022003263); [package verification](wiki/history/release-0.9.0.md). Krita compatibility version is unchanged. |
| `0.8.1` | 2026-11-07 | The Through-Layer Eraser erases alpha locked layers, behind the new Erase alpha locked layers option (on by default); requested by the user, who tried it in the application (`PATCH`: an existing feature extended, as for 0.5.1; PR #66). Regular GitHub Release `v0.8.1` at `8ec846b94750` (run 42314221895); [package verification](wiki/history/release-0.8.1.md). Krita compatibility version is unchanged. |
| `0.8.0` | 2026-11-05 | Lazy Tools Fast Image Export saved exports per document, stored in the `.kra`, with the Run All Saved Exports and Run Checked Saved Exports actions (PR #63); requested by the user (`MINOR`). The duplicate-on-the-same-layer guide and README card now show an animated GIF, and the Lazy Tools screenshots show saved exports. Regular GitHub Release `v0.8.0` at `4b8b580a02a3` (PR #64, run 41942109402); [package verification](wiki/history/release-0.8.0.md). Krita compatibility version is unchanged. |
| `0.7.0` | 2026-11-01 | The Through-Layer Eraser Tool, with the Force convert to sRGB fix in the PNG export dialog (PR #55) and the test control paint trace series (PR #50); requested by the user, who tried the tool in the application (`MINOR`). Regular GitHub Release `v0.7.0` at `51d2d0c6f9d7` (PR #56, run 41300851395); [package verification](wiki/history/release-0.7.0.md). Krita compatibility version is unchanged. |
| `0.6.1` | 2026-10-30 | The group and filter layer thumbnail fix after a cross-document paste (PR #52) and the middle-click document tab fix (PR #51), both confirmed by the user in the application; requested by the user (`PATCH`: fixes only). Regular GitHub Release `v0.6.1` at `88fecab57e31` (PR #52, run 40882283677); [package verification](wiki/history/release-0.6.1.md). Krita compatibility version is unchanged. |
| `0.6.0` | 2026-10-27 | Clipping Mask (PR #45) and duplicating a selection on the same layer (PR #42), with the HueSVC fix (PR #37) of the never-released 0.5.3, the upstream clipboard rewrite and fixes (PRs #40, #46), the 2026-W44 intake (PR #39), test control (PRs #41, #43) and the covered-view selection animation fix (PR #44); requested by the user (`MINOR`). Regular GitHub Release `v0.6.0` at `87fb3e39798c` (PR #48, run 40491540847); [package verification](wiki/history/release-0.6.0.md). Krita compatibility version is unchanged. |
| `0.5.2` | 2026-10-24 | Fast Image Export keeps the format's remembered export options such as Force convert to sRGB (PR #35), a fix to 0.5.1 confirmed by the user in the application; requested by the user. Regular GitHub Release `v0.5.2` at `e352f1c51963` (PR #35, run 40091292555); [package verification](wiki/history/release-0.5.2.md). Krita compatibility version is unchanged. |
| `0.5.1` | 2026-10-24 | Lazy Tools Fast Image Export registered folders, export name and Export Region, the Rename Layer preset editor and illustrated guide (PR #33), with the Quick Access icon-span fix (PR #32); requested by the user (`PATCH`: existing features extended). Regular GitHub Release `v0.5.1` at `00153a635789` (PR #33, run 40076396030); [package verification](wiki/history/release-0.5.1.md). Krita compatibility version is unchanged. |
| `0.5.0` | 2026-10-21 | Remove Dust tool and filter (PR #30), with an illustrated user guide; version chosen by the user. Regular GitHub Release `v0.5.0` at `49697aadce6c` (PR #30, run 39566003093); [package verification](wiki/history/release-0.5.0.md). Krita compatibility version is unchanged. |
| `0.4.0` | 2026-10-17 | Reference Tool native non-destructive filter stacks and cross-document templates (PRs #22 and #23), with an illustrated overview and Highlight 09. Regular GitHub Release `v0.4.0` at `88386550c1dd` (version PR #24, run 38998728479); [package verification](wiki/history/release-0.4.0.md). Krita compatibility version is unchanged. |
| `0.3.0` | 2026-10-17 (JST) | User-requested release without the Beta label. Includes PR #5 (GPU Clone Layer offsets and Move Tool X/Y guard), #7 (partial-tile GPU projection clears), #8 (provisional layer thumbnails), and repository documentation maintenance/checks. Released as regular GitHub Release `v0.3.0` at `f947bc31421b` (PR #20, run 38915897544); [package verification](wiki/history/release-0.3.0.md). Krita compatibility version is unchanged. |
| `0.2.0-beta.8` | 2026-10-16 | Eighth beta (user request): share Asset Library services and separate responsibilities in Quick Access, Grid Edit, Quick Brush Adjustments, gestures, Rest Note, Lazy Tools and Brush Stroke Layer. Existing behavior/settings retained and user-confirmed. Released as GitHub Release `v0.2.0-beta.8` (prerelease, merge commit `4e92a41ee78c`, PR #3, run 38872500400). Feature branches now merge into main through pull requests. |
| `0.1.0-alpha` | 2026-10-07 | First Solstice version. |
| `0.2.0-alpha` | 2026-10-10 | Milestone (user request): GPU brush by default, masking brush on the GPU, ABR import improvements, Solstice icons and splash, Explorer thumbnails. |
| `0.2.0-beta` | 2026-10-13 | Beta for publication (user request), after the pre-release review; only the label changes. Released 2026-10-14 as GitHub Release `v0.2.0-beta` (prerelease, commit `a442a5ce25`); its CI build lacked the Python plugins. |
| `0.2.0-beta.2` | 2026-10-14 | Second beta (user request): the CI build includes the Python plugins (Python Plugin Manager, pykrita) again; new Puppet Warp and Brush Stroke Layer images. GitHub Release `v0.2.0-beta.2`. |
| `0.2.0-beta.3` | 2026-10-14 | Third beta (user request): first upstream Krita intake (2026-W42: thumbnail cache crash, animation curves scrolling, second-wheel horizontal scrolling, perspective transform conditions, PSD group collapse and layer locks). Released 2026-10-14 as GitHub Release `v0.2.0-beta.3` (prerelease, commit `c89bc02475`, run 38503291774); website updated the same day. |
| `0.2.0-beta.4` | 2026-10-14 | Fourth beta (user request): fixes the crash in `KisImage::enableDirtyRequests()` during repeated Python `Node.save()` (thread-safe projection updates filter stack), and Python `Node.save()`, `Filter.apply()`, `Scratchpad.setScale()` return `bool`. Released 2026-10-15 as GitHub Release `v0.2.0-beta.4` (prerelease, commit `3575bbb59c`, run 38584970834); website updated the same day. |
| `0.2.0-beta.5` | 2026-10-15 | Fifth beta (user request): RGBA16F document conversion choices, document tool-state restoration, Quick Access hold ownership, and the Brush Stroke Layer and Puppet Warp audit fixes. Released 2026-10-15 as GitHub Release `v0.2.0-beta.5` (prerelease, commit `dd9e48c152`, run 38669973004); website updated the same day. |
| `0.2.0-beta.6` | 2026-10-16 | Sixth beta (user request): Effects & Color, Color Reference with image drag and drop, Layer Comps, and the bundled CPU G'MIC runtime. Released as GitHub Release `v0.2.0-beta.6` (prerelease, commit `b7ee343e81fe`, run 38833086246); website updated the same day with Effects & Color and Layer Comps pages. |
| `0.2.0-beta.7` | 2026-10-16 | Seventh beta (user request): complete Simplified Chinese interface (machine-translated `zh_CN` catalog, built-in Chinese texts for the Krita-profile import, translated Quick Access and Vision ML error details) and the translation tooling; the website adds Simplified Chinese pages under `/zh-cn/`. Released 2026-10-16 as GitHub Release `v0.2.0-beta.7` (prerelease, commit `53685b8aae`, run 38851516022); website updated the same day. |

## Checks

- After reconfiguring, check the CMake output for
  `-- Solstice version: <version>`, and check that
  `_build/libs/version/kritaversion.h` defines both versions.
- `(Get-Item <install>\bin\solstice.exe).VersionInfo`: `ProductName` is
  `Solstice`, and the versions are the Solstice version.
- Manual checks: the splash screen and Help > About show the Solstice version;
  Help > Show system information shows both versions; a saved `.kra` still has
  `kritaVersion="6.0.5-prealpha"` in `maindoc.xml`.

## Related build fix

The full build with the version change also compiled the Python bindings,
which had failed since 2026-10-04. `KisPresetChooser::eventFilter()` was
`private`, and sip subclasses the widget. It is now `protected`
(`libs/ui/widgets/kis_preset_chooser.h`).
