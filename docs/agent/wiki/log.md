---
type: log
---

# Wiki log

Append-only. One entry per ingest, lint pass or restructuring, newest last.
Format: `## YYYY-MM-DD <kind>: <subject>`, then what changed and the sources.

## 2026-10-07 setup: wiki created

- Created the index with conventions and workflows; `AGENTS.md` points to it.
- Source: the user's request after comparing Karpathy's LLM wiki pattern
  (gist 442a6bf555914893e9891c11519de94f) and nashsu/llm_wiki.

## 2026-10-07 restructure: GPU engine phase records

- Moved `docs/agent/gpu-engine.md` "Review status" and every phase record
  (phases 4.1-4.97, about 4,750 non-empty lines) verbatim into six
  `history/` pages. Headings were promoted one level, and relative links were
  adjusted. A line-by-line comparison with the previous version matched.
- `gpu-engine.md` keeps status, decisions, architecture, plan, build/test,
  source maps, configuration, invariants, checklist and risks. Its new
  "Phase history" section lists every moved section.
- Rewrote the anchor links in `README.md`, `docs/gpu-engine.md` and
  `paint-trace-baseline-runs.md`, and the section references in
  `feature-inventory.md`, `gpu-engine-handoff.md` and
  `gpu-work-priorities.md`.

## 2026-10-07 ingest: GPU affine and Liquify work, session pitfalls

- New pages:
  - `concepts/cpu-gpu-bit-parity.md`;
  - `concepts/krita-copy-semantics.md`;
  - `concepts/qt-numeric-and-geometry.md`;
  - `decisions/gpu-phase-numbering.md`;
  - `decisions/xmlgui-unchanged.md`;
  - `pitfalls/build-format-test.md`;
  - `benchmarks/transform-and-filter-costs.md`.
- Sources:
  - commits `29912c4daf` (GPU Liquify, phase 4.97) and `3828911e98` (GPU affine,
    phase 4.94);
  - `history/gpu-phases-4.93-.md`;
  - qtbase v6.8.0 `src/gui/painting/qpolygon.cpp`;
  - the installed Qt 6.8 `qnumeric.h`;
  - this session's build and test experience.

## 2026-10-07 ingest: settings location phase 1

- `pitfalls/build-format-test.md`: KConfig main config names and the early
  first open. Source: KConfig 6.7.0 `kconfig.cpp`, `KisSolsticePathsTest`.

## 2026-10-07 ingest: Solstice versioning

- New page `decisions/versioning.md`. Source: `docs/agent/versioning.md` and
  the version uses found in `kra_converter.cpp`, `KisResourceLocator.cpp`,
  `KisResourceCacheDb.cpp` and `libkis/Krita.cpp`.

## 2026-10-07 ingest: README benchmark refresh

- `benchmarks/transform-and-filter-costs.md`, section "README refresh
  (2026-10-07)": all README rows remeasured (three fresh processes each),
  with the affine and Liquify GPU rows added to the README.

## 2026-10-07 ingest: test MIME database and known failing tests

- `pitfalls/build-format-test.md`:
  - the MIME database embedded in tests, and the empty storage location
    fix;
  - the list of known failing tests, with a baseline comparison (each of
    them also fails without the change).

## 2026-10-07 ingest: settings location complete

- The original decisions and findings are preserved in
  [settings/profile development history](history/settings-location-development.md).
  These include the relative KConfig names, the mounted kritarc defaults, the import rules,
  the Solstice defaults and the verification.
- Pitfall recorded in that history (phase 5): starting `krita.exe`
  directly does not work in the development environment; use `run-krita.bat`.

## 2026-10-07 ingest: GPU Gaussian blur family (phase 4.98)

- `history/gpu-phases-4.93-.md`: the phase 4.98 record.
- `concepts/cpu-gpu-bit-parity.md`: the tolerance rule for the FFT-based
  Gaussian convolution.
- `concepts/krita-copy-semantics.md`: the Copy op's batch-wide HDR clamping
  with a selection.
- `pitfalls/build-format-test.md`: installing plugins after a vtable change;
  PowerShell `Select-Object -First` ending a build.
- `benchmarks/transform-and-filter-costs.md`: GPU Gaussian blur rows.
- `decisions/gpu-phase-numbering.md`: 4.98 done, next 4.99.

## 2026-10-07 ingest: GPU Puppet Warp mesh rendering (phase 4.96)

- `history/gpu-phases-4.93-.md`: the phase 4.96 record.
- `concepts/krita-copy-semantics.md`: RGBA32F composites depend on the tile
  address (malloc alignment, SIMD/scalar split).
- `concepts/cpu-gpu-bit-parity.md`: which Puppet Warp results are compared
  bit for bit.
- `pitfalls/build-format-test.md`: Git Bash `sed -i` and CRLF files.
- `benchmarks/transform-and-filter-costs.md`: the Puppet Warp row.
- `decisions/gpu-phase-numbering.md`: 4.96 implemented.

## 2026-10-07 ingest: Puppet Warp mesh with the Accurate preview

- `history/gpu-phases-4.93-.md`: phase 4.96 reverted and reapplied; the
  Accurate preview never built the mesh (fixed, `docs/agent/puppet-warp.md`).

## 2026-10-08 ingest: Android leftovers removed

- `pitfalls/build-format-test.md`: resolving preprocessor conditionals with a
  script, and editing `.ui` files that the user's tool regenerates.

## 2026-10-08 lint: first pass

- Every page is listed in the index. Frontmatter: all pages have `type`,
  `updated`/`status` and `sources`; history pages have no `related`, which
  the index now states as the rule for archives.
- References (scripted, `git ls-files` and `git grep -w`): 93 paths and
  relative links, and the class/function names in the non-history pages, all
  exist. Two non-symbols were flagged and are fine (`Q_OS_ANDROID` named as
  removed, the `VK_LAYER_PATH` environment variable).
- Contradictions fixed:
  - `docs/agent/gpu-engine.md` said `Solstice/GpuEngine` defaults to false;
    the embedded default kritarc sets true since 2026-10-07 (the code
    fallback stays false).
  - `decisions/xmlgui-unchanged.md`: the user's local `krita5.xmlgui` now
    lives in the Solstice profile (`%APPDATA%\Solstice`).
  - `pitfalls/build-format-test.md`: `updated` date.
- Benchmarks: all dated 2026-10-07 (current builds); nothing stale.

## 2026-10-08 ingest: test Fontconfig configuration

- `pitfalls/build-format-test.md`: why tests warned "Cannot load default
  config file" and how the test mains now find the installed `fonts.conf`.

## 2026-10-08 ingest: known failing tests 13 -> 5

- `pitfalls/build-format-test.md`: the remaining failures, and the causes
  and fixes of eight others (shared test profile, Qt 6 UTF-16 byte order
  mark and NUL handling, model signal pairing, `QRectF::toRect()`, test mains
  without `KRITA_PLUGIN_PATH`).

## 2026-10-08 ingest: brush option shared model phase 2a

- `pitfalls/build-format-test.md`: the test resource database has no brush
  tips or patterns (a bundle is added in the test `main()`), resource models
  must exist before `addStorage()`, parity references are checked against
  the old code, a brush tip option created alone leaks its page, and
  `Copy-Item` keeps the old modification time.
- Lesson recorded in `brush-option-shared-model-plan.md` (phase 2a): an
  option must notify only changes of what it writes. The masking brush
  notified the end of its preserve mode while the editor was reading the
  brush tip, which started a full rewrite inside the read (safe asserts on
  Shift + drag resize).

## 2026-10-08 ingest: brush option shared model phase 2b

- Lesson recorded in `brush-option-shared-model-plan.md` (phase 2b): with
  per-option writes, an option whose written data is baked from another
  option's state (painting mode, Lightness Strength, the masking size
  coefficient) must be written again when that option changes;
  `KisPaintOpOptionsModel::addDependency()` declares it. Each dependency is
  covered by a test that fails without it.
- `KisLockedPropertiesProxy::setProperty()` writes nothing to settings
  without an update listener, so a test that needs a full write of a model
  writes the options directly instead of `writeAll()`.

## 2026-10-08 ingest: Brush Presets scroll to the selected preset

- Feature document `brush-preset-scroll.md`. Lesson: `QAbstractItemView`
  scrolls to a new current item only with `autoScroll` on, also later when a
  hidden view is shown, so turning it off around a programmatic
  `setCurrentIndex()` keeps the position without affecting drag auto scroll.
  Manually checked 2026-10-08.

## 2026-10-08 ingest: brush options in Tool Options, phase 3a

- Feature document `tool-options-brush.md`. Lessons: a delegate that draws
  an extra column must shift the rectangle it passes to
  `QStyledItemDelegate::editorEvent()` too, or the checkbox hit area stays
  under the new column; a stable, untranslated id per option (the
  options-model id) is what kritarc stores, because labels repeat ("Size"
  in General and Masked Brush) and are translated.

## 2026-10-08 ingest: brush options in Tool Options, phase 3b

- Feature document `tool-options-brush.md` (page parameters, mirrors,
  preset preview, shape tools). Lessons: a copy of a lager-bound control
  must write through the control the way its connection listens
  (`setSpacing()` and `setCompositeOp()` do not emit, so the copy emits the
  signal) and read the control after the option's change signal, queued,
  because the model updates some controls with blocked signals; a page's
  own tabs must not hide a parameter, so only an explicit mode widget (the
  Auto or Predefined tip page) does; a script that assigns ids from
  variable names in a line can pick the wrong one (Painting Mode got the
  masked brush's id), so tests check that ids are unique.

## 2026-10-08 ingest: Opacity and Flow strength in Tool Options

- `tool-options-brush.md`: curve options without a row checkbox (Opacity,
  Flow) register their strength bar and Enable Pen Settings as page
  parameters in `KisCurveOptionWidget`; checkable curve options keep the
  row checkbox. README highlight with a screenshot
  (`docs/images/tool-options-brush.png`, shown at the Brush Presets image's
  width of 480).

## 2026-10-08 ingest: Fade as one Tool Options parameter

- `tool-options-brush.md`: a group box whose grid holds mirrorable controls
  is mirrored cell by cell; the auto tip's Fade (two values and the link
  button) is one parameter, hidden for the Soft mask type through its mode
  widget `PageFade`. The README screenshot was replaced.

## 2026-10-08 ingest: Brush Editor fixes (previous preset, scroll bar color)

- Two Krita bugs, recorded in `feature-inventory.md`:
  `KisPaintopBox::slotSwitchToPreviousPreset()` (Q) and
  `slotInputDeviceChanged()` (pen/eraser) changed the settings but not the
  Brush Editor's name and thumbnail, because only `resourceSelected()` and
  `restoreResource()` called `m_presetsEditor->resourceSelected()`;
  `KisCategorizedListView` replaces its active Window color with the text
  color, which its scroll bars inherited (white while focused). Lesson: a
  palette role changed on a scroll area reaches its scroll bars; set the
  role back on the bars, and again on each PaletteChange.

## 2026-10-08 ingest: Color Smudge on the shared model (phase 4)

- `brush-option-shared-model-plan.md`: Color Smudge's 22 options live in
  `KisPaintOpOptionsModel` with four dependencies (Smudge Length, Paint
  Thickness and Overlay Mode on the brush tip; Smudge Radius on Smudge
  Length). Lesson: the bundled presets use neither the new smudge engine nor
  a lightness tip, so parity variants must force the dependent bakes
  (`SmudgeRadiusVersion=2` with an out-of-range radius, a color tip from
  `RGBA_brushes.bundle`); otherwise the references prove nothing.
  `SOLSTICE_BRUSH_TEST_MAIN_WITH_BUNDLES` loads extra bundles in tests.
- `tool-options-brush.md`: Opacity and Flow's Enable Pen Settings rows carry
  only the option's name, keeping the label column narrow. README images
  moved to a new Screenshots section; the Tool Options image was replaced.

## 2026-10-08 ingest: Sketch and Bristle on the shared model (phase 4)

- `brush-option-shared-model-plan.md`: Sketch and Bristle (Hairy) options
  live in `KisPaintOpOptionsModel`, without dependencies. Their engine pages
  register their main sliders as Tool Options parameters. Parity helpers
  moved to `KisPaintOpParityTestUtils.h` for the next engines.
- `tool-options-brush.md`: `KisBrushOptionWidget::hideOptions()` drops the
  parameters of hidden tip controls. Lesson: Bristle's hide list names
  `KisBrushChooser/Spacing`, which no longer exists, so the predefined tip's
  spacing stays visible; check what a hide list really hides before
  asserting on it.
- `todo.md` (new): the user's task backlog; first entry, ABR import
  improvements with storytold/photocraft as a reference.

## 2026-10-08 query: missing .kra thumbnails

- New .kra files saved by Solstice showed no Explorer thumbnail. The files
  were fine (valid `preview.png` and `mergedimage.png`); no `.kra`
  thumbnail handler was registered, because Krita's shell extension comes
  with Krita's installer and Krita was no longer installed. Older files
  showed thumbnails from the Windows thumbnail cache only. Bundling the
  extension is recorded in `todo.md`.

## 2026-10-08 ingest: Tangent Normal, Hatching, Filter, Quick Brush (phase 4)

- `brush-option-shared-model-plan.md`: four more engines on the shared
  model, without dependencies. Filter's bake (fallback filter while none is
  set) is `KisFilterOptionModel::bakeOptionData()`, reached through the
  exported `KisBrushBasedOptionStates::bakeFilterOption()`. Lesson: libpaintop
  model classes are not exported; a plugin can only call libpaintop code
  marked `PAINTOP_EXPORT`, so bakes go through `KisBrushBasedOptionStates`.
  Bundled presets never lack a filter, so the fallback has its own test.
- Pitfall: clang-format re-sorts include blocks and rewraps the public
  constructor of upstream files; `restore_upstream`-style fixes put the HEAD
  include order back and append new includes.

## 2026-10-08 ingest: Quick Adjust controls as in Tool Options

- `quick-access.md`: the HueSVC popup and Quick Brush Adjustments use
  `KisDoubleSliderSpinBox`, `KisSliderSpinBox` and `KisAngleSelector`
  instead of `QSlider` rows and a custom dial; rotation still drives the
  `brushRotation` resource. README main image replaced.
- Pitfall: a child widget left out of a layout keeps the default geometry
  (0, 0, 100 × 30) and stays shown with its parent, above earlier siblings.
  The popup's unused docker columns covered the Size bar's left part and
  took its clicks; hide such widgets. An offscreen probe test (widget
  geometry, simulated clicks, `grab()`) separated this from the slider's own
  behavior before the fix.
- A long prefix in a value bar widens its layout column; give such bars a
  horizontal `QSizePolicy::Ignored` when columns must stay equal.

## 2026-10-09 ingest: Curve, Grid, Particle, Shape (phase 4); live Tool Options preview

- `brush-option-shared-model-plan.md`: four more engines without a brush tip
  on the shared model, no dependencies. Only Spray and MyPaint remain.
  Parity tests come from a scaffold script (static library, test target,
  bundled presets, references written by the old code); a template
  placeholder that silently fails to match leaves a test uncompilable, so
  check the generated file.
- `tool-options-brush.md`: the Tool Options preview renders a modified
  preset itself (debounced clone render with its own
  `KisBrushStrokePreviewRenderer`); the cache keeps rendering saved presets
  only. Lesson: a renderer with a running stroke must outlive its owner
  until `finished`, so detach it and delete it then.

## 2026-10-09 ingest: Spray and MyPaint on the shared model (phase 4)

- `brush-option-shared-model-plan.md`: Spray's shape page reads the spray
  area's diameter and scale through cursors on the SprayOp state but writes
  only its own data, so no dependency. MyPaint's options all patch
  `MyPaint/json`; `KisPaintOpOptionsModel::addSharedKey()` seeds a
  per-option write with the preset's current document. Lesson: the model's
  per-option write starts from an empty scratch configuration, so an option
  that read-modify-writes a shared key silently drops everything else in
  it; the full rewrite hid this because `resetSettings()` keeps the key.
  A parity test against the full rewrite alone does not catch it; test a
  single-option edit against the preset's document.
- Only Clone (`duplicate`) is left before phase 5.

## 2026-10-09 ingest: Clone on the shared model; phase 4 complete

- `brush-option-shared-model-plan.md`: Clone (`duplicate`), missing from the
  plan's engine list, now uses the model; every brush engine does, so
  phase 5 (retiring the clear-and-rewrite path) can start. Lesson: check
  the engine list against the settings widgets that lack
  `setOptionsModel()` instead of trusting a plan's list.

## 2026-10-09 ingest: shared model phase 5

- `brush-option-shared-model-plan.md`: the clear-and-rewrite in
  `slotGuiChangedCurrentPreset()` is only a warned safety net; locks write
  the model's option; Uniform Properties stay as they are (decision and
  reasons in the plan).
- Pitfall: Windows PowerShell 5.1 drops an empty-string argument to a
  native program, so `script.py "" "a,b"` arrives as `script.py "a,b"`.
  The formatting helper then formatted two upstream files whole; they were
  restored from HEAD and the edits reapplied. The helper now takes `-` for
  an empty list; never pass `""` positionally from PowerShell.

## 2026-10-09 ingest: Popup Palette and On-Canvas Brush Editor removed

- `popup-palette-removal.md` (new): what was removed and what was kept.
  Lesson: Krita's right-click "Show Popup Widget" input action is shared
  with the tools' context menus (`KoToolBase::popupActionsMenu()`); remove
  the popup widget, never the action or its profile entries. A removed
  plugin's DLL stays in the test installation until deleted by hand.

## 2026-10-09 ingest: Tool Options brush section without headings

- `tool-options-brush.md`: Enable Pen Settings sits beside its strength bar
  when both are shown; the "Brush" heading and the category headings are
  gone (they took too much room), replaced by thin lines; nothing folds.
  Lesson: a setting a test changes (kritarc) persists between test runs, so
  a failed run leaks state into the next; reset such settings in `init()`.

## 2026-10-09 ingest: brush stroke layer plan, stage 1

- `brush-stroke-layer-plan.md` (new): a layer that records brush strokes
  and redraws them at a new resolution. Stage 1 (`KisBrushStrokeReplayTest`)
  shows a recorded stroke replays pixel-identically with a fixed seed and
  redraws sharply at 4x. Lessons: the dab rendering queue needs an update
  job (`KisAsynchronousStrokeUpdateHelper::UpdateData`) before the stroke
  ends, or nothing is drawn; freehand smoothing sends curve jobs, so record
  the jobs, not only points.

## 2026-10-09 ingest: brush stroke layer, stage 2a

- `brush-stroke-layer-plan.md`: `KisBrushStrokeLayer` derives from
  `KisPaintLayer` (not `KisExternalLayer`), so Wash/indirect painting, the GPU
  wash preview and `.kra` saving as a paint layer come for free. Strokes are
  recorded in `FreehandStrokeStrategy` and join the stroke's undo command
  through `KisPainterBasedStrokeStrategy::setAdditionalUndoCommand()`.
  Lesson: a stroke's undo is one parent command built in
  `finishStrokeCallback()`; extra state that must undo with the pixels goes
  in as a child of it, not as a separate undo step.

## 2026-10-09 ingest: brush stroke layer, stage 2b

- `brush-stroke-layer-plan.md`: scaling redraws the recorded strokes through
  `KisRedrawableLayerInterface`, asked by `KisTransformProcessingVisitor`
  before it resamples a paint layer. The layer first redraws its record at
  the current size and compares it with its pixels; any other edit falls back
  to resampling. Lessons: an interface used with `dynamic_cast` across
  libraries needs an out-of-line destructor in the defining library; running
  a private image's stroke and waiting for it inside the main image's
  processing job did not deadlock.

## 2026-10-09 ingest: brush stroke layer, stage 2c

- `brush-stroke-layer-plan.md`: the strokes are saved in a `.kra` as a
  `layers/<layer>.brushstrokes` file (QDataStream) beside the pixels, and
  the layer element stays a `paintlayer` with an extra attribute, so
  original Krita opens it as a paint layer. Lessons: `KisPaintOpPreset::toXML()`
  looks up linked resources, which asserts off the GUI thread, and `.kra`
  saving runs on another thread; a preset loaded with the global resources
  must get a resources snapshot (`cloneWithResourcesSnapshot()`) on the GUI
  thread before it is used in image processing.
- Follow-up (same day): a layer with Color Smudge blur strokes fell back to
  resampling in an RGBA float document. `KisUsageLogger` diagnostics showed
  only fully transparent pixels differed in color (black vs white). Lesson:
  compare redraws by premultiplied color; the color of a transparent pixel is
  not content. Log fallback reasons to `krita.log` so they can be read after
  a manual repro.

## 2026-10-10 ingest: brush stroke layer with the Transform Tool

- `brush-stroke-layer-plan.md`: a Free Transform that only scales and moves
  redraws the strokes once, when the transform is applied
  (`InplaceTransformStrokeStrategy::redrawRecordedStrokes()`; the overlay
  preview strategy redraws instead of its final pixel transform). The redraw
  interface now takes the content before the transform, because the
  in-place stroke keeps it in its device cache while the device shows the
  preview. Lessons: in `finishAction()` the last update may still be
  pending (updates are throttled by a timer), so read `currentTransformArgs`
  inside the job; in tests, force the update with
  `KisAsynchronousStrokeUpdateHelper::UpdateData(true)`, and never call
  `image->waitForDone()` while a stroke is open (it waits forever).
- Tests comparing redraws of smudge strokes must compare premultiplied
  images; the color under alpha 0 varies with the random seed.

## 2026-10-10 ingest: brush stroke layer, exact redraws and brush tips in .kra

- `brush-stroke-layer-plan.md`: the strokes' brush tips and textures are
  saved with the strokes (the recorded preset's resources snapshot, written
  with `saveToDevice()`, loaded through `KisResourceLoaderRegistry`; ABR tips
  cannot be saved). Two causes made live strokes differ from their redraw:
  Pixel Brush dabs rendered on several threads draw random numbers (image
  pipes with `sel0:random`) in thread order, and the brush tool starts the
  dab spacing from the last hover position. Recorded strokes and redraws now
  render dabs sequentially (`setSequentialDabRendering()`), and the start of
  each copy's `KisDistanceInformation` is recorded (format version 2).
- Lessons: a redraw that differs only at the stroke's outline points to dab
  placement (spacing start), not color; to tell a live-only difference from
  a replay one, feed the recorded jobs through a live recording stroke in a
  test and compare both ways; a random-choice pipe brush makes the default
  multithreaded dab rendering nondeterministic, so exact replay needs
  sequential dabs. `FreehandStrokeTest` has four failures that predate this
  work (textured 17, Mix dull, two LOD strokes).

## 2026-10-10 ingest: ABR import plan, phase 1

- `abr-import-plan.md` (new, from the todo backlog): photocraft (MIT or
  Apache-2.0, Rust) reads ABR tips, preset descriptors, patterns and folders;
  Solstice reads only the tips (versions 1, 2, 6), misreads 16-bit tips and
  drops presets and patterns. Phase 1 saves ABR tips with brush stroke layers
  as PNG (`KisAbrBrush` has no file of its own). Lesson: preset brush tips are
  found by md5 and file name (`KisPredefinedBrushFactory`), so any resource
  class with the same signature can stand in for the original. ABR files are
  already storages (`AdobeBrushLibrary`); the Brush Presets bundle filter
  lists only storages with presets, so ABR files appear there once ABR
  presets exist (phase 4).

## 2026-10-10 ingest: ABR import, phase 2

- `abr-import-plan.md`: `KisAbrParser` replaces the old ABR parser (versions
  6-10, 16-bit tips, bounds and size limits, fuzzed in tests) and tips are
  named after the presets that use them, read with `KisAslReader::readFillLayer()`
  (a version-16 descriptor to XML). Lessons: keep a resource's file name
  when renaming what users see, because presets and the resource database
  identify tips by file name and md5; the resource database does not refresh
  the names of unchanged resources of an existing storage, so renamed tips
  show only after the library is imported again.

## 2026-10-10 ingest: ABR import, phase 3

- `abr-import-plan.md`: ABR `patt` patterns become pattern resources of the
  ABR storage (`<identifier>.pat`, as PSD and ASL patterns), read with
  `KisAslReader::readPsdSectionPattern()` one block at a time. Lesson: that
  reader stops at the first pattern it cannot read (CMYK, Lab), so a section
  of length-prefixed blocks is best split by the caller; a storage plugin can
  serve several resource types if its iterator, `resourceItem()` and
  `resource()` agree on the type of each URL.

## 2026-10-10 ingest: brush tip bundle filter

- `brush-preset-grouping.md`: `KisPresetDockerFilters` takes a resource type;
  the Brush Editor's predefined tips get the bundle facet and grouping, and
  ABR libraries count as bundles. The tip list now shares the editor's extra
  width (stretch 3:2). Lesson: a Qt box layout without stretch factors gives
  extra width to the widgets with expanding policies, so a list next to
  expanding spin boxes never grows.

## 2026-10-10 ingest: ABR import, phase 4

- `abr-import-plan.md`: ABR brush presets become Pixel Brush presets of the
  ABR storage. Option keys are written as `.kpp` stores them, because the
  option data classes live in `kritalibpaintop`, which `kritalibbrush` cannot
  link; tests read them back with those classes. Lessons: every curve option
  needs at least one sensor (a constant one is pressure with a flat curve);
  descriptor integers come out unsigned; Krita's texture brightness is
  subtracted and its height modes subtract the mask, so Photoshop's depth
  modes need an inverted pattern; a storage must hand out copies and support
  `loadVersionedResource()` for presets to be reloadable; and it must not set
  an md5 of its own on presets, because the stroke preview only renders when
  a reloaded preset's md5 equals the database's.

## 2026-10-10 ingest: grouped Brush Presets scroll position

- `brush-preset-grouping.md`: selecting a preset relayouts the list, and
  Qt's plain `QListView::doItemsLayout()` sets a scroll range without the
  group headers, clipping the position. The grouped layout saves the scroll
  value first and restores it after its own geometry update. Lesson: a view
  that adds rows to Qt's layout must restore anything Qt clamps in between.

## 2026-10-10 ingest: ABR import, phase 5

- `abr-import-plan.md`: the `phry` section's `hierarchy` token list
  (`Grup` with `Nm  `, `preset`, `groupEnd`) becomes preset tags named
  `<file> / <folder> / ...`; preset tokens map by order to the `desc`
  presets. The format has no public specification and none of the local
  files has folders, so the reader is lenient (class, single child key or
  value names the token; nested lists close themselves; stray ends ignored;
  depth capped at 32). Storage tags are re-added by `synchronizeDb()` on
  every start, so already registered libraries gain new tags without a
  re-import; `KisAbrStorage::tags()` must load the file first.

## 2026-10-10 ingest: ABR import, finishing work

- `abr-import-plan.md`: color dynamics map to the Pixel Brush's Mix and
  HSV options, and the scatter count divides the spacing. Pitfall found on
  the way: a curve option written with `<id>UseSameCurve` true takes the
  `commonCurve` for every sensor (`KisCurveOption::generateSensors()`), so
  per-sensor curves were silently replaced by the identity and "constant"
  options followed pressure; generated options must write it false. Also
  learnt from real brushes: in Krita's and Photoshop's subtract and height
  texture modes the pattern's lightness is taken from the paint, so the
  pattern must not be inverted, and Photoshop inverts the pattern before
  its brightness while Krita inverts after. Verify such mappings against
  real presets (authors' settings reveal the intended direction), not just
  against the documentation of another mode.

## 2026-10-10 ingest: input-to-display re-baseline, GPU brush by default

- `gpu-work-priorities.md`, `paint-trace-baseline-runs.md`: after phases
  4.81-4.92 the GPU brush reaches input to display in about 5 ms against
  18-22 ms on the CPU (one process per mode). The CPU brush's minimum update
  period (10 ms) and the 40 ms first-update wait were the CPU path's main
  delay and now apply only as adaptive periods; the GPU brush is on by
  default (`Solstice/GpuBrush`). Lessons: an opt-in feature's gains never
  reach the user until it is the default, so check what the user's own
  launcher enables before reporting a speedup; strokes whose later stages run
  on the CPU (the masking brush composite, its Wash preview and merge) must
  stay on the CPU brush, or tiles ping-pong between GPU and CPU on every
  update; and never read the environment (`qgetenv` takes a global lock) per
  dab on worker threads: it slowed every path, CPU included, by more than
  half for dense brushes. Decide once per stroke.

## 2026-10-10 ingest: Solstice application icon and splash

- `solstice-visual-branding-todo.md`: the user's icon and splash artwork
  replaced the gray placeholders. Masters live in
  `krita/pics/branding/source/`; generated sizes go to `Next/` (the
  development build's variant) and `default/`, the splash to
  `krita/data/splash/` as an 8-bit copy. Lesson: artwork exported from an
  RGBA float document embeds a linear profile (`sRGB-elle-V2-g10.icc`);
  convert from the embedded profile to sRGB before scaling or compositing,
  or the generated assets come out dark and lose subtle tints. Also: the
  splash text was already top-right (`Qt::AlignRight`); read the layout code
  before describing it.

## 2026-10-10 ingest: document icons and README header

- `solstice-visual-branding-todo.md`: `.kra`/`.krz` icons are drawn from the
  application icon (a page with a folded corner; `.krz` labeled "KRZ").
  README now opens with the splash (480 px wide, centered), a separator and
  a one-line description before the main window screenshot; the `# Solstice`
  heading was dropped because the splash carries the name.
- README introduction rewritten (same day, user request): three columns
  (GPU acceleration, workflows from Clip Studio Paint, Krita refined) in an
  HTML table; links inside the table are HTML anchors because Markdown is not
  rendered in table cells.

## 2026-10-10 ingest: GPU masking brush composite (phase 4.101)

- Masked strokes on RGBA32F use the GPU brush; the masking composite runs on
  the GPU, bit-identical to the CPU in the ten modes without strength
  ([gpu-engine.md](../gpu-engine.md), "Masking brush";
  [history](history/gpu-phases-4.93-.md#gpu-masking-brush-composite-phase-4101)).
- Lesson: for float parity, match the CPU's `compositetype` (float, not
  double) with `precise float`; only divisions go through double.
- Lesson: per-batch fixed costs (a masking composite plus a projection merge)
  make the GPU minimum update period counterproductive when dabs arrive
  slowly from CPU generation; masked strokes keep the adaptive period.
- User manual check OK on 2026-10-10.

## 2026-10-10 ingest: new splash artwork and README screenshot

- The user replaced the splash master (`krita/pics/branding/source/
  solstice-splash.png`, a linear-profile export of a float document). The
  app splash `krita/data/splash/solstice-splash.png` was regenerated the same
  way as before: converted to sRGB, composited over white, 8-bit RGB PNG at
  full size (3146x1920); it is compiled into `krita.dll` through `splash.qrc`.
- The README main image `docs/images/solstice-main-window.webp` is the user's
  new screenshot, used as supplied.

## 2026-10-10 ingest: Explorer thumbnails (Krita Shell Extension)

- Windows packages ship the Krita Shell Extension 1.2.4d (MIT) in `shellex/`
  with per-user registration scripts
  ([windows-shell-thumbnails.md](../windows-shell-thumbnails.md)); the todo
  item moved there.
- Decision: register in HKCU only (no administrator rights, Krita's HKLM
  registration stays intact and wins again after unregistering); thumbnails
  only, no file association or property handler.
- Lesson: `package-complete.py --pre-zip-hook` adds files to the ZIP without
  changing the upstream packager.
- Lesson: registry scripts get a `-TestRoot` so the real write/delete code
  can be tested under a throwaway HKCU key; only `Software\Classes` is
  redirected for the 32-bit view.
- User manual check OK on 2026-10-10.

## 2026-10-10 ingest: version 0.2.0-alpha

- Solstice version raised to `0.2.0-alpha` (MINOR, a milestone) at the
  user's request before a trial build; the Krita compatibility version is
  unchanged ([versioning.md](../versioning.md), "History").

## 2026-10-10 ingest: resized application icon

- The user resized the icon master (`krita/pics/branding/source/
  solstice-icon-1024.png`); the application icons (Next and default, ICO,
  scalable resource) and the `.kra`/`.krz` document icons were regenerated
  the same way as before.
- Pitfall: the document icon tool draws the "KRZ" label with system fonts;
  run it without `QT_QPA_PLATFORM=offscreen`, which has no fonts and draws
  empty boxes.

## 2026-10-10 ingest: Rest Note enable setting, Custom tab color buttons

- Rest Note is off by default (`Solstice/RestNoteEnabled`, Custom tab); the
  plugin registers the docker only when it is on, and a loaded docker stops
  at once when it is turned off ([rest-note.md](../rest-note.md)).
- Lesson: every registered docker is created with each main window, hidden
  or not, so a timer docker keeps running while hidden; gating the factory
  registration is the reliable "off".
- The Custom tab's foreground color buttons use a fixed size policy like the
  Cursor tab's outline color button.
- Pitfall: `wdggeneralsettings.ui` has mixed line endings; match edits with
  the section's own endings.
- User manual check OK on 2026-10-10.

## 2026-10-11 ingest: HueSVC shape button and swatches

- HueSVC chooses its own shape (hue bar + square by default, or square in a
  hue ring) from a header button and no longer follows the Advanced Color
  Selector's `colorSelectorConfiguration`; its swatches match the Wide Gamut
  Color Selector's 24 px toggle ([quick-access.md](../quick-access.md)).
- Lesson: a fresh profile showed a triangle because HueSVC inherited the
  Advanced Color Selector's default; shared configuration keys make one
  docker's defaults leak into another.
- Pitfall: an off-screen `KisVisualColorSelector` used for previews needs a
  color space and a color (`slotSetColorSpace()`, `slotSetColor()`), or it
  renders nothing.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: default workspace and first layout

- The user's "Solstice" workspace became `krita/data/workspaces/Default.kws`
  and the embedded `[MainWindow] State`, so a new profile's first layout and
  the Default workspace match ([settings-location.md](../settings-location.md)).
- Lesson: the first-start layout comes from the embedded kritarc, not from
  `Default.kws`; changing only the workspace file leaves new profiles as
  they were.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: solstice.exe

- The Windows launchers are `solstice.exe` and `solstice.com`; `krita.dll`
  and the application name `krita` stay ([executable-name.md](../executable-name.md)).
- Lesson: before `KAboutData`, Qt takes the application name from the
  executable, so renaming the launcher needs an explicit
  `setApplicationName("krita")`; the profile paths were already explicit.
- Pitfall: CMake installs do not remove the old `krita.exe`/`krita.com`.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: software Vulkan devices refused

- GPU device selection refuses CPU-type devices (software Vulkan, common
  in virtual machines), which would be slower than the CPU paths
  ([gpu-engine.md](../gpu-engine.md), "Configuration and compatibility").
- Decision: integrated and virtual GPUs stay accepted when they meet the
  feature requirements; `KRITA_GPU_ALLOW_SOFTWARE_DEVICE=1` re-enables
  software devices for diagnostics.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: GPU textured dabs (phase 4.102)

- RGBA32F circle dabs with a pattern texture in the 14 alpha-only modes are
  generated and textured on the GPU ([gpu-engine.md](../gpu-engine.md),
  "Textured dabs"; [history](history/gpu-phases-4.93-.md#gpu-textured-dabs-phase-4102)).
  300px textured strokes: CPU 54 ms, GPU brush 57 -> 15 ms.
- Lesson: keep the CPU fallback on the real CPU code (an applier object)
  instead of a second C++ copy of the math; test the shader copy per mode.
- Pitfall: adding unused code to an existing exact shader variant changed
  its results (RGBA16F by one half ULP, the Soft circle no longer
  bit-exact); new features get their own shader variants.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: README benchmark refresh, masked update period

- README benchmarks measured again with the 2026-10-07 method plus two
  textured stroke rows ([benchmarks](benchmarks/transform-and-filter-costs.md#readme-refresh-2026-10-11));
  the stale "no GPU advantage at 64px" sentence and the "dabs, textures and
  masking on the CPU" status were corrected.
- Decision: masked strokes keep the adaptive update period; after phase
  4.102 the GPU minimum period made no measurable difference
  ([gpu-engine.md](../gpu-engine.md), "Masking brush").
- User check OK on 2026-10-11.

## 2026-10-11 ingest: GPU image tip dabs (phase 4.103)

- RGBA32F dabs of predefined image tips (GBR, PNG, SVG, ABR) in alpha-mask
  mode are generated on the GPU, also textured
  ([gpu-engine.md](../gpu-engine.md), "Image tip dabs";
  [history](history/gpu-phases-4.93-.md#gpu-image-tip-dabs-phase-4103)).
- Decision (user, "A2"): `KisQImagePyramid::createImage()` no longer uses
  QPainter, whose output depends on the CPU; the shared integer code is at
  most one 8-bit step from upstream and about twice as slow on the CPU
  ([parity](concepts/cpu-gpu-bit-parity.md), technique 8).
- 160px rotated Wash with mirrors: CPU 26 ms, GPU canvas only 32, GPU
  brush 22; at 48px no gain.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: faster CPU image tip transform

- `KisImageTipSampler::render()` gained AVX2 kernels and a gray-level path
  (same bytes as the SSE2 and three-channel paths, tested on every case);
  the CPU image tip transform went from about 2x to about 1.3x QPainter's
  time ([gpu-engine.md](../gpu-engine.md), "Image tip dabs", CPU speed).
- Pitfall: an interpolated opaque tip has alpha 0xfffe, so the unpremultiply
  runs for nearly every pixel; measure by disabling pieces before
  optimizing (the gathers and the factor table were not the cost).
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: masking coefficient after a canvas resize

- Bug fix (user report): after a canvas resize, the first Brush Editor edit
  rewrote `MaskingBrush/MasterSizeCoeff` for the old size, so masked strokes
  became thin and stayed thin
  ([shared-model development history](history/brush-option-shared-model-development.md),
  phase 5 fix).
- Lesson: an option whose value derives from another (`addDependency()`)
  must be re-read when the other changes outside the editor, not only
  rewritten when it changes inside it.
- User manual check OK on 2026-10-11.

## 2026-10-11 ingest: GPU colour, Lightness and Gradient image tips (phase 4.104)

- Image stamp, Lightness map and Gradient map tips are generated on the GPU
  from 256-entry tables made with the CPU code
  ([gpu-engine.md](../gpu-engine.md), "Image tip dabs", Applications;
  [history](history/gpu-phases-4.93-.md#gpu-colour-lightness-and-gradient-image-tips-phase-4104)).
  120px textured colour stamp: CPU 26 ms, GPU brush 10 ms.
- Lesson: when an output depends on a few 8-bit inputs, a table built by
  calling the CPU code is exact by construction and avoids copying color
  math (HSL, LCMS) into a shader; check, do not assume, that the inputs
  are independent (the stamp's per-channel conversion).
- Decision: the gradient branch's transparent pixels take their own color
  (invisible upstream change, needed for a per-pixel description).
- User manual check OK on 2026-10-11.

## 2026-10-11 query: masking brush mask on the GPU (deferred)

- Measured before building: skipping the CPU mask composite entirely would
  take a 300px masked stroke on the GPU brush from 32 to 24 ms and change
  nothing at 150px; GPU mask dabs would save at most about 5 ms more. The
  work needs a GrayA8 GPU tile format and an integer Alpha Darken (exact is
  possible: the U8 op is integer arithmetic). Deferred by the user
  ([gpu-work-priorities.md](../gpu-work-priorities.md)).
- Lesson: measure an upper bound (temporarily skip the work) before
  building; summed CPU time of parallel jobs overstated the wall-clock gain.

## 2026-10-11 ingest: RGBA16F image tips and textures (phase 4.105)

- RGBA16F image tips and textured dabs are generated on the GPU
  ([gpu-engine.md](../gpu-engine.md), "RGBA16F image tips and textures";
  [history](history/gpu-phases-4.93-.md#rgba16f-image-tips-and-textures-phase-4105)).
- Pitfall: for `half`, read the C++ types of every expression: Imath's half
  has no arithmetic operators (float), KoColorSpaceMaths uses double, and
  each half result rounds double -> float -> half.
- Lesson: when the stroke tests have a tolerance (RGBA16F 0.002), add an
  exhaustive exact test of the math.
- User manual check OK on 2026-10-11.

## 2026-10-12 ingest: RGBA16F masking brush composite (phase 4.106)

- Masked RGBA16F strokes use the GPU brush; the masking composite repeats
  `KisMaskingBrushCompositeOp<half>` bit for bit
  ([gpu-engine.md](../gpu-engine.md), "Masking brush";
  [history](history/gpu-phases-4.93-.md#rgba16f-masking-brush-composite-phase-4106)).
- RGBA16F masked 300px textured stroke: CPU brush (the only path before)
  129.5 ms, GPU brush 36.4 ms.
- Lesson: the half arithmetic rules ([gpu-engine.md](../gpu-engine.md),
  "RGBA16F image tips and textures") carry over to any `half` composite.
- User manual check OK on 2026-10-12.

## 2026-10-12 ingest: missing Layers docker thumbnails

- `KisLayerThumbnailCache` keyed its records by `KisNodeWSP`; a destroyed
  node's key compared as `nullptr` and hid other layers' thumbnails (1x1
  placeholder dots). Keyed by address now, with the weak pointer in the
  record; test `KisLayerThumbnailCacheTest`.
- Lesson: [weak pointers as ordered map keys](pitfalls/weak-pointer-map-keys.md).
- Not related to the GPU engine: GPU strokes update thumbnails correctly.
  Thumbnails of GPU-composited groups take longer (52 ms in a probe) and
  switch to the coarse bounds mode, as upstream does for slow layers.

## 2026-10-12 ingest: FreehandStrokeTest repaired

- The four long-standing `FreehandStrokeTest` failures were stale or missing
  references and a missing resource, not regressions
  ([build-format-test.md](pitfalls/build-format-test.md), Tests): textured 17
  and Mix dull references regenerated from the deterministic current
  results, `freehand-lod` references added, the LOD tests seeded and given
  the Krita 3 bundle. 15 full runs pass.
- Open: an intermittent tile-sized loss in the LOD auto-brush stroke (3 of
  92 runs earlier, 0 of 95 later); cause unknown.
- Lesson: before blessing references, check determinism (identical output
  over runs) and look at the image; a 0x0 reference means a missing file.

## 2026-10-12 query: intermittent loss of part of a Wash stroke

- Reproduced in one process (about 1 in 2,500 strokes under load), not
  LOD-specific; localized to the final merge or the following projection
  update; the Solstice scheduling, GPU merge and tile clone changes ruled
  out ([build-format-test.md](pitfalls/build-format-test.md), Tests, Open).
  The root cause is not found; the investigation stopped here.
- Lesson: summed or per-process rates mislead; an in-process repetition
  loop with background CPU load turned a 1-in-30 process failure into a
  measurable rate, and toggling suspects by environment variables in one
  build compared them quickly.

## 2026-10-12 ingest: remaining blend modes (phase 4.107)

- RGBA16F brushes use the GPU in every GPU blend mode; the HSI/HSL/HSV
  families and HSY Tint and increase/decrease modes run on the GPU for
  layers and brushes ([gpu-engine.md](../gpu-engine.md), "Remaining blend
  modes (phase 4.107)";
  [history](history/gpu-phases-4.93-.md#remaining-blend-modes-phase-4107)).
- Lessons ([cpu-gpu-bit-parity.md](concepts/cpu-gpu-bit-parity.md),
  techniques 9-11): the composite type of float is float; the NVIDIA driver
  fuses multiply-adds despite `precise`; per-dab debugging with ULP-scaled
  GPU intermediates finds a 1-ULP drift quickly. Modes already enabled
  without tests had drifted; add a test row whenever a mode is enabled.

## 2026-10-13 ingest: all other blend modes (phase 4.108)

- Nearly every blend mode runs on the GPU
  ([gpu-engine.md](../gpu-engine.md), "All other blend modes (phase 4.108)";
  [history](history/gpu-phases-4.93-.md#all-other-blend-modes-phase-4108)).
- Lessons ([cpu-gpu-bit-parity.md](concepts/cpu-gpu-bit-parity.md),
  techniques 12-14): check `KoColorSpaceMaths` specializations before
  reproducing a helper (`clamp<float>` and `clamp<half>` do nothing);
  GLSL transcendental functions need accurate replacements; compare NaN as
  equal and print inputs and outputs of the worst pixel in failure messages.

## 2026-10-13 ingest: precise contraction audit (phase 4.109)

- The driver keeps `precise` in small shaders but fused it in the real blend
  code ([gpu-engine.md](../gpu-engine.md), "Precise contraction audit
  (phase 4.109)"; [history](history/gpu-phases-4.93-.md#precise-contraction-audit-phase-4109));
  `testBlendProbe` is the reproduction, `roundedProduct()` the remedy, now
  also in the F16 lerps, F16 Alpha Darken and Liquify.
- Lesson ([cpu-gpu-bit-parity.md](concepts/cpu-gpu-bit-parity.md),
  technique 10): a minimal reproduction can hide a context-dependent driver
  behavior; keep the reproduction that calls the real code. Updated the
  phase numbering page ([gpu-phase-numbering.md](decisions/gpu-phase-numbering.md)).

## 2026-10-13 ingest: pre-release review

- Three parallel read-only audits (public docs, interface text, visual
  assets) found stale GPU statements, development-diary text and internal
  links in the user guides, leftover "Krita" text, Krita's bug tracker in
  Help > Report Bug, Krita shortcuts in the ZIP, a gray-icon trap for stable
  builds and old Krita document icons inside the application; fixed and
  recorded in [the branding checklist](../solstice-visual-branding-todo.md),
  "Pre-release review (2026-10-13)", with the open decisions.
- Lesson: user guides written phase by phase accumulate history; rewrite
  them for the reader before a release and archive the history
  ([archive](history/gpu-user-guide-archive.md)). Lesson: a bash heredoc
  with Python string literals turns a backslash followed by r in Windows paths into a carriage
  return; write such scripts to a file.

## 2026-10-13 ingest: pre-release decisions

- The user decided the open review items: the installer and MSIX are
  rebranded (a new Solstice NSIS script that never touches Krita), the
  welcome page loses the upstream support and manual links, saved files keep
  naming Krita, the About data gets a description and one copyright text,
  names stay, and the Vision ML guide is expanded
  ([branding checklist](../solstice-visual-branding-todo.md), "Pre-release
  review (2026-10-13)").
- Lesson: an inherited installer is not just strings; Krita's also removed
  Krita installations and took machine-wide integration, so a rebrand meant
  a smaller script of Solstice's own.

## 2026-10-13 ingest: brush stroke layer selection moves and record check

- A user's layer enlarged blurry: Move Tool selection moves had cut and
  pasted pixels without moving the record, so the redraw check failed and
  the layer was scaled as pixels, noticed only after scaling. Selection
  moves now move the strokes wholly inside the selection (last in the
  order, as the pasted pixels lie on top), and a background check after
  non-brush edits warns with a canvas message and a layer icon badge
  ([plan](history/brush-stroke-layer-development.md), "選択範囲の移動と記録の照合").
- Diagnosis method: render each recorded stroke alone and measure the share
  of its own opaque pixels that differ; whole strokes at 100% point to an
  edit that moved pixels, not to brush nondeterminism.
- Pitfalls: a queued Qt event that owns a KisNodeSP deadlocks at exit (the
  event is destroyed under Qt's posted-event lock, and the node's QObject
  destructor takes it again); and changing a kritaui class layout requires
  reinstalling the plugins, because tests load `_install` plugins built
  against the old size (heap corruption in an unrelated place).
- Follow-up the same day: a layer still enlarged blurry after the warning
  and an undo. Its brush had a texture, and the layer had been moved; the
  texture is anchored to the canvas (`X - OffsetX`), so drawing a moved
  stroke again picked another part of the pattern (small alpha
  differences on every line). Redraws now move the texture offset with
  the stroke. Lesson: a redraw must reproduce every canvas-anchored input
  of a dab (texture, and anything else keyed to image coordinates), not
  only the dab positions.

## 2026-10-13 ingest: brush stroke layer partial redraw

- Scaling a brush stroke layer now draws the strokes again where the layer
  still matches its record and transforms only the mismatching part as
  pixels (grown 2 px, feathered, blended with `COMPOSITE_COPY` through the
  mask); most of the layer mismatching still falls back to pixels. The
  callers pass their own pixel transform so the fallback part looks as it
  did ([plan](history/brush-stroke-layer-development.md), "一致しない部分だけ画素で拡大する").
- Lesson: when a fallback replaces a whole result, ask whether the check
  that triggers it can say where it failed; the mismatch mask was already
  computed and only needed to be kept.

## 2026-10-13 ingest: 0.2.0-beta, main branch, package root launcher

- The version label is `beta` (0.2.0-beta, [versioning](../versioning.md)).
  The GitHub Actions package name and BUILD-INFO carry the version.
- `main` is the primary and default branch, created from `krita-sol-gpu`,
  which is retained and no longer updated (AGENTS.md branch policy).
- The ZIP root has `Solstice.exe`, a small launcher for `bin\solstice.exe`
  ([executable name](../executable-name.md)). Lesson: a helper executable
  placed outside `bin` must not import the toolchain's runtime DLLs
  (llvm-mingw's `libc++.dll`); link it statically and check its imports with
  `llvm-objdump -p`. A stand-in target that records its command line tests a
  launcher without starting the application.

## 2026-10-13 ingest: Windows CI dependency lock refresh

- Every locked KDE registry package had been removed (HTTP 404), and only
  the branch-scoped cache on `krita-sol-gpu` kept builds working. The lock
  is regenerated by `build-tools/github-actions/refresh-dependency-lock.py`
  ([GitHub Actions](../github-actions.md), "Lock refresh"). It is a
  dependency upgrade (Boost 1.90, Eigen 5, exiv2 0.28, FFmpeg 8, Imath
  split out), not just a rebuild.
- Lesson: the KDE registry keeps only recent dependency builds, and Actions
  caches are per branch, so a new default branch, or a cache unused for a
  week, exposes a stale lock at once. Refresh the lock before a release,
  and read the dependency recipe diff between the old and new source
  revisions to know what is really changing.

## 2026-10-13 ingest: welcome page Solstice releases

- The welcome page News is split: Krita news above, the Solstice
  repository's GitHub releases (Atom feed) below, both behind the existing
  opt-in news switch ([welcome news](../welcome-news.md)). KisRssReader
  reads Atom entries now.

## 2026-10-13 ingest: Windows dependency mirror and weekly check

- Permanent fix for the dependency registry removals: a public mirror
  repository, `udtren/solstice-deps`, holds each locked set as release
  assets; the bootstrap prefers it, and a weekly workflow checks the mirror
  and the registry ([GitHub Actions](../github-actions.md), "Dependency
  mirror"). Lesson: a mirror repository's own workflow can upload to its
  own releases with the built-in token, so no cross-repository secret is
  needed.

## 2026-10-14 ingest: 0.2.0-beta release, launch, Python plugins, beta.2

- 0.2.0-beta was published as a GitHub prerelease and the website went live
  at solstice.tidalboxstudio.com (Cloudflare Workers, `develop` merged into
  `main`). The user then found no Python Plugin Manager: the CI build had
  always configured without the Python plugins
  ([GitHub Actions](../github-actions.md), "Python plugins"). 0.2.0-beta.2
  is the corrected build.
- Lesson: an optional feature that configure drops silently must be checked
  in CI like the GPU engine is, or a release can ship without it unnoticed;
  check what the published package contains against a local build, not only
  that the build succeeds.

## 2026-10-14 docs: original plugin repositories

- The user guides of the features ported from Python plugins (Quick Access,
  Lazy Tools, Rest Note, Asset Library, Vision ML) now point to the original
  plugin repositories for details (user request); the guides cover the
  native versions and where they differ.

## 2026-10-14 docs: Krita User Manual and the website

- README, the guide index and the website point to the Krita User Manual
  (`https://docs.krita.org/en/user_manual.html`) for the basics of using
  the application (user request); Solstice's guides cover what it adds.
- README's Project page links the live website instead of calling it
  planned; AGENTS.md's README rule names the website.

## 2026-10-14 release: 0.2.0-beta.2

- GitHub Release `v0.2.0-beta.2` (prerelease, commit `9224a5d118`) was
  published; the user confirmed the Python Plugin Manager in its package
  ([GitHub Actions](../github-actions.md), "Python plugins"). The
  `v0.2.0-beta` notes now say it is superseded, and the merged
  `ci/python-plugins` branch was deleted.

## 2026-10-14 ingest: upstream selective intake

- New decision page [upstream-selective-intake](decisions/upstream-selective-intake.md):
  weekly upstream review by Hermes Agent, user decision, cherry-picks by
  Claude; `AGENTS.md` Branch policy and index, new
  [upstream-intake.md](../upstream-intake.md) (procedure and ledger),
  `development-workflow.md` upstream section marked historical.
- Validation run 2026-W42 on the DGX share: 70 commits, 32 reviewed in 16
  items; series dry runs and an isolated object directory were needed.

## 2026-10-14 intake: upstream 2026-W42

- Adopted items U-2026W42-01 to 06 (nine upstream commits: thumbnail cache
  assert, animation curves scrolling, AssistantsToolOptions.ui class name,
  perspective transform conditions, second-wheel horizontal scrolling, PSD
  group collapse and layer locks); every other W42 candidate rejected by
  the user. Ledger in [upstream-intake.md](../upstream-intake.md).
- Applying from the shallow share mirror: `git fetch` would make this
  repository shallow, so commits are applied with the share's
  `scripts/intake.sh` (`git am -3 --keep-non-patch`; plain `git am` drops
  `[psd]`); recorded in
  [upstream-selective-intake](decisions/upstream-selective-intake.md).
- `kis_psd_test` loads the PSD import/export plugins from the install tree:
  the new round-trip tests failed until `libs/psd` and `plugins/impex/psd`
  were installed.

## 2026-10-14 release: 0.2.0-beta.3

- GitHub Release `v0.2.0-beta.3` (prerelease, commit `c89bc02475`, Actions
  run 38503291774): the 2026-W42 upstream intake. Package checked: checksums,
  5,300 ZIP entries intact, Python plugins and PSD plugins present.
- Website `solstice/src/site.ts` updated and `develop` merged into `main`;
  the live Download page showed `0.2.0-beta.3` a few minutes later. New rule
  (user decision): every release is followed by the website update
  ([versioning](../versioning.md), "Releasing").
- `SHA256SUMS.txt` has CRLF line endings: check it with
  `tr -d '\r' < SHA256SUMS.txt | sha256sum -c -`.

## 2026-10-14 docs: other GPUs are untested, not CPU-only

- The README, the GPU engine guide and the website had implied that other
  GPUs are rejected and Solstice falls back to the CPU. The code only
  requires Vulkan 1.3 features (`KisGpuContext.cpp`); `isBlackwell()` just
  logs a warning. The wording is now "the only tested GPU; other GPUs are
  untested" (user decision; no call for reports). Check the device selection
  code before describing hardware support.

## 2026-10-14 fix: Python bindings return bool from Node.save

- `Node.sip`, `Filter.sip` and `Scratchpad.sip` declared `void` for
  `Node.save()`, `Filter.apply()` and `Scratchpad.setScale()`, which return
  `bool` in libkis (upstream Krita bug). Python got `None`, and the external
  `krita-spine-export` plugin reported "Could not write PNG" after every
  successful export. A scan of all `.sip` files against `libs/libkis/*.h`
  found no other return-type mismatch. New pitfall
  [sip-return-types](pitfalls/sip-return-types.md): `.sip` edits do not
  trigger regeneration, and kritarunner cannot save files.

## 2026-10-14 fix: crash in enableDirtyRequests during repeated Node.save

- Solstice 0.2.0-beta.3 crashed (access violation reading
  `FFFFFFFFFFFFFFF0` in `KisImage::removeProjectionUpdatesFilter`, from
  `UpdateCommand::partB`) during repeated Python `Node.save()` on an RGBA
  float document. Cause: `KisImage::projectionUpdatesFilters` was
  unsynchronized, and the GUI thread's non-const iteration in
  `refreshGraphAsync()` (from `initialRefreshGraph()` right after the
  asynchronous `cropImage()` in `Node::save()`) detached the never-allocated
  vector while a stroke worker appended the drop-all filter. Not
  GPU-specific. The vector is now guarded by a mutex, and readers iterate
  a snapshot. New test `KisImageProjectionUpdatesFilterTest` (crashed
  before the fix), new pitfall
  [qt6-detach-on-iteration](pitfalls/qt6-detach-on-iteration.md).
- Checked in the dev build: 560 `Node.save()` calls (29 layers, 20 rounds)
  on an F32 document converted on open, 0 failures, no crash.

## 2026-10-15 release: 0.2.0-beta.4

- GitHub Release `v0.2.0-beta.4` (prerelease, commit `3575bbb59c`, Actions
  run 38584970834): the `Node.save()` crash fix and the Python `bool` return
  types. Package checked: checksums, 5,300 ZIP entries intact, Python
  plugins present. Website `site.ts` updated and published the same day.

## 2026-10-15 maintenance and beta.5 preparation

- Recorded the findings and regression coverage from the brush-layer, Quick
  Access, GPU conversion, and document-switch work in
  [maintenance-review-20261015](queries/maintenance-review-20261015.md).
- Prepared version `0.2.0-beta.5` for the user-requested push, Windows build,
  release distribution and corresponding website update. Build/publication
  outcomes will be recorded after verification.

## 2026-10-15 fix: Puppet Warp audit items (manually checked)

- Fixed the read-only audit's Puppet Warp items (stale Fast preview after
  Order, unlock keeping rotations, uncommitted click deletions, pixels deleted
  by the solid-triangle cell filter, damaged mesh strings, Accurate preview of
  transform masks, rotation wrap, and smaller items); details in
  [puppet-warp.md](../puppet-warp.md).
- New pitfall [transform-tool-input](pitfalls/transform-tool-input.md).

## 2026-10-15 fix: brush stroke layer audit items (manually checked)

- Fixed the read-only audit's brush stroke layer items: Multibrush records
  rejected on load (limit 64, now 4096), canvas mirror recorded (format
  version 3), Instant Preview selection moves, cancelled continued
  transforms, the record check skipping unrecorded edits (recorded-change
  scopes), LOD state leaking into the check, the Gradient tool, stalled
  checks of removed layers, and smaller items; details in
  [brush-stroke-layer-plan.md](history/brush-stroke-layer-development.md) ("監査の修正").

## 2026-10-15 release: 0.2.0-beta.5

- GitHub Release `v0.2.0-beta.5` (prerelease, commit `dd9e48c152`, Actions
  run 38669973004): RGBA16F conversion, per-canvas tool state, Quick Access
  hold ownership, and the Brush Stroke Layer and Puppet Warp audit fixes.
  Package checked: checksums, 5,300 ZIP entries intact, Python plugins
  present. Website `site.ts` updated and published the same day.

## 2026-10-16 release: 0.2.0-beta.6

- GitHub Release `v0.2.0-beta.6` (prerelease, commit `b7ee343e81fe`, Actions
  run 38833086246): Effects & Color, Color Reference with image drag and
  drop, Layer Comps and the CPU G'MIC runtime. Relevant local effects,
  composition, Lens Blur and G'MIC tests passed, including the real G'MIC
  runtime integration checks.
- The first cloud G'MIC build and package succeeded. Both ZIP checksums and
  CRCs passed; the application has 5,313 entries, including Python plugins,
  the new native plugins and the exact G'MIC source/patches/data. The packaged
  version command passed with a scratch profile. Details and SHA-256 are in
  [GitHub Actions](../github-actions.md#effects-layer-comps-and-gmic-package-check-2026-10-16).
- Recorded the user's documentation policy in
  [release-feature-documentation](decisions/release-feature-documentation.md):
  keep README's latest-release summary short, use `In development` before
  publication, and retain stable feature guides under `docs/`.
- Website published the same day: `tidalboxstudio-web` develop `792e60c`,
  production merge `a3c7383`. Cloudflare's production check succeeded.
  Verified beta.6 on the live home/download pages, the GitHub Release link,
  both new feature pages with their images, and their sitemap entries in a
  normal browser. README and the guide index now identify the published beta.

## 2026-10-16 tooling: translation catalogs (Simplified Chinese)

- Recorded the user's translation policy in
  [translation-policy](decisions/translation-policy.md) and
  `docs/agent/translations.md`.
- Added `dev-tools/translations/update_translations.py` (Windows replacement
  for `Messages.sh`) and merged `po/zh_CN/krita.po`: 9,664 translated (all
  previous translations unchanged), 577 fuzzy, 179 untranslated, 158
  obsolete. `msgfmt --check` and `ninja pofiles` passed; not installed.
- Pitfalls in [translation-extraction](pitfalls/translation-extraction.md).

## 2026-10-16 fix: strings outside the translation catalog (F1-F5)

- Audited Solstice C++ code for text that bypasses `i18n()`; results and the
  F1-F5 list in `docs/agent/translations.md` ("Strings outside the catalog").
  No Qt `tr()`; the standard action texts are covered by `.action` files.
- The Krita-profile import texts in `krita/main.cc` and the
  `KisSolsticeProfile` errors are built in for English, Japanese and
  Simplified Chinese (`builtInText()`, `textLanguageFor()`, tested in
  `KisSolsticeProfileTest`); Quick Access and Vision ML error details use
  `i18n()`. Catalog re-merged: 12 new strings, no translation changed.
- Built, `KisSolsticeProfileTest` and `QuickAccessCoreTest` passed;
  kritaglobal, krita, Quick Access and Vision ML installed. The dialogs were
  not checked interactively.
- Updated [translation-extraction](pitfalls/translation-extraction.md).

## 2026-10-16 translation: zh_CN batches 1-2 (shared strings, Quick Access)

- Translated 89 Krita -> Solstice renames (old translation with the same
  rename), 173 shared strings and 220 Quick Access strings in
  `po/zh_CN/krita.po`: 10,146 translated, 183 fuzzy, 103 untranslated; no
  previous translation changed. `msgfmt --check` and `ninja pofiles`
  passed; `krita.mo` installed. Not checked in the interface yet.
- Terminology choices (配置方案, 文字标签, 标签页, English feature and docker
  names) are in `docs/agent/translations.md` ("Rules for translating").
- Left: Solstice filters, Rest Note, Asset Library, Vision ML, GPU, Layer
  Comps, Transform Tool (286 strings).

## 2026-10-16 translation: zh_CN batches 3-9 (filters, Rest Note, Asset Library, Vision ML, GPU, Layer Comps, Transform Tool)

- Translated the Solstice filters (127), Rest Note (38), Asset Library (34)
  and Vision ML (34) strings: catalog 10,379 translated, 30 fuzzy, 23
  untranslated; no previous translation changed. `msgfmt --check` and
  `ninja pofiles` passed; `krita.mo` installed. Not checked in the
  interface yet.
- Filter names Solstice added stay in English (including Background
  Removal); the list is in `docs/agent/translations.md`.
- Then batches 7-9: GPU settings and messages (24), Layer Comps (15),
  Transform Tool / Puppet Warp (14). The `zh_CN` catalog is complete:
  10,432 translated, 0 fuzzy, 0 untranslated; `msgfmt --check` and
  `ninja pofiles` passed; `krita.mo` installed.

## 2026-10-16 docs: interface languages (A5)

- Added hand-off checklist step 7 (update and translate the catalog) to
  `development-workflow.md`, the user guide `docs/languages.md` (guide
  index), a README "In development" entry and a "Supported environment"
  language line, and the translation touch points in `feature-inventory.md`.
- At the next release: move the README entry into the release summary and
  mention the machine-translated Simplified Chinese interface in the GitHub
  Release notes.

## 2026-10-16 translation: Layer Comps terminology in zh_CN

- Changed the 14 inherited "composition" entries of the Layer Comps docker
  (context menu, export, `krita.action`, the export warning) from 图层显示方案
  to Layer Comp, matching the docker's newer strings. Catalog still 10,432
  translated; `krita.mo` rebuilt and installed.

## 2026-10-16 release: 0.2.0-beta.7

- Released GitHub Release `v0.2.0-beta.7` (prerelease, commit `53685b8aae`,
  run 38851516022): the complete Simplified Chinese interface. Package
  checks in [GitHub Actions](../github-actions.md#simplified-chinese-package-check-2026-10-16);
  the packaged `zh_CN` catalog is identical to the checked one.
- README now summarizes beta.7; the guide index marks Interface languages as
  added in 0.2.0-beta.7.
- Website: `site.ts` points to beta.7 and the Simplified Chinese pages are
  published with it (see the website repository's `docs/solstice-site.md`).

## 2026-10-16 maintenance and feature-branch policy

- Consolidated the user-verified native-tool refactors: Asset Library shared
  services; Quick Access settings/profiles/item editing, Grid Edit, Quick Adjust,
  palette and gesture responsibilities; Rest Note, Lazy Tools and Brush Stroke
  Layer. Feature documents record build, install, regression and manual results.
- Captured [native refactor boundaries](concepts/native-refactor-boundaries.md):
  preserve compatibility adapters and QObject/deferred-callback ownership.
- Recorded the user's [feature-branch policy](decisions/feature-branch-workflow.md):
  push a feature branch and merge into main through a PR, including releases and
  documentation. Preparing 0.2.0-beta.8 through this workflow.

## 2026-10-16 release: 0.2.0-beta.8

- Published [v0.2.0-beta.8](https://github.com/udtren/Solstice/releases/tag/v0.2.0-beta.8)
  from PR #3's merge commit `4e92a41ee78c`; CI run 38872500400 passed.
  Package and local regression evidence is recorded in
  [GitHub Actions](../github-actions.md#native-tools-maintenance-package-check-2026-10-16).
- README and the guide index now link to the published maintenance release.
  Post-release documentation also uses a feature-branch PR, preserving the
  [branch policy](decisions/feature-branch-workflow.md).
- The release tag stays at the tested build commit; subsequent documentation
  commits do not replace or move it. Website publication follows the release
  using `develop` and a pull request into the website's `main`.

## 2026-10-16 documentation ownership and role cleanup

- Recorded [repository-owned documentation](decisions/documentation-source-of-truth.md):
  originals stay with the code. Added the [maintenance rules](../documentation.md)
  and [agent guide](../README.md), distinguishing current references, mixed
  plan/references, superseded proposals and history.
- Replaced AGENTS' duplicated feature progress with stable links. Corrected
  active configuration/resource guidance, translation-catalog ownership,
  menu-editing guidance, the process check and inherited upstream-merge advice;
  aligned both README download links with beta.8.
- Preserved the expired GPU handoff and accumulated per-phase source inventory
  as indexed archives. Extracted the Brush Stroke Preview maintenance contract
  from its original design, corrected its cache path against
  `KisBrushStrokePreviewCache.cpp`, and retained dated verification evidence.
- Validation: local document/image targets and heading references checked;
  wiki metadata and index coverage checked; all three archived bodies compared
  against the source revision (only relocation links adjusted). `git diff
  --check` passed. Documentation only: no new native build or interactive
  verification is claimed. No site generator or publication was introduced.

## 2026-10-16 documentation: Brush Stroke Layer reference and history

- Extracted the [maintenance reference](../brush-stroke-layer.md) after checking
  recording, replay, transforms, serialization and monitor lifetime against the
  current code. Preserved the complete 767-line original in
  [development history](history/brush-stroke-layer-development.md); the old plan
  path remains a pointer. Indexes and current source/document references now
  use the maintained owner; historical log citations reach the archive.
- Updated [the documentation decision](decisions/documentation-source-of-truth.md)
  with the extraction lesson: later corrections and implementation take precedence
  over early proposals, while pending/manual verification retains its original
  scope. Corrected obsolete brush-tip/ABR embedding comments in the source.
- Validation: archived body exactly matches the source revision; local links,
  heading targets and wiki metadata/index coverage pass. Changed C++ files
  differ only in comments, with changed-line clang-format checks passing;
  `git diff --check` passes. No native behavior, format or user workflow changed,
  and no new native build, installation or interactive verification is claimed.

## 2026-10-16 documentation: ABR import reference and history

- Extracted [ABR import](../abr-import.md) from the mixed plan after checking
  parser, collection, converter and storage behavior. Preserved the full
  286-line original in [development history](history/abr-import-development.md),
  adjusting only two relocation links; the old plan path remains a pointer.
- Current references now own final texture/color/scatter mapping, resource
  identity and reload, folder tags, test scope and pending real-file checks.
  Aligned the user guide with the implemented 16-bit precision, naming,
  computed-only-file limitation and non-exhaustive diagnostics. No behavior
  changed. Source comments now link to the current reference and accurately
  scope the parser's limits.
- Extended [the documentation decision](decisions/documentation-source-of-truth.md):
  separate version support from content coverage, approximations from omissions,
  and synthetic tests from real-file verification.
- Validation: original archive body matches after the two link relocations;
  local links/heading references and wiki metadata/index coverage pass. The
  seven changed C++ files differ only in comments; changed-line clang-format
  and `git diff --check` pass. No native build, installation or interactive
  verification was run for this documentation-only extraction.

## 2026-10-16 documentation: Brush option shared model reference and history

- Extracted [the maintained reference](../brush-option-shared-model.md) after
  comparing the complete plan and phase 0 investigation with current code.
- Preserved both original bodies in history and retained their old paths as
  pointers; updated indexes, source comments and stale Tool Options checks.
- Lesson: derive current contracts from final implementation and later fixes,
  including dependent reads after external changes, not only the original
  write design. See [the documentation decision](decisions/documentation-source-of-truth.md).
- Validation: both archived bodies match their source revision (935 and 370
  lines); 112 Markdown files, 635 local references and 153 heading references
  pass checks, as do wiki metadata/index coverage and `git diff --check`.
  All 46 changed C++ files and 12 CMake files differ only in comments;
  changed-line clang-format checks pass. Historical build/manual results remain
  dated evidence; no new native or interactive verification is claimed.

## 2026-10-16 documentation: Solstice interface reference and history

- Extracted [the interface maintenance reference](../ui-modernization.md)
  and preserved the complete original plan in
  [development history](history/ui-modernization-development.md), adjusting
  only relative links. The old path remains a pointer.
- Resolved default-off proposals against embedded defaults and current read
  fallbacks; distinguished explicit imported settings from absent keys,
  style geometry from window layout, and current behavior from unverified
  display scales. Corrected the user guide's radio-button description.
- Extended [the documentation decision](decisions/documentation-source-of-truth.md)
  with the lesson to trace defaults through both initialization and read paths.
- Validation: archival body preservation, local links/headings, wiki metadata
  and index coverage, comment-only C++ changes, changed-line clang-format
  and `git diff --check`. No native build, installation or new interactive
  verification is claimed.

## 2026-10-16 documentation: settings/profile reference and history

- Rewrote [Settings location](../settings-location.md) as the maintained
  reference at its existing path and preserved the original investigation,
  proposals and phase results in
  [development history](history/settings-location-development.md).
- Checked startup ordering, KConfig default mounting, import/cleanup callers,
  shared custom resources, different-drive fallback and reset boundaries.
  Updated the user guide and obsolete phase references accordingly.
- Recorded the lesson in [the documentation decision](decisions/documentation-source-of-truth.md):
  broad migration guarantees need the actual caller and fallback behavior.
- Validated all 629 original lines, 715 local references (including 156
  heading references) across 115 Markdown files, wiki metadata/index coverage,
  comment-only C++/CMake edits, changed-line clang-format and `git diff --check`.
  No runtime changes or fresh native/interactive verification are claimed.

## 2026-10-16 documentation: CPU effects and G'MIC reference split

- Extracted [native CPU effects](../cpu-effects.md) and [G'MIC integration](../gmic.md)
  as separate maintenance owners. Preserved the complete 1,296-line plan,
  phase results and timing tables in [development history](history/cpu-effects-and-gmic-development.md);
  the original plan path remains a pointer.
- Retained persisted IDs/settings, pixel/alpha/halo and transaction contracts,
  native regression checks, runtime ABI/ownership, source pinning and packaging.
  Updated feature indexes, build notes and user-guide links.
- Reconciled the old cloud-unverified wording with the later beta.6 build and
  package record; rechecked run 38833086246 as successful at its recorded commit.
  Cloud GUI/runtime tests remain disabled. Clarified G'MIC's visible/all-layer
  scope and profile paths, including independence from custom Resource Folder.
- Recorded the lesson in [the documentation decision](decisions/documentation-source-of-truth.md):
  component boundaries and later release evidence matter more than plan layout.
- Validation: exact archival-body preservation, Markdown local links/headings,
  wiki metadata/index coverage and `git diff --check`. Changes are documentation
  only; no fresh native build, installation or interactive verification is claimed.

## 2026-10-16 documentation: illustration filters reference and history

- Extracted [Illustration filters](../illustration-filters.md) as the current
  owner for the five native filters, shared scalar CPU helpers, configuration
  compatibility, alpha/LOD contracts, UI lifetime and regression checks.
- Preserved all 1,095 original lines in [development history](history/illustration-filters-development.md),
  adjusting only relocated links. The old plan path remains a pointer.
  Repaired user-guide, inventory and cross-feature references; removed the
  now-empty list of mixed references from the agent guide.
- Kept Line Art's interactive/real-artwork verification pending and Drop
  Shadow's optional on-canvas handle deferred. Earlier Glow LOD and blur
  proposals do not override full-resolution processing or the large-radius
  three-box path.
- Added the extraction lesson to [the documentation decision](decisions/documentation-source-of-truth.md):
  numerical halos and per-feature alpha/UI boundaries must survive summaries.
- Validation: archival-body comparison, local Markdown links and headings,
  wiki metadata/index coverage and `git diff --check`. Documentation only;
  no native build, installation or new interactive verification is claimed.

## 2026-10-16 documentation: cross-document consistency audit

- Audited current documentation navigation and searched the user/agent guides
  for obsolete branch/profile paths, release/version claims, build limitations,
  pending checks and expired handoff wording. Compared identified discrepancies
  with maintained references, release records and the relevant source paths.
- Corrected [trial-build instructions](../../test-builds.md): Python support
  is included, artifact names carry a run number, and published downloads are
  separate from expiring Actions artifacts. Checked the workflow and build
  script against the existing package verification records.
- Reconciled [Color Reference](../color-reference.md)'s synchronous processing
  description with its widget-bound deferred import callback; replaced the
  expired commit/ingest handoff with release provenance. Interactive acceptance
  remains pending. The source still uses `QTimer::singleShot(0, this, ...)`.
- Scoped [Qt observations](concepts/qt-numeric-and-geometry.md) to the recorded
  local version; corrected wiki index descriptions and removed the duplicate
  current-release number from [Versions](../../versioning.md).
- Added the review lesson to [the documentation decision](decisions/documentation-source-of-truth.md)
  and the [maintenance checklist](../documentation.md). Historical bodies and
  dated test/benchmark results are unchanged. This pass is not an exhaustive
  source-level audit of every feature or new native/interactive verification.
- Validation: 121 Markdown files, 833 local references (including 167 heading
  references), wiki metadata/index coverage and `git diff --check` passed.
  All files under `wiki/history/` remain unchanged.

## 2026-10-16 documentation: repository checker and PR workflow

- Added the [repository checker](../../../dev-tools/docs/check_docs.py),
  pinned parser dependencies and regression fixtures; local usage, scope and
  limitations are in [Documentation maintenance](../documentation.md#automated-checks).
- Added a lightweight [PR workflow](../../../.github/workflows/docs-check.yml)
  for every PR targeting main, plus manual dispatch. It checks links, images,
  heading anchors, wiki schema/index coverage and changed whitespace without
  building or launching the application.
- Fixed seven metadata errors exposed by YAML parsing and related-page
  resolution: three source strings need quoting and four related paths need
  page-relative resolution. Historical bodies and technical claims are unchanged.
- The regression fixtures exercise malformed YAML, missing links/anchors/images,
  case mismatches, missing index entries, duplicate/Unicode headings, escaped
  paths, reference links, code examples and committed whitespace failures.
- Local validation: 15 regression tests passed; 121 Markdown files and 870
  local references (173 heading references) passed. Workflow YAML parsed and
  `git diff --check` passed. The PR template now names main as its target.

## 2026-10-16 documentation: GPU maintenance and work-order separation

- Extracted the current [GPU maintenance contract](../gpu-engine.md) from the
  mixed architecture/phase diary. Corrected obsolete opt-in, float-depth,
  channel-mask, scratch-projection and shared-image canvas claims against the
  committed implementation. Retained settings, tile ownership, synchronization,
  failure/save boundaries, test targets and manual checks.
- Replaced [GPU priorities](../gpu-work-priorities.md)'s accumulated diary with
  delivered scope, unfinished candidates and explicit user deferrals. The
  post-4.100 CPU latency remains unmeasured; failure/save UI acceptance remains
  pending. No new implementation or manual acceptance is implied.
- Preserved both complete originals in frozen snapshots:
  [engine development](history/gpu-engine-development.md) and
  [work-order development](history/gpu-work-priorities-development.md).
  Only actual Markdown link destinations were relocated. Existing phase history
  bodies remain unchanged.
- Updated navigation, the documentation lesson and phase-number allocation:
  check current records and concurrent reservations instead of copying a
  supposedly next-free number into a second document.
- Scope is main at `cc2445cc4a521d58ae0904079ee67354667b3eb6` (through 4.109);
  unmerged work in other checkouts is not imported. Source checks covered gates,
  projection, canvas transfer, dab layout, update scheduling and worker fallbacks.
  This is documentation-only, with no native build or installation.
- Validation: the repository checker passed for 123 Markdown files and 1024
  local references (281 heading references); staged whitespace checks passed.
  Compared both archive bodies with their base-commit originals after link
  relocation and confirmed the pre-existing history files were unchanged.

## 2026-10-16 documentation: GitHub Actions operations and history

- Separated [current build operations](../github-actions.md) from the complete
  [trial/package history](history/github-actions-development.md), preserving
  the original body with relocated Markdown links.
- Current guidance retains manual dispatch, pinned dependency/cache rules,
  mirror refresh, Python/GPU/G'MIC requirements and package verification.
  It distinguishes PR documentation checks, Windows compilation/packaging,
  local regression coverage and interactive acceptance.
- Updated release-evidence links and retained the three historical check
  anchors used by older log entries. No workflow or build behavior changed.

## 2026-10-16 Clone Layer measurements and GPU copy (phase 4.110)

- Added [Clone Layer updates](benchmarks/clone-layer-updates.md): a source
  stroke costs a clone a second walker; offset clones downloaded the GPU
  brush's source tiles; masks and nesting measured.
- Phase 4.110: offset clones without masks copy on the GPU
  (`docs/agent/clone-layer.md`); the next phase number is 4.111.
- Recorded the partial-tile projection clear in GPU merges as an open
  candidate.
- Manual check found a Move Tool "Internal Error" when editing the X/Y
  boxes: an upstream bug (`commitChanges()` without a stroke), visible
  because Solstice shows safe asserts that release Krita hides. Fixed in
  `kis_tool_move.cc` (feature inventory, "Undocumented custom changes").

## 2026-10-16 Partial-tile projection clears on the GPU (phase 4.111)

- Phase 4.111: `KisAsyncMerger::setupProjection()` hands unaligned clears of
  GPU-resident projections to `KisGpuMergeBatch::deferClear()`; the first
  GPU composite fills the rect with the default pixel
  (`docs/agent/gpu-engine.md`). The next phase number is 4.112.
- [Clone Layer updates](benchmarks/clone-layer-updates.md): new "after
  phase 4.111" tables; unaligned dabs without masks download nothing and
  take about 0.2-0.4 ms per dab.
- Recorded in the history page: an adjustment layer as the first leaf reads
  the projection on the CPU right after `setupProjection()` (the merger's
  flush for it comes before), so that case keeps the CPU clear.
- `clone-layer.md` remaining candidate 1 marked done.

## 2026-10-16 duplicated layer thumbnails

- Measured why a duplicated layer's Layers docker thumbnail appeared late:
  the node juggler keeps its stroke open for about 4.5 s and idle tasks wait
  for it; generating the thumbnail takes about 2 ms. Recorded as
  [idle tasks wait for every open stroke](pitfalls/idle-tasks-wait-for-open-strokes.md).
- `KisLayerThumbnailCache` now draws a provisional thumbnail for added nodes
  on a worker thread (about 30 ms after a duplicate); the idle task still
  regenerates it. Test `testDuplicateGetsThumbnailWhileJugglerStrokeIsOpen`;
  opt-in `benchmarkDuplicateThumbnail` (`KRITA_THUMBNAIL_BENCHMARK=1`).

## 2026-10-16 release: 0.3.0 preparation

- Integrated PRs #5, #7 and #8 in dependency order, preserving current
  documentation ownership and both sides of appended history. Each updated
  PR passed the documentation workflow; native changes retained their existing
  regression evidence. PR #8's real-app acceptance is still unrecorded.
- Set the Solstice version to 0.3.0 with an empty prerelease label and build
  digit 0, at the user's request. The Krita compatibility version is unchanged.
- Updated the [version policy](../versioning.md) and user explanation: a
  regular release may have a 0.x version. README keeps 0.3.0 marked in development
  until the verified package is actually published.
- Build/package validation and release publication are pending; this entry
  does not claim new interactive verification.

## 2026-10-17 implementation: Reference Image Filters

- Added ordered native filter stacks, source preservation, KRA/KRF metadata and
  undoable editing. Preview overrides remain outside serialized state because
  autosave can run inside a modal event loop.
- Recorded [cache ownership](concepts/reference-image-filter-cache.md).
- Native builds and the dedicated regression test pass; translations and
  documentation validation pass. Interactive acceptance remains pending.

## 2026-10-17 release: 0.3.0 publication

- Published regular release `v0.3.0` at the exact verified build commit
  `f947bc31421b1b819336c2ad53489179a86999b1`, with all five assets and
  prerelease disabled. GitHub identifies it as latest.
- Recorded build identity, ZIP checks, packaged version smoke check,
  uploaded-asset hash/size comparison and verification limits in
  [0.3.0 release verification](history/release-0.3.0.md).
- Updated README, the user-guide index and version history after publication.
  Kept the Actions snapshot frozen and linked the new evidence separately.
- Existing feature regression/manual records remain distinct from CI package
  verification; #8's real-app acceptance is still unrecorded.

## 2026-10-17 implementation: reusable reference filter templates

- Added profile-wide named stack snapshots for reuse across images/documents.
  Hashed filenames keep labels separate from paths; atomic writes and explicit
  overwrite protect saved templates. Applied images own independent copies.
- Saving a template in the editor is a profile operation, separate from image
  Cancel/Undo. Recorded this boundary in the [cache concept](concepts/reference-image-filter-cache.md).
- Native builds, expanded regression test, documentation checker and translated
  catalog validation passed. Test installation updated; interactive acceptance
  remains pending in the [feature reference](../reference-image-filters.md).

## 2026-10-17 release preparation: 0.4.0

- User accepted the Reference Tool enhancement and requested it as website
  Highlight 09, with an illustrated overview in the repository and website.
- Bumped only the Solstice version to 0.4.0; release packaging/publication
  follows the [version procedure](../versioning.md). No new runtime claims.

## 2026-10-17 release: 0.4.0

- Published the regular latest release at the exact successful CI build commit.
  Recorded ZIP integrity, five uploaded asset digests, isolated version output
  and the distinction from existing feature regression/acceptance evidence in
  [release verification](history/release-0.4.0.md).
- Dependency-lock comparison must account for Windows checkout CRLF versus
  Git-blob LF while still rejecting any other content change.
- Replaced README's previous release summary with Reference Tool 0.4.0;
  the illustrated overview remains the ninth Highlights entry. Website
  publication follows the release, using the repository guides as the source.

## 2026-10-17 README: illustrated Highlights

- Moved Project page to the top, added a Contents list above What's new and
  replaced the Highlights bullet list with two-column image tables (New
  Features, Ported Plugins) plus Other Major Changes; removed Screenshots.
- `docs/images/Solstice_images.png` shows Puppet Warp despite its name; it
  replaces `docs/images/puppet-warp.webp` in `docs/puppet-warp.md`, and the
  `.webp` was removed.
- The effects guide shows each filter on one example portrait
  (`docs/images/20161016/`; `Normal.jpg` is the unfiltered original).

## 2026-10-17 docs: Puppet Warp image name

- Renamed `docs/images/Solstice_images.png` to `docs/images/puppet_warp.png`;
  README and `docs/puppet-warp.md` use the new name.

## 2026-10-19 upstream intake: Solstice-authored commits

- GitHub's Contributors list showed four Krita developers because the
  2026-W42 intake kept the upstream commit authors (`git am`). From now on
  each adopted commit is amended to the local author with an
  `Upstream-Author:` trailer (`docs/agent/upstream-intake.md`, step 4;
  [upstream-selective-intake](decisions/upstream-selective-intake.md)).
- At the user's request `main` was rewritten and force-pushed so that the
  nine W42 commits carry the local author too (`4e849ed12c` to
  `6dec99bbce`, identical trees). Release tags stay on the pre-rewrite
  commits; the old-to-new SHA table is on the decision page, and the
  ledger lists the new SHAs.
- New rule in `AGENTS.md` ("Commit authorship and Contributors"): the
  user `udtren` is the only human contributor; LLM agents may be listed.

## 2026-10-19 README: GPU and CPU coverage table

- The README's GPU engine section now opens with a table of what runs on the
  GPU and what stays CPU only, per area (color spaces, compositing, canvas,
  blend modes, brushes, tips, textures, masking brush, Transform Tool,
  filters, Clone Layers). Sources: `docs/gpu-engine.md`,
  `docs/agent/gpu-engine.md` ("Projection", "Pixel brush integration",
  "Transforms and Gaussian convolution").
- Two CPU-only cases the user guide did not list were added to it: layers
  moved by a distance that is not a multiple of 64 pixels
  (`KisGpuMergeBatch::tryAdd()`), and brush engines other than the pixel
  brush (only `plugins/paintops/defaultpaintops/brush` uses the GPU brush).

## 2026-10-19 Quick Access guide and Layer Comps image

- `docs/quick-access.md` is now a full user guide built from the Python
  plugin's README (`krita-plugin/quick_access_manager/README.md`), with its
  screenshots and GIFs copied to `docs/images/quick_access_manager/`. The
  text was checked against the native sources: menu and dialog labels come
  from `QuickAccessDock.cpp`, `QuickAccessGestureDialog.cpp` and
  `QuickAccessSettingsDialog.cpp`.
- Where the native version differs from the plugin README: the gesture key
  is typed into a field (no "Config Key" button); gesture, temporary-key and
  temporary-brush settings apply on Save without a restart (the key
  controller reads KConfig on every key event); only the HueSVC and Quick
  Brush Adjustments enable switches need a restart (read in
  `QuickAccessDockerPlugin.cpp`); brush rotation exists only in the HueSVC
  popup; the selection button of Quick Brush Adjustments only shows whether
  the selection outline is displayed.
- The README's Quick Access highlight uses `quick_access_manager/1_overview.png`;
  `ported_plugin/quick_access_manager.png` was removed. `docs/images/Layer_Comps.png`
  was replaced by the user. The website copies both images.

## 2026-10-21 feature: Remove Dust

- New Remove Dust Tool and Remove Dust filter (requested from CLIP STUDIO
  PAINT's Remove dust, Fill leftover and Select dust). The detector
  (`libs/image/KisDustDetector`) is shared; the tool lives in the Enclose and
  Fill plugin to reuse its enclosing subtools. Contract, source map and
  manual checks: [Remove Dust](../remove-dust.md); user guide
  `docs/remove-dust.md`.
- Tiling: connected-component analysis stays tile-invariant with a window
  margin of `dustSize + 1` and components that reach the window edge treated
  as too large; recorded as an invariant in the feature document.
- Pitfalls added to [Build, format and test pitfalls](pitfalls/build-format-test.md):
  defaulted smart-pointer parameters, const lambda captures, the filter
  registry in plugin tests, and per-case test output.

## 2026-10-21 release preparation: 0.5.0

- The user requested a release with Remove Dust as a new feature, illustrated
  with `docs/images/remove_dust.png` in README and on the website, and chose
  version 0.5.0.
- Bumped only the Solstice version; README marks 0.5.0 as in development until
  the GitHub Release exists ([version procedure](../versioning.md#releasing)).

## 2026-10-21 release: 0.5.0

- Published GitHub Release `v0.5.0` at `49697aadce6c` (run 39566003093) and
  the website's Remove Dust pages and version 0.5.0. Evidence:
  [0.5.0 release verification](history/release-0.5.0.md); ledger in
  [Versioning](../versioning.md#history).
- Lesson: `solstice.com --version` waits on the Krita-profile import prompt
  unless the legacy configuration and resource inputs are also isolated.

## 2026-10-24 fix: Quick Access icon items take one cell

- Adding an icon to an existing 2x1 Action or Docker item kept it 2x1, and
  Grid Edit cannot resize icon items. `normalizeIconItemSpans()`
  (`QuickAccessItemPresentation`) now shrinks them after property and
  Resources-dialog alias edits and when a profile loads. Contract and tests:
  [Quick Access](../quick-access.md); user guide `docs/quick-access.md`.
- Pitfall added to [Build, format and test pitfalls](pitfalls/build-format-test.md):
  `_build` compiles only the main checkout, so a worktree change was built
  out of tree from `_build`'s own ninja commands.

## 2026-10-24 feature: Lazy Tools export, presets and guide

- Fast Image Export gained registered folders (General > Custom; Browse…
  starts there, the chosen folder becomes the export folder), an optional
  export Name with Clear, an Export Region button and the Export icon.
  General > Custom gained the Rename Layer Presets editor (the Python Name
  List tab) and now scrolls. Contracts, keys and checks:
  [Lazy Tools](../lazy-tools.md); user guide `docs/lazy-tools.md`, rewritten
  with the user's screenshots and a list of plugin features not ported.
- Decisions (user): registered folders are only a starting point, never an
  export destination; the Browse button sits beside Registered folder and
  replaced a first "Open in Explorer" button; the guide and website present
  Fast Image Export, Rename Layer, color labels, selection masks, then the
  rest.
- Pitfalls added to [Build, format and test pitfalls](pitfalls/build-format-test.md):
  temporary export documents must copy the source's batch mode, accepting a
  `QFileDialog` from a test, and `clang-format-diff.py` needing
  `PYTHONUTF8=1`.

## 2026-10-24 release preparation: 0.5.1

- The user asked to release the Lazy Tools work as 0.5.1 and to include the
  Quick Access icon-span fix (PR #32, merged first). Only the Solstice
  version's `PATCH` changes; README marks 0.5.1 as in development until the
  GitHub Release exists ([version procedure](../versioning.md#releasing)).

## 2026-10-24 release: 0.5.1

- Published GitHub Release `v0.5.1` at `00153a635789` (run 40076396030), and
  the website's Lazy Tools pages and version 0.5.1. Evidence:
  [0.5.1 release verification](history/release-0.5.1.md); ledger in
  [Versioning](../versioning.md#history).
- Lesson: run `update_translations.py` before the release build. It found
  24 untranslated Lazy Tools strings and an indented `.ui` placeholder line;
  `&#10;` does not work as a `.ui` newline because the extractor keeps it.

## 2026-10-24 fix: Fast Image Export keeps format options

- The user found that **Force convert to sRGB** reset to off in every Fast
  Image Export PNG options dialog. Fast Image Export passed a configuration
  with only its own keys, and an explicit configuration replaces the
  remembered one. It now starts from `ExportConfiguration-<mime>` and applies
  its own values on top ([Lazy Tools](../lazy-tools.md)).
- Lesson: when calling `exportDocumentSync()` with options, start from
  `KisConfig::exportConfigurationXML(mime)` unless the export must ignore the
  user's last choices.

## 2026-10-24 release preparation: 0.5.2

- The user confirmed the format-options fix in the application and asked to
  release it as 0.5.2 with the website update. Only `PATCH` changes; README
  marks 0.5.2 as in development until the GitHub Release exists.

## 2026-10-24 release: 0.5.2

- Published GitHub Release `v0.5.2` at `e352f1c51963` (run 40091292555) and
  the website's version 0.5.2. Evidence:
  [0.5.2 release verification](history/release-0.5.2.md); ledger in
  [Versioning](../versioning.md#history).

## 2026-10-25 fix: HueSVC color space

- The user found HueSVC showing a single lightness bar instead of the hue bar
  and S/V square until they switched documents. HueSVC set its selector's
  color space only in `setCanvas()`, from the current node; a filter or fill
  layer or a mask reports GrayA. It now follows node and image color space
  changes and falls back to the image's RGB color space or `rgb8`
  ([Quick Access](../quick-access.md)). The user confirmed the fix in the
  application.
- Lesson: [A node's color space can be GrayA](pitfalls/node-color-space-of-selections.md).

## 2026-10-25 release preparation: 0.5.3

- The user asked to merge the HueSVC fix (PR #37) and release it as 0.5.3
  with the website update. Only `PATCH` changes; README marks 0.5.3 as in
  development until the GitHub Release exists.

## 2026-10-26 intake: upstream 2026-W44

- The user accepted the evaluation of the Hermes report 2026-W44 and asked
  to adopt U-2026W44-03 to -09 (11 upstream commits: palette crashes, PSP
  palette bounds check, color conversion cache, shape copy-paste, clone-paste
  of frames, text properties padding, font dropdown autocomplete). Ledger in
  [upstream-intake.md](../upstream-intake.md); -01, -02 and -11 are held
  (-01 and -02 for their own PR), the rest rejected.
- `e09952bcad` needed an adaptation (`reset()` instead of `clear()`); a
  `krita/6.0` backport carried a `Co-authored-by:` line that was removed.
  The share was not reachable, so the commits came from the GitHub mirror;
  the manual procedure is now in step 2 of the intake document.
- Lessons: master-only prerequisites can be rejected commits, and a clean
  3-way apply is not proof of compilation
  ([decision page](decisions/upstream-selective-intake.md)).

## 2026-10-26 fix: follow-ups to the 2026-W44 intake

- A review of the adopted upstream code found two older palette docker bugs
  and one regression from U-2026W44-06; the user asked to fix them
  (rows after "Small behavior fixes" in the
  [feature inventory](../feature-inventory.md)). Undo/redo button
  connections no longer pile up on palette switches; a palette switch no
  longer writes the lock state to the previous palette; a vector layer
  passes resolution changes to its shapes again.
- Not built or run in this session (cloud container without Qt); the
  manual checks were handed to the user.
- Lesson: a `setChecked()` on a button whose `toggled()` drives a slot that
  reads "current" state must run after that state is updated, or under a
  `QSignalBlocker`.

## 2026-10-26 decision: staged upstream adoption

- The user asked whether to adopt upstream changes in one batch after each
  upstream release instead of weekly. Decision: keep the weekly review and
  adopt by type (now / soak / release), with follow-up detection in the
  Hermes report. Recorded in
  [the decision page](decisions/upstream-selective-intake.md) and
  [upstream-intake.md](../upstream-intake.md), "Timing". The addendum for
  `hermes/SKILL.md` was handed to the user, since the share is not
  reachable from the cloud session.

## 2026-10-26 plan: UI test automation through MCP

- The user asked whether interactive tests (brush strokes, selection tools)
  could be automated by an LLM through a new MCP server, then asked for a
  plan. Written as [UI test automation plan](../ui-automation-plan.md):
  a native, environment-gated test control plugin injects Qt input into the
  canvas and answers state/pixel queries; an external MCP bridge and a
  scenario runner use the same local protocol. Six decisions await the user.
- Not built or run (cloud container without Qt).
- Lessons for the harness: libkis painting (`Node::paintLine()`) bypasses
  the input manager and tools, so it cannot test tool behavior; the
  single-instance check in `krita/main.cc` ignores `SOLSTICE_PROFILE_ROOT`,
  so a test launch while Solstice runs hands its arguments to that instance.

## 2026-10-26 feature: test control phase 0

- The user decided the plan's open questions (ship the plugin, MCP inside
  Solstice, hashes and state in the repository, scenarios next to feature
  tests, no second instance by operation) and authorized phase 0 only.
  Recorded in the [plan](../ui-automation-plan.md).
- Implemented `plugins/extensions/testcontrol/`: an application plugin that
  serves MCP Streamable HTTP on `127.0.0.1` with a mandatory token when
  `SOLSTICE_TEST_CONTROL_PORT`/`_TOKEN` are set, eight tools and synthetic
  mouse/tablet strokes through the canvas input manager. Maintained in
  [Test control](../test-control.md); user guide `docs/test-control.md`.
- Verified only in the cloud container: protocol and injector tests against
  Qt 6.4.2 outside Krita's build, a syntax check of all sources against the
  repository headers with stubs, and the MCP TypeScript SDK client against a
  standalone server. Not built in `_build` or run in Solstice; the phase 0
  manual checks were handed to the user.
- Lessons: [synthetic canvas input](pitfalls/synthetic-canvas-input.md)
  (receiver, eaten pen press, keyboard-resynced modifiers); two C++ pitfalls
  added to [build pitfalls](pitfalls/build-format-test.md) (SP/WSP
  conditional, `QObject::property` hiding a helper).

## 2026-10-26 intake: KisClipboard rewrite (U-2026W44-01/02) and Linux build

- Adopted the twelve held KisClipboard commits on
  `claude/clipboard-intake-cross-platform` (the clipboard commits of
  `claude/wizardly-mendel-g5fwrz`). That branch did not compile:
  `0a84c23fe5` passes `KisProcessingApplicator::READ_ONLY_ACTION`, which
  comes from upstream `a46d36546f`. Adopted only the applicator part of
  `a46d36546f`, placed before `0a84c23fe5` so every commit builds; ledger
  rows updated in [upstream intake](../upstream-intake.md).
- First Linux build and test run (Ubuntu 26.04, GCC 15, Qt 6.10). Fixed
  two GCC-only build errors (`quint64` vs `uint64_t` in `KisGpuContext`,
  `-Wno-missing-prototypes` on visioncpp C++). `kis_clipboard_test`
  passes all 37 cases under Xvfb; the full suite shows no failure that
  `main` does not have too.
- Windows (clang, Qt 6.8): full build passes. `kis_clipboard_test`
  passes every case, but only when failing rows are rerun alone: the
  clipboard service makes `OleSetClipboard` fail on random rows in a full
  run. The user checked copy/paste in the app (before the fix below;
  closing the app after the fix is not rechecked yet).
- Fixed on Windows: closing Solstice after a copy showed the
  `!sanityCheckPointer.isValid()` assert (`KisDocument.cpp`) and kept the
  clipboard locked. The rewrite's `application/zip` path in
  `KisMimeData::retrieveData()` deleted its temporary document while
  `serializeToNativeByteArray()` still held the image in `savingImage`;
  restored the `setCurrentImage(nullptr)` that `main` had. Windows requests
  that format after every copy and at exit (`OleFlushClipboard`), Linux
  without a clipboard manager does not, so the Linux run missed it.
- Lessons: [build pitfalls](pitfalls/build-format-test.md), "Linux (GCC)
  builds" (LP64 types, clang-only flags, install paths, Xvfb, test memory
  cap, stale `~/.qttest` data) and "Tests" (assert dialogs, Windows
  clipboard contention).

## 2026-10-26 fix: test control on Windows

- First Windows build of `plugins/extensions/testcontrol` (merged with
  `main` after #40). Two test-only fixes: `TestControlInputInjectorTest`
  kept Qt 6 `quint64` timestamps in `ulong` (32-bit on Windows, narrowing
  error), and `TestControlProtocolTest::testHttpEndToEnd` blocked in
  `waitForReadyRead()` while its server needed the same thread's event
  loop. Both tests pass through `ctest` (3 repeats). Plugin not installed
  or run in Solstice; verification status in [Test control](../test-control.md).
- Lessons: [build pitfalls](pitfalls/build-format-test.md), "Tests"
  (same-thread server, 32-bit `ulong`).

## 2026-10-26 fix: test control phase 0 checks on Linux

- Ran the twelve phase 0 manual checks against a running Solstice on Linux
  (Xvfb, Qt 6.10) through the MCP endpoint; results recorded in
  [Test control](../test-control.md).
- Fixed three input defects the checks found: events are now spontaneous
  (rectangle selection cancelled on release), tablet strokes start with a
  hover move and a 50 ms settle (the first pen stroke on a new canvas
  painted a dot), and `wait_idle` needs three idle polls (a selection read
  was empty in 1 of 25 runs). Unit tests updated; both pass.
- Still open: strokes do not paint while another application holds focus
  (step 10); Windows has not been checked interactively.
- Lessons: [synthetic canvas input](pitfalls/synthetic-canvas-input.md)
  (spontaneous releases and `sendEvent()`, stylus device switch, settling
  idle, platform-dependent accepted flags).

## 2026-10-27 fix: test control phase 0 checks on Windows

- Ran the twelve phase 0 manual checks against a running Solstice on
  Windows 11 (Qt 6.8, `_install`, scratch profile) through the MCP endpoint;
  results recorded in [Test control](../test-control.md). All pass; step 10
  (strokes while another window has focus) works on Windows, unlike Linux.
- Fixed `wait_idle`: the selection tools default to vector selections, whose
  pixels Krita renders from update compressors that `KisImage::isIdle()` does
  not report. A read right after the three-poll settle was empty or busy in
  most back-to-back runs (1 of 25 correct). `wait_idle` now needs 600 ms of
  idle polls while the current selection has a shape selection: 75 of 75
  correct. The first guess (the projection compressor alone, 400 ms) left a
  late job at about 430 ms that made 1 of 50 reads busy.
- A scratch profile root on Windows needs the `ready` marker in
  `config/SOLSTICE_PROFILE` (and `klanguageoverridesrc`) when a Krita
  profile exists, or the first start stops at the native import question.
- Lessons: [synthetic canvas input](pitfalls/synthetic-canvas-input.md)
  ("A vector selection renders its pixels later").

## 2026-10-27 check: test control re-run on Linux

- Re-ran the phase 0 checks on Linux with the Windows `wait_idle` fix
  (`b8d202ba6b`): same results as on 2026-10-26 (step 10 still fails on
  Linux only); 75 of 75 back-to-back selection reads correct. Recorded in
  [Test control](../test-control.md).
- New: with a vector selection active, `wait_idle` slows as documents
  accumulate (0.6 s with a few, 1.2 s with 12, past the 10 s timeout with
  about 75). Cause not investigated; listed as a limitation.

## 2026-10-27 fix: test control step 10 on Linux

- Investigated why synthetic strokes did not paint on Linux while another
  window had focus: matcher traces (`DEBUG_MATCHER`, local only) showed the
  press starting no action because the canvas had received a `Leave` when a
  window covered the pointer; focus was incidental. The injector now sends a
  spontaneous `Enter` before each stroke. Step 10 passes on Linux and the
  rest of the checklist passes again; Windows not re-run.
- Lesson added to [synthetic canvas input](pitfalls/synthetic-canvas-input.md).

## 2026-10-27 fix: test control wait_idle slowdown

- Investigated the `wait_idle` slowdown with many open documents: the image
  never went busy; the 20 ms polls were stretched by GUI-thread load. Stack
  samples showed constant canvas repaints, from the marching-ants timer that
  every view with a selection runs, also in covered background tabs.
- `wait_idle` now measures its 600 ms vector-selection settle with a clock
  plus twice the longest poll gap, and reports `maxPollGapMs`. 40 of 40 reads
  correct while documents with selections accumulated; 1.2 s with 40 instead
  of over 10 s with about 75.
- Not changed: `KisSelectionDecoration` keeps animating covered views
  (skipping them cut 5.4 s to 0.9 s in a temporary test); left for the user
  to decide because it changes core behavior.
- Lesson: [synthetic canvas input](pitfalls/synthetic-canvas-input.md),
  "Count settle time with a clock, not in polls".

## 2026-10-27 decision: test control phase 1

- Phase 0 recorded as done in the [UI test automation plan](../ui-automation-plan.md)
  (checks pass on Windows and Linux); the user authorized phase 1, whose
  planned scope is listed there.

## 2026-10-27 feature: test control phase 1

- Added eight tools: `document_open` and `document_export_png` (confined to
  `SOLSTICE_TEST_CONTROL_ROOT`), `document_close`, `view_reset`,
  `brush_set`, `input_click`, `input_drag`, `query_pixels`; and `modifiers`
  on the input tools (key events plus canvas focus). Shared helpers moved to
  `TestControlSupport`, path checks to `TestControlPaths` (unit tested).
- Defined scenario format version 1 and added three scenarios next to the
  covered features' tests (brush stroke and undo, rectangular selection and
  fill, eraser stroke); they pass on Linux in four runs each, and a copy with
  wrong expectations fails where expected. Recorded in
  [Test control](../test-control.md); plan status in the
  [UI test automation plan](../ui-automation-plan.md). Windows not checked.
- Lesson: modifier key events carry the state before the key
  ([synthetic canvas input](pitfalls/synthetic-canvas-input.md)).

## 2026-10-27 feature: test control phase 2

- The user said to keep going after phase 1; recorded as the phase 2
  go-ahead in the [UI test automation plan](../ui-automation-plan.md).
- Added the scenario runner `dev-tools/test-control/run_scenarios.py`
  (Python standard library; replays scenarios, JSON report, `--launch`,
  `--record`, `--strict`), per-platform recorded values and reference images
  next to scenarios, and reference comparison with tolerance in
  `query_pixels` (`TestControlImageCompare`). Unit tests for both; a fourth
  scenario (`pressure-stroke`) uses a recorded reference and hash.
- Verified on Linux: record, three strict runs, a failing negative copy, and
  a `--launch` run that started and quit Solstice cleanly. Windows not
  checked. Details in [Test control](../test-control.md).

## 2026-10-27 feature: test control phase 3 (selection and Transform Tool)

- The user authorized phase 3 starting with the selection tools, selection
  modifiers and the state-checkable Transform Tool / Puppet Warp items;
  recorded in the [UI test automation plan](../ui-automation-plan.md).
- Added `input_key`, `ui_query`, `ui_click`, `ui_set`, `docker_show`, a
  double click, a hover move before mouse presses, a restart in
  `tool_activate`, and `uiLanguages` in `session_info`; the runner sets an
  English UI for `--launch` (`--language`). Object names for the Puppet Warp
  click-action combo and order buttons.
- Eleven scenarios: five for selections, six for the Transform Tool and
  Puppet Warp; the covered checklist items are listed in
  [Puppet Warp](../puppet-warp.md#manual-regression-checklist). All 15
  scenarios pass on Linux with `--launch --strict`; a wrong expectation in
  each new scenario fails on that step. Windows not checked.
- Lessons: [clicks need a hover move, and a key sent with XSendEvent can
  stay held](pitfalls/synthetic-canvas-input.md); [the transform holds the
  image busy, the center grabs the pivot, mode and lock carry
  over](pitfalls/transform-tool-input.md). Details in
  [Test control](../test-control.md).

## 2026-10-27 feature: test control phase 3 (Lazy Tools and Quick Access)

- The user authorized the rest of phase 3; recorded in the
  [UI test automation plan](../ui-automation-plan.md).
- Added `query_layers`, `layer_activate` and `ui_close`; widget selectors
  by tool tip, class and window title; `async` for modal dialogs; combo
  `activated` in `ui_set`; more brush and document state.
- Eight scenarios: Lazy Tools color labels, saved selections, foreground
  slots, Rename Alternative, Fast Image Export; Quick Access brush item,
  Quick Brush Adjustments, HueSVC. Covered checks are listed in
  [Lazy Tools](../lazy-tools.md#manual-checks) and
  [Quick Access](../quick-access.md#automated-scenarios-2026-10-27). All 23
  scenarios pass on Linux with `--launch --strict`; a wrong expectation in
  each new one fails on that step. Windows not checked.
- The rename scenario found a `KisNodeModel` crash (queued updates after the
  document closed); fixed in `setDummiesFacade()`
  ([pitfall](pitfalls/compressed-updates-outlive-their-model.md),
  [feature inventory](../feature-inventory.md)).
- Lessons: [modal dialogs and combo `activated`](pitfalls/synthetic-canvas-input.md).

## 2026-10-27 fix: KisLazyToolsTest on Linux

- `explorerFolders` gave the folder list a Windows path with backslashes,
  which only Windows normalizes, so the case failed on Linux. The input now
  uses native separators, plus a non-Windows check that backslashes stay
  and case matters ([Lazy Tools](../lazy-tools.md)). The code was right.
- `git clang-format` re-sorted the include block next to the new include
  again ([build pitfalls](pitfalls/build-format-test.md)); restored.

## 2026-10-27 feature: test control phase 4 (paint trace series)

- The user said "go phase 4"; recorded in the
  [UI test automation plan](../ui-automation-plan.md).
- Added `dev-tools/test-control/paint_trace_series.py` (with tests): the
  paint trace protocol's 16 strokes as identical synthetic tablet strokes in
  fresh processes per mode, checked and aggregated like the hand baseline.
  `brush_set` gained `paintMode`, `session_info` `gpuEngine`.
- First synthetic series on Linux (nine processes, all accepted), recorded
  as a separate series in the
  [run sheet](../paint-trace-baseline-runs.md#synthetic-series-linux-2026-10-27-test-control).
- Lessons: on Xvfb the canvas draws with software OpenGL, so the time after
  the last upload is the same in every mode and dominates the absolute
  numbers; compare modes by the part before the upload. The shared-buffer
  canvas path needs a hardware-GL display, so Xvfb never exercises it.
  Identical input shrank the process ranges to about 1 ms at 64 px.
  Vision ML's startup warning appears in every fresh scratch process on a
  machine where it cannot initialize; a multi-process tool needs someone
  (or a helper) to close it each time.
- The regression run after the series found `puppet-show-mesh` failing at
  random: a release right after the last move dropped the compressed move
  ([pitfall](pitfalls/synthetic-canvas-input.md)). The injector now waits
  50 ms before releasing a stroke with moves; the core behavior is recorded
  in [Test control](../test-control.md#known-limitations-and-pending-work)
  for the user to decide.

## 2026-10-27 fix and correction: releases, compressed moves, Transform Apply

- The user asked to fix `KisInputManager` so a release delivers the move
  its compression holds. Done (`Private::flushCompressedMove()` before mouse
  and tablet releases); verified on Linux with back-to-back free transform
  drags (at least 29 of 30 short per device without it, 30 of 30 exact with
  it) and the new scenario `transform-quick-release`
  ([feature inventory](../feature-inventory.md)).
- Correction of the previous entry: the random `puppet-show-mesh` failures
  were not the release. A gdb trace showed every move reaching the Puppet
  strategy; the cause is the Transform Tool's 40 ms recalculation compressor
  with Apply right after the drag ([Test control](../test-control.md#known-limitations-and-pending-work),
  [Puppet Warp](../puppet-warp.md)). Not fixed; the injector's pause before
  the release keeps the scenarios stable.
- Found while checking: a crash when Puppet pins placed with the mouse are
  dragged with the pen (separate tool instances, stale pin index), and a
  Layer Comps crash on a null document after fast document switching. Not
  fixed.
- Lesson: [one step short has more than one cause](pitfalls/synthetic-canvas-input.md).

## 2026-10-27 fix: Transform Tool Apply flushes the pending recalculation

- The user asked to fix the stale Apply found while checking the release
  fix. `KisToolTransform::endStroke()` now runs the strategy's pending
  recalculation first (`flushPendingRecalculation()`; Warp, Cage, Puppet,
  Mesh). Verified on Linux with Puppet Warp drags released at once (60 of 60
  and 30 of 30 correct per device, against 5 of 60 and 4 of 30 wrong before)
  and the new scenario `puppet-quick-apply` (9 of 10 runs failed without
  the fix, 10 of 10 pass); all 25 scenarios pass twice
  ([Puppet Warp](../puppet-warp.md#interaction-invariants),
  [feature inventory](../feature-inventory.md)).
- Test control gained `keyAfterRelease` so a key can follow the release in
  the same call; an HTTP round trip in between hid the race
  ([pitfall](pitfalls/synthetic-canvas-input.md)).
- `kis_cage_transform_worker_test` fails its two unity cases on Linux (image
  comparison); it does not load the tool plugin and its code is unchanged
  since the initial snapshot.

## 2026-10-27 fix: Puppet stale pin index and Layer Comps null document

- Puppet Warp: after pins placed with the mouse were dragged with the pen,
  the next transform's first mouse press came without a hover and used the
  old pin index; `beginPrimaryAction()` now decides again for the press
  position. Traced with gdb, verified with a mixed-device diagnostic and the
  new scenario `puppet-mixed-devices` (a build without the guard crashed in
  it) ([Puppet Warp](../puppet-warp.md#interaction-invariants),
  [pitfall](pitfalls/transform-tool-input.md)).
- Layer Comps: a delayed refresh reached `CompositionDocumentState::get()`
  with a null document; guarded in `updateModel()`, `setCanvas()` and
  `get()`. Not reproduced again, so verified only by the backtrace, the
  workflow test and the scenario suite ([Layer Comps](../layer-comps.md)).
- All 26 scenarios pass twice on Linux; Windows not checked.

## 2026-10-27 fix: selection outline animation in covered views

- `KisSelectionDecoration::antsAttackEvent()` now skips views whose
  `visibleRegion()` is empty. Background tabs of the tabbed document area
  are covered, not hidden, so every document with a selection repainted its
  canvas every 150 ms. Found while investigating the test control
  `wait_idle` slowdown (branch `claude/test-control-linux`).
- Verified on Linux (Xvfb, software OpenGL) with this commit on top of the
  test control branch (local build only): with 40 documents that have
  selections, the longest GUI poll gap stayed at 73 ms instead of 296 ms,
  `wait_idle` after a selection at 751 ms instead of 1246 ms, and after a
  brush stroke at 40 ms instead of 552 ms. The visible view animates; a
  covered view resumes when brought to the front (`windows_next`, about 710
  changed pixels per 0.3 s, none for a document without a selection); in
  subwindow mode two tiled views animate at once. Selection and decoration
  tests (8) pass.
- Verified on Windows 11 (hardware OpenGL) the same way, comparing the test
  control branch with and without this commit (local build only). With 40
  documents that have selections, GUI timers were not delayed even without
  the fix (longest poll gap 23 ms; `wait_idle` 739 ms after a selection and
  40 ms after a brush stroke, both builds; 40 of 40 selection reads
  correct). The cost on Windows was CPU: idle, Solstice used 331 ms of CPU
  per second without the fix and 24 ms with it. Screen captures 0.3 s apart:
  the visible view, covered views brought to the front (`windows_next`) and
  the view after minimize and restore animate (510-770 changed pixels, all
  on the outline); a document without a selection does not change; in
  subwindow mode two tiled views animate at once. Selection and decoration
  tests (7 on Windows) pass.
- Test control's `canvas_capture` (`QWidget::grab()` of the canvas) shows no
  selection outline on Windows, so it cannot judge the animation there; the
  Windows check compared screen captures of the main window instead.
- Touch point recorded in [feature inventory](../feature-inventory.md).

## 2026-10-27 feature: duplicate selection in the same layer

- Move Tool Ctrl-drag with a selection on a paint layer duplicates the
  selected pixels (`MoveSelectionStrokeStrategy` duplicate mode: no cut,
  "Duplicate Selection" undo entry); on a Brush Stroke Layer the strokes
  inside the selection are copied (`createSelectionDuplicateCommand()`).
  Maintained reference [Duplicate selection](../duplicate-selection-in-layer.md),
  user guide [Move Tool](../../move-tool.md); the plan is archived in
  [history](history/duplicate-selection-in-layer-plan.md).
- Tests: two new `MoveSelectionStrokeTest` cases and one each in
  `KisBrushStrokeLayerTest` and `KisBrushStrokeLayerTransformTest`; built
  out of tree and run on Windows. No manual check yet.
- Lessons: [build pitfalls](pitfalls/build-format-test.md), "Worktrees"
  (`_build` and `_install` changing under an out-of-tree build, launching
  the commands).

## 2026-10-27 ingest: Clipping Mask spike

- Investigation of the forum requests for Clipping Mask and for duplicating
  a selection on the same layer; the user chose option A for both. Plans:
  [Clipping Mask](../clipping-mask-plan.md),
  [duplicate selection](../duplicate-selection-in-layer-plan.md).
- Clipping spike in `libs/image`: a `KisClipStackLayer` outside the node
  graph replaces a clip base and its run in the projection leaf tree, so
  the walkers and `KisAsyncMerger` composite it like a group. Pixel-identical
  to an inherit-alpha group in `KisClippingTest`; GPU, LoD and UI unverified.
- Lesson: a projection leaf may belong to a node that is not in the graph,
  but `isRoot()` must then not rely on `node->parent()`, and overrides
  queried from the stack must read the base node, not the base leaf.

## 2026-10-27 ingest: Clipping Mask property, Merge Down, .kra, docker

- Clipping became an undoable layer property, exclusive with inherit alpha;
  Merge Down bakes a clipped layer into its base; `.kra` stores
  `clipped="1"`; the Layers docker shows it in the inherit alpha slot
  (Alt+click) with a row bar; two actions. Details and test results:
  [Clipping Mask plan](../clipping-mask-plan.md); user guide
  [Clipping Mask](../../clipping-mask.md). The user tested it, saving
  included, and reported it OK.
- Lesson: [no strong image reference during a copy](pitfalls/strong-image-ref-during-copy.md)
  (the save crash). Also: `KisAsynchronouslyMergeableCommandInterface` is
  not exported, so tests outside `kritaimage` cannot construct
  `KisNodePropertyListCommand`; use `setNodePropertyAutoUndo()` with a
  `KisSurrogateUndoStore` (`kritacommand`).

## 2026-10-27 ingest: Clipping Mask PSD, Merge Selected, assert fix

- PSD import/export of clipping, Merge Selected/Flatten with clip stacks,
  `zh_CN` strings, the README New Features card (#04, before Puppet Warp)
  and the guide image. Row indents were added and removed again at the
  user's request. Details: [Clipping Mask plan](../clipping-mask-plan.md).
- Lessons: the PSD test loads the *installed* PSD plugins, so install them
  before trusting a round-trip result. A property that switches another
  property off must record that in `KisNodePropertyListCommand`'s new list,
  or `mergeWith()` asserts on the next merged command;
  `QTest::failOnWarning("SAFE ASSERT")` turns such asserts into test failures.

## 2026-10-27 fix: Windows test run of main and the clipboard exit crash

- Merged today's branches into `main` (PRs #42-#45: test control phases
  1-4, covered-view selection animation, duplicate selection in the same
  layer, Clipping Mask) and built and tested `main` (`24d3dde29f`) on
  Windows: full build clean, 14 of 399 tests failed, none caused by the
  merges. The list and how each was judged are in
  [build pitfalls](pitfalls/build-format-test.md), "Full suite on Windows".
- Fixed: `kis_clipboard_test` passed every row and then crashed at exit.
  The `multi-mask` row leaves two masks on the clipboard;
  `clipImageFromKritaLayers()` gives no image for them by design, and
  `KisMimeData::retrieveData()` dereferenced that null image for
  `application/x-qt-image` (and would have saved a null image for
  `application/zip`) when `OleFlushClipboard` asked for every format at
  exit. Both formats now return an empty `QVariant`. The new check in
  `testCopyLayerWithMask` crashed without the fix and passes with it; the
  test program now exits 0 (3 runs, 37 of 37 rows). Came with the
  U-2026W44-01 `KisClipboard` rewrite; touch point in
  [feature inventory](../feature-inventory.md). Not checked in the app.
- Found, not fixed: `TestControlPathsTest::testSymbolicLinkOutOfRoot`
  fails on Windows because `QFile::link()` writes a `.lnk` shortcut; left
  for the remaining test control work.
- Lessons: [build pitfalls](pitfalls/build-format-test.md), "Tests"
  (clipboard formats at exit, `QFile::link()` on Windows).

## 2026-10-27 docs: Duplicate on the same layer card

- README New Features: a "Duplicate on the same layer" card with the user's
  image `docs/images/duplicate_in_same_layer.png` as #08 (after Effects &
  Color), linking to [Move Tool](../../move-tool.md#duplicating-a-selection);
  Layer Comps moved from #09 to the last place (#11). The image is also in
  the Move Tool guide. The website got the same card and order on branch
  `claude/duplicate-selection-page` of the website repository (not
  published; publish after the release).

## 2026-10-27 release prep: Solstice 0.6.0

- User request: release 0.6.0 (`MINOR`, new features) instead of the
  unreleased 0.5.3. Version bumped in `CMakeLists.txt`; README "In
  development: 0.6.0" lists Clipping Mask, duplicating a selection on the
  same layer, the HueSVC fix, the clipboard rewrite and fixes, the
  2026-W44 intake, the fixes found by test control and test control
  itself; [versioning](../versioning.md) records the preparation.
- Next: the Windows x64 trial build on `main`, GitHub Release `v0.6.0`, the
  post-release README and guide index, and the website (same day).

## 2026-10-27 release: Solstice 0.6.0

- Released `v0.6.0` at `87fb3e39798c` (run 40491540847) and published the
  website the same day (tidalboxstudio-web #17, #18), including the new
  `/features/` page and a top page reduced to six highlights. Evidence:
  [0.6.0 release verification](history/release-0.6.0.md).
- README, the guide index and the Clipping Mask guide and plan now describe
  0.6.0 as released.
- Lesson: `SHA256SUMS.txt` from the Windows build has CRLF line endings;
  `sha256sum -c` in Git Bash needs them stripped (`tr -d '\r'`).

## 2026-10-27 test control: paint trace overhead (phase 4 remainder)

- On `claude/test-control-phase4` from `main` after 0.6.0: test control
  gained `canvas_frames` (frame-present times of the canvas), press and
  release times in input results and process CPU time in `session_info`,
  on one clock (`TestControlTiming`); `paint_trace_series.py --overhead`
  runs each mode with and without the trace per round.
- 18-process Linux series: the trace leaves CPU time and frame cadence
  unchanged and adds a few ms of stroke tail only for projection Build-up.
  New page [Paint trace overhead](benchmarks/paint-trace-overhead.md); run
  sheet section in [paint trace baseline runs](../paint-trace-baseline-runs.md).
- Lessons: end-of-stroke times are quantized by frames, so three-stroke
  medians jump by a frame; a busy GUI thread stretches real-time synthetic
  strokes by about 40-70 % ([synthetic canvas input](pitfalls/synthetic-canvas-input.md)).
- Next: the same series on Windows; the README engine workloads there.

## 2026-10-28 fix: middle-click closed more than one document tab

- User report: middle-clicking the leftmost document tab also closed the
  other documents. `QMdiArea` closes a tab on middle press, so the next
  tab slides under the cursor and a repeated press from the same click
  closes it. `MdiTabMiddleClickCloser` in `libs/ui/KisMainWindow.cpp` now
  closes on release over the same tab and ignores repeated presses;
  confirmed by the user in Solstice. Recorded in the
  [feature inventory](../feature-inventory.md) and the new pitfall
  [Closing on press moves the next tab under the cursor](pitfalls/close-on-press-shifts-tabs.md).

## 2026-10-28 ingest: test control phases 1-4 on Windows

- Ran the phase 1-4 checks on Windows (branch `claude/test-control-phase4`
  at `86c7fe214a`): test control tests pass except the `.lnk` case of
  `TestControlPathsTest`; step 10 passes with the `Enter` change; all 26
  scenarios pass with a large enough canvas, but six fail under `--launch`
  and the paint trace series cannot start, because a fresh profile's canvas
  is too narrow. Also found: the GPU conversion prompt and safe-assert
  dialogs block the call queue, a safe assert in Create Selection Mask
  Alternative, two-point strokes that paint only their last dab, and the
  `env.bat`, legacy-folder and worktree needs of the runner on Windows.
  Results in [Test control](../test-control.md#windows-phases-1-4-2026-10-28);
  the Lazy Tools assert in [Lazy Tools](../lazy-tools.md#status-and-locations).
- Lessons: [synthetic canvas input](pitfalls/synthetic-canvas-input.md),
  "A modal dialog blocks a serialized call queue" (dialogs a call did not ask
  for) and "A fresh profile's canvas can be too small for the test".

## 2026-10-29 fix: group thumbnail kept pixels outside the canvas

- User report: a group copied from one document and pasted into another,
  partly outside the canvas, kept showing the old out-of-canvas image in
  its layer thumbnail and tooltip after Ctrl+T. The copy constructor
  copies the group projection, and projection updates are cropped to the
  image bounds, so those pixels were never refreshed.
  `KisGroupLayer::setImage()` now crops the group's own projection to the
  image bounds; `KisGroupLayerTest::testCopyToSmallerImageCropsProjection`
  fails without it. Confirmed by the user in Solstice. Recorded in
  the [feature inventory](../feature-inventory.md) and the new pitfall
  [Group projections stop at the canvas](pitfalls/group-projection-outside-canvas.md).

## 2026-10-29 fix: filter layer thumbnail kept pixels outside the canvas

- Follow-up to the group fix. A temporary test measured both
  `KisSelectionBasedLayer` kinds copied from a 200x200 into a 100x100
  image: the filter layer's original stayed 200x200 even after a full
  refresh; the fill layer's became 100x100 on its first update.
  `KisAdjustmentLayer::setImage()` now crops the filtered original to the
  image bounds; `KisAdjustmentLayerTest::testCopyToSmallerImageCropsOriginal`
  fails without it; confirmed by the user in Solstice. Fill layers were
  left unchanged; the reason is in
  [Group projections stop at the canvas](pitfalls/group-projection-outside-canvas.md).

## 2026-10-29 release: prepare Solstice 0.6.1

- User request after confirming the group and filter layer thumbnail fixes
  in Solstice: release them as 0.6.1 (`PATCH`) together with the merged
  middle-click document tab fix (PR #51). The version, README
  "In development" summary and the [version ledger](../versioning.md#history)
  are updated; publication and package verification follow
  [Releasing](../versioning.md#releasing).

## 2026-10-30 release: Solstice 0.6.1

- Released `v0.6.1` at `88fecab57e31` (run 40882283677) on 2026-10-30
  00:11 JST and published the website the same day (tidalboxstudio-web #19,
  #20; version only). Evidence:
  [0.6.1 release verification](history/release-0.6.1.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 0.6.1 as released.
- Lesson: the publish PR from `develop` to `main` reports no checks; the
  Cloudflare build runs on the `main` merge commit, and the live site
  updated about five minutes after the merge.

## 2026-10-30 fix: release tags moved to the rewritten commits

- The repository page's Contributors sidebar still showed dimula73,
  PiOverFour, radianfsd and xarblu, although the contributors REST API and
  the Insights graph listed only `claude` and `udtren`. The four are the
  GitHub accounts of the nine pre-rewrite W42 intake commits, which only
  the release tags still reached. GitHub Support (free plan) declined to
  refresh the cache.
- At the user's request the lightweight tags `v0.2.0-beta.3` to `v0.4.0`
  were force-moved (atomic, leased on the old SHAs) to the rewritten
  commits with identical trees, per the table in
  [upstream-selective-intake](decisions/upstream-selective-intake.md).
  Releases keep their assets. The sidebar still showed six right after the
  push; it was not confirmed to refresh.
- Lesson: after a history rewrite, check every ref kind on `origin` for the
  old commits: branches, tags, and the undeletable `refs/pull/*/head`.
  The repository sidebar can lag the contributors API.

## 2026-10-30 fix: PNG "Force convert to sRGB" unticked after updating

- The user reported the box unticked after every download of a new
  version. `krita.log` showed neither upgrade changed the value: each
  change from true to false followed a Spine Export of `template.png`. The
  plugin (a separate repository) called `exportImage()` with
  `forceSRGB=False` outside batch mode, and the accepted dialog replaced
  `ExportConfiguration-image/png`. The plugin now sets the document's batch
  mode around that export.
- A second, separate fault: the PNG options dialog fell back to off for a
  configuration without `forceSRGB`, unlike the exporter. Fixed with tests
  in `kis_png_test`.
- Lesson: `krita.log` records every export's configuration and the running
  version. Read the sequence before trusting a reported correlation. See
  [Exported options are remembered](pitfalls/script-export-replaces-saved-options.md).

## 2026-11-01: Through-Layer Eraser Tool

- Added the tool for release 0.7.0. One brush stroke paints a shared
  temporary target that every target layer composites with Erase, so the
  brush cost does not grow with the layer count.
- A forced indirect Build-up stroke changed the dabs: see
  [Paint ops read the temporary target when created](pitfalls/paint-ops-read-temporary-target.md).
- Updates use one graph refresh: see
  [Updating many layers at once](concepts/updating-many-layers.md).

## 2026-11-01 release: Solstice 0.7.0

- Released `v0.7.0` at `51d2d0c6f9d7` (run 41300851395) on 2026-11-01
  21:54 JST and published the website the same day (tidalboxstudio-web #27,
  #28). Evidence:
  [0.7.0 release verification](history/release-0.7.0.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 0.7.0 as released.
- Lesson: this time the publish PR from `develop` to `main` did report the
  `Workers Builds` check, pending, so `gh pr view` showed `UNSTABLE`. It does
  not block the merge. The production build then ran on the merge commit and
  the live site updated about two minutes later.
- Lesson: Astro's image service keeps only the first frame of a GIF. The
  site loads an animated GIF with `?url` and shows it through
  `FeatureAnimation.astro`; see the website's `docs/solstice-site.md`.

## 2026-11-02 intake: upstream 2026-W45

- The user accepted the evaluation of the Hermes report 2026-W45 and asked
  to adopt U-2026W45-01 to -05 (8 `krita/6.0` commits: GIMP palette
  loading crash and version 1 support, invalid JPEG CFA pattern crash,
  advanced color selector self-update flag, color triangle at document
  creation, action XML for the Animation Curves docker and nine Python
  plugins), with translations for the new action strings. Ledger in
  [upstream-intake.md](../upstream-intake.md); the other items await the
  user's decision.
- Before adopting, the five items were read against `main` for side
  effects: none found a new crash path; the small behavior changes (strict
  `Name: `/`Columns: ` lines in `.gpl` files, earlier external color
  updates in the advanced color selector, Python actions disabled without
  an image, the `assing_profile_to_image` ID fixed to
  `assign_profile_to_image`) are listed in the ledger notes.
- First intake on Linux, from the share mounted at `/media/solarsea/share`
  (procedure added to step 2 of the intake document). `a4fc11b936` added a
  line with trailing whitespace; it was removed so `git diff --check`
  stays clean.
- Checked on Linux: full build and install; 19 tests (all `libs-pigment`,
  including the expanded `TestKoColorSet`, `KisActionsSnapshotTest`,
  `TestKisPaletteModel`, `kis_meta_data_test`); a JPEG whose CFAPattern
  is ASCII imports with "Invalid CFA pattern type 2" logged. Not checked:
  the color selector and triangle by hand, the Python plugin actions (the
  Linux build has no Python plugins), Windows.
- Lesson: on Linux, `update_translations.py` rewraps the catalogs, so the
  new entries were added by hand; texts moved into `.action` files keep
  their translation through the context-free fallback
  ([pitfall](pitfalls/translation-extraction.md)).

## 2026-11-03 verification: upstream 2026-W45 on Windows

- Checked `claude/upstream-2026w45` at `40f129a3df` on Windows 11 25H2
  (Qt 6.8.0, RelWithDebInfo, `_install`). This covers what the Linux
  entry above left open.
- Full build and install; the same 19 tests pass; `git diff --check` is
  clean.
- Through test control, with a scratch profile, in English and Japanese:
  the five Python actions with activation flag 1 are disabled without an
  image and open their dialogs with one; Document Tools, Scripter and
  Script Starter open without one; `assing_profile_to_image` is unknown
  and `assign_profile_to_image` works. The Animation Curves docker shows
  every tooltip moved into `krita.action`, translated in Japanese; the
  icons match the removed code and their files exist.
- A JPEG whose CFAPattern is ASCII opens in this build. The same file
  crashes the 0.4.0 package in `kritaexif.dll` (`0xC0000005`), so the
  crafted file reaches the fixed path. The "Invalid CFA pattern" line did
  not appear on Windows with `QT_LOGGING_RULES=krita.metadata.*=true`.
- A template extracted on Windows merges into `po/zh_CN` with no fuzzy or
  untranslated entries.
- All 27 scenarios in this tree pass (`pressure-stroke` unrecorded).
  `--all --launch` also ran the 26 copies in a `.claude/worktrees/`
  checkout first: 7 of those failed on the known narrow canvas and busy
  image of a fresh profile ([Test control](../test-control.md#windows-phases-1-4-2026-10-28));
  `lazy-rename-layer` is a new member of that busy image group.
- The user checked by hand the advanced color selector's update after a
  pick and the color triangle at document creation: both work. The `.gpl`
  changes were checked by `TestKoColorSet` only, not in the running
  application.
- Found, not caused by this branch: Channels to Layers raises
  `'NoneType' object has no attribute 'setsize'` on an empty layer and
  works on a filled one; the branch adds only its `.action` file. Reported
  as a separate task.
- Lessons: a scratch profile needs `enable_<module>=true` under `[python]`
  in `kritarc` before plugin actions exist. The Assign Profile and Script
  Starter dialogs have no window title, so `ui_close` cannot reach them;
  use `ui_click`, or a modal one blocks `file_quit`. A release package's
  top-level `solstice.exe` starts `bin\solstice.exe` and returns at once
  with 0, so a crash check has to watch the child.

## 2026-11-03 ingest: Channels to Layers on an empty layer

- Fixed the `Script error` from the entry above. `Node.bounds()` is empty
  for an empty layer, so `toQImage()` made a 0x0 `QImage`; `scaled()` keeps
  it null and `bits()` returns `None`. An empty source now gives a
  transparent image of the preview size. Layers with pixels take the old
  path.
- Checked through test control on Windows 11 25H2 (Qt 6.8.0, `_install` at
  `40f129a3df`, scratch profile). Before the fix: the error on an empty
  layer. After it: the dialog opens with a blank Original preview, and OK
  makes the group and its three layers with no error. On a filled and on a
  partly painted layer, every layer hash and the image hash match the run
  before the fix.
- Found, not changed here (both also happen without this fix):
  - A document more than 320 times taller than wide, or the reverse, raises
    the same error on any layer: `openDialogOptions()` rounds the preview
    rectangle to 0 pixels. Seen at 1x1000, empty and filled.
  - RGB Colors does not split the channels: on a layer filled with
    `#c83214`, the Red, Green and Blue layers all keep `#c83214`, in the
    preview and in the document, so the group adds up to `#ff963c`. Cause
    not investigated; checked only on that fill in RGB Colors mode.
- Lesson: a scratch profile cannot override an installed Python plugin on
  Windows. `pythonscripts` resolves through `QStandardPaths`, not the
  profile's `resources` folder, and `PYTHONPATH` is not read there
  (`Python::setPath()`). This check replaced the one file in `_install` for
  the run and restored it, comparing SHA-256.

## 2026-11-03 ingest: Channels to Layers on an extreme aspect ratio

- Fixed the `Script error` on a document more than 320 times taller than
  wide, or the reverse. `openDialogOptions()` rounded the preview rectangle
  to 0 pixels on one side (`OUTPUT_PREVIEW_MAXSIZE` is 320), so `scaled()`
  gave a null image and `bits()` returned `None`, on any layer. Each side
  now stays at least 1 pixel. `max(1, n)` changes nothing where `n` was
  already 1 or more, so ordinary documents take the old sizes.
- An empty layer on such a document also needs the `toQImage()` fix of
  udtren/Solstice#59, which was still open when this was checked. Without
  it the empty cases keep the same error. Neither change covers the other.
- Checked through test control on Windows 11 25H2 (Qt 6.8, scratch profile)
  in three runs: `main`, this change alone, and this change with the #59
  hunk. Filled layers in all six modes at 1x1000 and 1000x1, and filled
  layers at 1x321 and 321x1, raise the error on `main` and open with this
  change; OK then makes the group and its layers, with no error. Empty
  layers at both shapes open with the #59 hunk and stay empty; `buildPreview()`
  needed no change for the 1x320 and 320x1 documents. A brush stroke on
  1000x1, which leaves pixels outside the image (y -5, height 9), opens too.
  Every layer hash and the image hash match `main` at 800x600 (filled in
  all six modes, partly painted), at 600x800 (filled, partly painted), and
  at 1x320 and 320x1, the last shapes that already worked.
- Found, not changed here: on a tall document the column labels are clipped
  or disappear, because their fixed width is the preview width plus 4
  pixels (5 pixels at 1x1000). This is cosmetic, and any tall document with
  a thin preview shows it to some degree. Seen in a screenshot of the
  dialog only at 1x1000.
- Lesson: `_install` is one place shared by every session, and only one
  Solstice can run at a time. Two sessions testing at once need to agree on
  who holds it; here a lock folder in the shared notes folder did that.

## 2026-11-03 ingest: Channels to Layers splits channels again

- Fixed the plugin not splitting channels, found during
  udtren/Solstice#59. It built its layers in a group that was not in the
  document yet. No update reaches a node outside the image's
  graph, so the fill layer's projection stayed empty, and Merge Down
  returned the layer below unchanged with no error. It was not a timing
  problem: 0.4 s of events before the merge changed nothing, and neither
  did attaching the group just before it. Any layer with its own projection
  behaves this way; a paint layer with a transparency mask does too. See
  [Nodes outside the image never render](pitfalls/nodes-outside-the-image.md).
- Decided: this is a plugin defect, not a core or libkis one. Nodes render
  when they are in the graph, and the `createFillLayer()` example adds the
  node first. `process()` now attaches the group before building in it.
  libkis still gives no error for `Node.mergeDown()` outside the image;
  making it fail would change a public call and was not done.
- Attaching first needed two more changes. The group now goes next to the
  source in the source's parent: `rootNode()` refused a source inside a
  group, and the whole output was lost. A merge now keeps the alpha of the
  layer below (`setInheritAlpha(True)`): the empty fill had hidden that a
  working one makes transparent pixels opaque, which gave a solid white or
  black group on a layer with a transparent background.
- All six modes were wrong, not only RGB Colors: the color layers kept the
  original, CMYK's three were identical, and the grayscale layers all came
  out as one value. Solstice 0.2.0-beta.8 and 0.4.0 give the same output
  through `kritarunner`. No Krita release was run: none is installed here.
  Krita 5.2.6, 5.2.14 and `master` still attach the group last.
- Checked through test control on Windows 11 25H2 (Qt 6.8.0, `_install` at
  `40f129a3df`, scratch profile, the plugin file swapped in and restored,
  SHA-256 compared), driving the dialog, on an 800x600 layer of `#c83214`
  and on a PNG with six opaque colors, a transparent patch and one of alpha
  128, in all six modes. Before the fix all 12 runs fail; after it all 12
  pass: each layer holds its channel within 3 per channel, transparent
  stays transparent, alpha 128 stays 128 on each layer. In RGB, CMY and CMYK
  the group gives the original within 3. The Red, Green and Blue previews
  show the channels; RGB and CMYK screenshots were read. Undo goes back to
  the source pixels. Original layer set to Remove passes in two modes.
  Combined with udtren/Solstice#59, an empty layer stays empty in all six
  modes. A source inside a group passes through `kritarunner` only.
- `process()` on a 6000x4000 layer through `kritarunner`, three runs each:
  RGB Colors from about 0.3 s to 1.1 s, CMYK Colors from about 1.0 s to
  2.5 s. The merges now do real work and the attached group recomposes.
- Limits, by design of the layer stack and not changed:
  - The grayscale modes do not rebuild the original. Their layers hold
    levels, and `add` or `multiply` of grays gives another gray.
  - A partly transparent pixel is not rebuilt exactly. Three or four layers
    of alpha 128 stack to 224 or 240, and in CMYK the `divide` step applies
    at partial strength (at alpha 128, 228 instead of 255).
  - Undo leaves the source hidden: `setVisible()` is not an undo step. Seen
    with and without this change.
- Found, not changed: a test Solstice exited with `0xC0000374` (heap
  corruption) in two runs, with and without the fix, after the GPU
  conversion prompt had stayed open and `document_close` and `file_quit`
  were sent. Not investigated. The prompt appeared because a `[Solstice]`
  group does not set `Solstice/GpuEngineConvertDocuments`; written at the
  top of `kritarc` and under `[General]` together, it does.
- Lessons: `ui_query` lists only named widgets unless `includeUnnamed` is
  set, so a Python dialog looks absent while it is open; compare with
  `EnumWindows`. Reading `projection()` in a probe can change what a later
  step sees, because the first read clones `original()`.

## 2026-11-03 fix: quit while a modal dialog is open

- Cause of the `0xC0000374` exit seen while verifying Channels to Layers:
  `file_quit` with the GPU conversion prompt open closed the main window.
  Its deferred delete ran inside the prompt's `exec()`, and
  `QObjectPrivate::deleteChildren()` freed the `QMessageBox` that lives on
  the stack of `KisGpuEngineUi::offerConversion()` (lldb stack in
  [the pitfall](pitfalls/closing-under-a-modal-dialog.md)). The prompt and
  `file_quit` alone are enough: extra documents and `document_close` do not
  matter, and answering the prompt first exits 0.
- Not specific to the prompt: `file_quit` with Image Properties open crashed
  too (`0xC0000005`). Users cannot close a window that a modal dialog blocks
  (posted `WM_CLOSE`/`SC_CLOSE` and the quit shortcut did nothing; session
  end exits 0), but with two main windows, File > Quit in the second one
  while File > New (window-modal) is open in the first crashed
  (`0xC0000005`).
- Fix: `KisPart::closeSession()` refuses while a modal dialog is open,
  unless it keeps the windows. New `KisPartCloseSessionTest` (fails without
  the fix). Built out of tree from `_build`'s objects; the patched
  `libkritaui.dll` ran from a linked copy of `_install`, which stayed
  untouched. The crashing cases now keep Solstice running and exit 0 once
  the dialog is answered; `KisGpuEngineUiTest` passes.
- Not fixed, test control or scripts only: `document_close` under the GPU
  prompt followed by Convert hangs the GUI thread (the prompt converts the
  image of a closed document).
- Lessons: a `KisMainWindow` cannot be created under `KISTEST_MAIN`
  (`queryExtendedModifiers()` casts `qApp` to `KisApplication`). In a
  response file for the mingw linker, write paths with forward slashes;
  backslashes are escapes.

## 2026-11-03 feature: Fast Image Export saved exports

- The user approved every recommendation of the saved-exports proposal; the
  storage choice and its reasons are in
  [the decision](decisions/fast-export-saved-exports-in-kra.md), the
  behavior in [Lazy Tools](../lazy-tools.md).
- Saving and snapshots work on `KisDocument` clones, so document data that
  must reach the `.kra` needs a line in `Private::copyFromImpl()`;
  `presetDocumentStorage` checks `clone()` for this one.
- `KisDocument::lockAndCreateSnapshot()` plus `setFileBatchMode(true)` on
  the clone exports without the format options dialog and without writing
  `ExportConfiguration-<mime>`, while the source document keeps its batch
  mode. `presetRun` runs on a non-batch document with a timer that fails on
  any modal dialog.
- On Windows, `run_scenarios.py --launch` stops at the first-start question
  "Krita settings and resources were found" when the machine has a Krita
  profile: the scratch profile has no `SOLSTICE_PROFILE` marker. The user
  answered No once; the rerun used a wrapper that pre-created the profile
  folders and the `ready` marker. The runner itself is unchanged.
- Under `--launch`, `query_pixels` right after `document_open` can report a
  busy image; the new scenario waits with `wait_idle` after each open. The
  existing `lazy-fast-export` scenario failed that way at step 45 in the
  same run.
- Running the translation update also marked seven `KisAnimCurvesDocker.cpp`
  strings obsolete: their source was removed on `main` earlier without a
  catalog refresh.
- Lesson: in this Git Bash, quoted here-documents fed to Python still turned
  `\n` into a real newline in two edits; check C++ string literals and
  catalog keys written that way, or use the Edit tool.

## 2026-11-05 release: Solstice 0.8.0

- Released `v0.8.0` at `4b8b580a02a3` (run 41942109402) on 2026-11-05
  11:16 JST and published the website the same day (tidalboxstudio-web #29,
  #30). Evidence:
  [0.8.0 release verification](history/release-0.8.0.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 0.8.0 as released. The duplicate-on-the-same-layer image in
  README and the Move Tool guide is the user's GIF; the old
  `docs/images/duplicate_in_same_layer.png` stays in the tree, unused.
- Lesson: the user's replacement screenshots were 1024x1024 with transparent
  margins, while the site keeps its screenshots without margins. Cropping to
  the alpha bounding box (Pillow, `getchannel('A').getbbox()`) restored that.
  Pillow is installed for `py -3.12`, not for the default Python 3.13.
- Lesson: working-tree text files here are CRLF (`core.autocrlf=true`). An
  edit script that inserts LF-only text leaves mixed line endings; read
  with `newline=''`, edit on LF, and write back CRLF. The here-document
  escape problem of the 2026-11-03 entry above happened again in this log
  entry; the Edit tool fixed it.

## 2026-11-07 Through-Layer Eraser: alpha locked layers

- The tool erases alpha locked layers while the new Tool Options check box
  **Erase alpha locked layers** is checked (default on, user decision):
  [decision](decisions/through-layer-eraser-alpha-locked.md),
  [agent document](../through-layer-eraser.md#architecture-and-lifecycle).
  `KisThroughLayerEraserTest` and the `through-layer-eraser` scenario cover it;
  zh_CN strings added to `po/zh_CN/krita.po`.
- Lesson: `KoCompositeOpErase` ignores channel flags (an upstream `XXX`
  comment), and the GPU erase did not honor the alpha bit either. A test row
  meant to prove the channel-flag change still passed with that change
  removed; check that a new test fails without the fix before relying on it.
- Lesson: `sed -i` in this Git Bash rewrote a CRLF file as LF. Restore CRLF
  afterwards, or edit with Python reading `newline=''`.

## 2026-11-07 release: Solstice 0.8.1

- Released `v0.8.1` at `8ec846b94750` (run 42314221895) on 2026-11-07
  10:29 JST and published the website the same day (tidalboxstudio-web #31,
  #32). Evidence:
  [0.8.1 release verification](history/release-0.8.1.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 0.8.1 as released.
- Lesson: `unzip -q file.zip 'dir/*'` in this Git Bash extracted only the
  top-level file, not the subfolders; extract the whole ZIP with `-d`.
  Python printing CJK text to this console fails with cp932; write the
  needles as escapes or set `PYTHONIOENCODING=utf-8`.

## 2026-11-07 fix: Asset Library settings sync between docker and welcome page

- The docker read `config.json` only at construction and saved its whole
  settings on every resize, so folders added from the welcome page did not
  appear in the docker and were later overwritten. Docker runtime saves now
  use `KisAssetLibrarySettings::saveLayout()` (layout keys over the current
  file), Welcome saves start from the current file, and
  `KisAssetLibrarySettingsNotifier::sigSaved()` makes every docker and the
  visible welcome page adopt changed folders/display settings.
  [Asset Library](../asset-library.md#architecture-and-behavior).
- `KisAssetLibraryTest` passed (15 incl. new
  `testViewsDoNotOverwriteEachOther`); `kritaui` and the docker installed.
  Interactive check in the app is pending.
- New pitfall: [Two views writing one settings file](pitfalls/shared-settings-file-stale-writes.md).

## 2026-11-09 intake: upstream 2026-W46 and held U-2026W44-11

- Reviewed the 2026-W46 report against `main` b7455e411a. Ledger: W46-01
  and W46-02 (theme colors, links) held until their soak date 2026-11-23;
  W46-09 (icons) rejected. W46-03 to -08 wait for an upstream release and
  are not recorded yet (no user decision).
- U-2026W44-11 (font search) was approved, applied, then stopped before
  pushing: the chain `e4059e83` -> `a62eacc82f` -> `ec6a328c80` breaks font
  selection. `TestSvgText` on Linux: `main` 158 passed / 69 failed, chain
  140 / 87 (every lookup returns "Noto Sans Adlam"; "Ahem" not found),
  chain plus `compare(...) == 0` 148 / 79 (width and oblique selection).
  Upstream master is unchanged. The user kept it held until 2026-11-23,
  then reject unless upstream fixes it. The local commits were dropped.
- Not checked: nothing was installed; no app run.
- Lessons: [upstream decision page](decisions/upstream-selective-intake.md)
  (soak is not proof; run "broken" tests against a `main` baseline;
  Hermes missed `e4059e83`). Running `TestSvgText` deletes the tracked
  `libs/flake/tests/data/fonts/{CSSTest,testFontsCozens}/.uuid` files;
  restore them with `git checkout --` afterwards.

## 2026-11-11 feature: Test Control `gpu_fault` for the GPU failure UI check

- The GPU engine's failure warning and save guards (GPU checklist item 16)
  had no way to be triggered in a running Solstice: the backend's fault
  injection was reachable only from `KisGpuPaintDeviceTest` and
  `KisGpuSaveTest`. Test Control now exposes it as `gpu_fault`
  (`downloadFailures`, `reset`), and `session_info` reports `lostTiles` and
  `downloadedTiles`. [Test control](../test-control.md#tools-phases-0-4).
- Live run on Windows (RGBA F32, GPU brush): 1 injected failure recovers
  through the tile-by-tile retry; 1000000 loses tiles, stops the engine and
  shows the warning; `reset` resumes GPU work. The warning counted 1 tile
  while 5 were lost (it counts when shown).
- Not done: the item 16 acceptance itself (dialogs, Save As, export,
  save-on-close, autosave) is still pending.
- Lesson: an injected failure count is per read-back submission, retries
  included, so a count of 1 never loses content; simulate a lost device with
  a large count.

## 2026-11-11 ingest: white rectangle while painting (not reproduced)

- Report: with an RGBA float document, a white rectangle the shape of an
  update rect sometimes appears while painting (on a transparency mask and
  on plain layers); Undo/Redo repaints it. The user's profile keeps
  documents unconverted (`Solstice/GpuEngineConvertDocuments=2`), but this
  document is RGBA float, so the GPU engine is used.
- Added `KisGpuProjectionStressTest` (see the
  [GPU engine build/test notes](../gpu-engine.md#build-test-and-install)):
  7,500 strokes over 15 rows (F32/F16, pass-through or normal group,
  GPU/CPU brush, LOD 1/2) with merges running during painting; the
  projection always equalled a full refresh.
- Live through Test Control (scratch profile, `_install` of 2026-11-07,
  RTX PRO 6000 Blackwell, driver 596.86, zoom 50 %): 400 F32 and 300 F16
  strokes plus a 60-stroke trial, one transparent layer. Canvas captures
  were byte-identical before and after toggling `softProof` twice
  (textures refetched without a merge); projection hashes after Undo/Redo
  changed in a few strokes but stayed within 2/255 (float rounding).
- Not covered: the reported layer stack in the live run, real tablet input,
  whether the canvas used the GPU upload path (the
  `KRITA_GPU_CANVAS_DEBUG` output did not reach the log). Open question
  recorded in [GPU engine risks](../gpu-engine.md#risks-and-open-questions).
- Lessons: comparing canvas captures in pure Python (PNG decode) takes
  minutes per image; compare the bytes first and decode with .NET or a
  native library. `refreshGraphAsync()` then `waitForDone()` is the
  in-process stand-in for the Undo/Redo that removes such artifacts.

## 2026-11-11 ingest: At least 1 pixel

- New Freehand Brush option **At least 1 pixel** (kritarc
  `Solstice/BrushMinimumOnePixel`, on by default): brush-based engines and
  Quick Brush raise dabs below 1 px to 1 px, at the level-of-detail 0
  scale. The value travels in the stroke's preset clone
  (`Solstice/MinimumOnePixelDab`, written by `KisResourcesSnapshot`).
  Feature reference: [At least 1 pixel](../brush-minimum-one-pixel.md).
- New pitfall: [writing a paint op setting clears the brush caches](pitfalls/paintop-settings-setproperty-clears-caches.md).
- Updated [build, format and test pitfalls](pitfalls/build-format-test.md):
  `clang-format --lines --sort-includes=false` keeps include order.
- Lesson: a 1 px antialiased auto tip line holds about 0.62 alpha per
  column (RGBA8), not 1.0; compare a raised line against a real 1 px brush
  instead of a fixed threshold (`KisBrushMinimumOnePixelTest`).

## 2026-11-11 acceptance: GPU failure UI (checklist item 16)

- User-operated with Test Control's `gpu_fault` on scratch profiles
  (installed 0.7.0 `317907b` libraries plus the PR #70 plugin; no
  save-guard source changed since). Passed: a loss during Ctrl+S kept the
  `.kra` target intact with one non-modal warning; the pre-save warning's
  Cancel, Save Anyway and Save as New File; the warning on Save As, Export
  and save on close; a later loss during a PSD export kept the target
  intact. Not checked: the autosave exemption, `supportsIO() == false`
  filters. [GPU Engine item 16](../gpu-engine.md#manual-regression-checklist).
- Findings left for the user: the warning counts only the tiles lost when
  it appears (256 of 285, 45 of 56); its texts are untranslated; a refused
  save replaces the `~` backup.
- New pitfall: [GPU tiles are read back soon after every stroke](pitfalls/gpu-tiles-read-back-after-strokes.md).
  The first export attempts succeeded because the Layers and Overview
  dockers had already read the strokes back, and PNG reads only the
  projection. `gpu_fault reset` does not give a clean repeat: strokes after
  it were not left on the GPU, so the test docs now say to restart.

## 2026-11-11 release: Solstice 0.9.0

- Merged the open pull requests #72 and #73, then released `v0.9.0` at
  `eb169f073da7` (PR #74, run 43022003263) on 2026-11-11 23:18 JST and
  published the website the same day (tidalboxstudio-web #33, #34).
  Evidence: [0.9.0 release verification](history/release-0.9.0.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 0.9.0 as released.
- Lessons: a pull request whose branch is checked out in another session's
  worktree can be fixed from a detached HEAD here and pushed with
  `git push origin HEAD:<branch>`, without touching that worktree. Wiki
  `related` takes wiki pages only; feature documents go under `sources`.

## 2026-11-12 ingest: device extent race, white rectangle re-read

- Re-read the tile residency, copy-on-write, eviction, merge and canvas
  code for the white rectangle reported on 2026-11-11. Measured the
  screenshot: 183x30 px, straight edges, fitting the 64 px tile grid at
  about 48 % or 41 % zoom, so the first reading (the shape of an update
  rect) was too narrow. Both zooms use instant preview with a large brush;
  its resume path issues grid-aligned strips
  (`KisRegion::fromOverlappingRects(..., 64)`), for which the projection
  clear drops whole tiles on the CPU.
- Found and fixed a lost update in `KisTiledExtentManager::updateExtent()`
  (upstream code): the extent could stay smaller than the tiles, and
  compositing skips a layer outside its extent. New pitfall:
  [A device extent smaller than its tiles](pitfalls/extent-smaller-than-tiles.md).
  Test `stressTestExtentAfterConcurrentAdds` fails without the fix (261 of
  50,000 rounds) and passes with it. Not shown to cause the report.
- Checked and found consistent: the CPU/GPU validity word, download against
  publish ordering (state mutex), eviction pins, restore of pending
  copy-on-write clones. Two narrow windows remain theoretical: a pre-made
  clone created between `dropClones()` and the publish of an in-place GPU
  write, and a read-only snapshot published while a CPU write lock is held
  (cleared at unlock).
- Lesson: `KisGpuProjectionStressTest` cannot see a wrong extent; noted in
  the GPU engine build/test notes.

## 2026-11-12 release: Solstice 0.9.1

- Released `v0.9.1` at `02090017a7f7` (PR #76 fix, PR #77 version, run
  43134758192) on 2026-11-12 11:22 JST and published the website the same
  day (tidalboxstudio-web #35, #36). Evidence:
  [0.9.1 release verification](history/release-0.9.1.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 0.9.1 as released.
- Lessons: when the session cannot merge, prepare everything that does not
  depend on the merge (version PR, website branch) and check the PR state
  after each "merged" reply; one reply referred to the earlier of two open
  website PRs. The release notes state that the fix is not shown to remove
  the reported white rectangle.

## 2026-11-12 GPU engine: moved layers and groups (phase 4.112)

- Request: find out whether moving an image with the Move Tool can be made
  faster, then start with a benchmark. Cause: the GPU merge refused layers
  whose offset was not a multiple of 64 pixels (CPU fallback with a
  tile-by-tile readback of the projection on every step).
- `composite_layers.comp` reads every layer through its own tile table
  with a pixel shift; `tryAdd()` and `composite()` accept any layer offset.
  A group's projection stays at 0,0 (`KisGroupLayer::setX()`, position in a
  `KisLodCapableLayerOffset`); the Move Tool uses loose bounds for groups.
  Reference: `docs/agent/gpu-engine.md`, "Moved layers and groups (phase
  4.112)"; record in
  [the phase history](history/gpu-phases-4.93-.md#moved-layers-and-groups-phase-4112).
- New benchmark page: [Move Tool updates](benchmarks/move-layer-updates.md)
  (`KisMoveLayerBenchmark`): an unaligned step of a full-canvas layer
  166 → 9 ms, a group step 70-110 → 16 ms, no downloads.
- Lessons: (1) clang-format on the changed lines of an upstream file still
  sorted its whole include block and rewrote the constructors
  (`kis_group_layer.cc`), as
  [the format pitfalls](pitfalls/build-format-test.md) warn; check the diff
  and restore. (2) `kritarunner`
  uses the user's real profile and stalled in resource synchronization
  while the user's Solstice was running; use a test binary for
  measurements. (3) A paint device's offset has a level-of-detail value of
  its own; replacing it with plain integers would have broken Instant
  Preview moves.
- The user's first try was still slow (a group with a layer style in an
  RGBA F16 document of 68 layers). A benchmark on that `.kra`
  (`KisMoveDocumentBenchmark`) showed about 330 ms per step for the exact
  bounds of the moved layers, engine on or off: `KisPaintDevice::moveTo()`
  dropped the cached bounds. They are now translated; the step went from
  364 to 29 ms (GPU engine on: 522 to 31 ms, where the layer style's
  readback is now batched). New pitfall:
  [Exact bounds after a move](pitfalls/exact-bounds-after-move.md).
- Lesson (4): a synthetic benchmark measured 0.6 ms where the user's
  document needed 330 ms. Measure a real document before handing off a
  performance change.
- Not verified: the manual check (GPU engine checklist item 19), and a
  Move Tool stroke with Instant Preview in an automated test
  (`move_stroke_test` is registered as broken upstream).

## 2026-11-12 GPU engine: transparency masks (phase 4.113)

- Request: work through the remaining CPU-only items of the GPU engine
  guide. The user chose masks and filter layers first; integer layers,
  small filter areas and wrap-around mode stay on the CPU by design. The
  queue is in `docs/agent/gpu-work-priorities.md`.
- Transparency masks are applied on the GPU (`KisGpuCoveragePass`,
  `KisGpuProjectionCompositor::applyCoverage()`), and a layer whose effect
  masks are all transparency masks copies its original on the GPU
  (`KisLayer::gpuAppliesEffectMasks()`), Clone Layers included. Reference:
  `docs/agent/gpu-engine.md`, "Transparency masks (phase 4.113)".
- New benchmark page:
  [Masked layer updates](benchmarks/masked-layer-updates.md): a dab update
  on a masked layer 2.19 → 0.31 ms, 24.6 → 0 downloads.
- Not verified: the manual check (GPU engine checklist item 20).

## 2026-11-12 GPU engine: Stroke layer style (phase 4.114)

- Before starting the filter layers, the user's documents were counted
  (79 `.kra` files, metadata only): 73 Stroke styles and 7 filter layers
  in float documents; every stroke is Outside with a solid color. The
  user chose the stroke first.
- A layer or group whose only style effect is such a stroke is composited
  with it on the GPU (`KisGpuStrokeStylePass`,
  `KisLayerStyleProjectionPlane::gpuCompositesStyles()`/`applyOnGpu()`).
  The merger's temporary projection is copied on the GPU. Reference:
  `docs/agent/gpu-engine.md`, "Stroke layer style (phase 4.114)".
- New benchmark page:
  [Layer style updates](benchmarks/layer-style-updates.md).
- Lesson: count what the user's documents contain before choosing the
  next target. The first plan (filter layers) would have covered 7
  places; the stroke covers 73.
- Not verified: the manual check (GPU engine checklist item 21).

## 2026-11-12 GPU engine: filter layers (phase 4.115)

- Filter layers whose filter has a GPU form are filtered into their
  original device on the GPU (`KisUpdateOriginalVisitor::filterOnGpu()`,
  `KisGpuProjectionCompositor::transformColors()`): Desaturate by
  arithmetic, Posterize and channel curves in RGBA F16 by tables that the
  CPU transformation fills (`KisGpuColorTransform`). The Copy blend mode
  at full opacity is composited on the GPU. Reference:
  `docs/agent/gpu-engine.md`, "Filter layers (phase 4.115)".
- New benchmark page:
  [Filter layer updates](benchmarks/filter-layer-updates.md): a dab below
  the user's Desaturate and Posterize stack 12.44 → 0.36 ms,
  24.8 → 0 downloads.
- New pitfall: [Tests load the installed plugins](pitfalls/tests-load-installed-plugins.md).
  Parity page: items 15-17 (tables filled by the CPU, asking the CPU which
  formula it uses, GPU float division). Copy semantics page: the Copy
  blend mode of a layer.
- Lesson: read the wiki pages of the area again after a context
  compaction. The fma, division and Copy fast path findings were already
  there.
- Not verified: the manual check (GPU engine checklist item 22).

## 2026-11-12 GPU engine: filter masks and Color Reference (phase 4.116)

- Filter masks whose filter has a GPU form are applied to their layer's
  projection in place (`KisFilterMask::applyOnGpu()`); the hook is now
  `KisFilter::gpuColorTransform()`. The Color Reference filter has a GPU
  form in RGBA F16: forward conversion tables, backward thresholds found
  by bisection, its arithmetic repeated in double. Reference:
  `docs/agent/gpu-engine.md`, "Filter masks and Color Reference (phase
  4.116)"; `docs/agent/color-reference.md`, "GPU path".
- Benchmark page extended:
  [Filter layer updates](benchmarks/filter-layer-updates.md): a dab inside
  a group with a Color Reference mask 25.7 → 0.49 ms; the user's document
  333 → 10.4 ms per Move Tool step.
- Parity page: items 18 (inverting a monotonic conversion by thresholds)
  and 19 (no tolerance comparison through a nonlinear filter); item 16
  extended (`toFloat()`, `roundToHalf()`).
- Not verified: the manual check (GPU engine checklist item 23).

## 2026-11-12 GPU engine: projection status brought up to date

- `docs/agent/gpu-engine.md` still described the projection as of phase
  4.111 in two places written before today's phases: "Projection
  (implemented in phase 2)" (layer styles, adjustment layers and filter
  masks as split points) and the "Unsupported in the GPU projection" risk
  (layer styles, layers off the 64 px grid). Both now name what phases
  4.112 to 4.116 changed.
- Lesson: a phase adds its own section, but the older summary sections
  that state "unsupported" or "split point" need the same edit. Search
  the document for the feature's name before closing a phase.

## 2026-11-12 GPU engine: crash when a filter mask was added (tile data lifetime)

- Found by the user's manual check of phase 4.116: adding a Desaturate
  filter mask to a paint layer at x = -10 crashed in
  `KisGpuTileAccess::prepareImpl()`. A read-only GPU access kept a raw
  `KisTileData *`; another merge job's CPU mask freed it. Fixed with
  `KisTile::referencedTileData()` in the access and in the batched
  download.
- New pitfall:
  [GPU readers need a tile data reference](pitfalls/gpu-readers-need-a-tile-data-reference.md).
  Reference: `docs/agent/gpu-engine.md`, "GPU access API".
- The crash log (`%APPDATA%\Solstice\logs\kritacrash.log`) had the stack
  with source lines; it named the function, and reading which states leave
  a tile data without a buffer named the cause.
- A stress test did not reproduce the race; a single-threaded replay that
  counts tile data in the store fails without the fix.
- Not verified: the user's scenario in the application after the fix.

## 2026-11-12 GPU engine: manual checks of phases 4.112 to 4.116

- The user ran checklist items 19 to 23 (moved layers and groups,
  transparency masks, the Stroke layer style, filter layers, filter masks
  and Color Reference) in the development build and reported them OK.
- The run found the crash recorded above (a filter mask on a layer off
  the tile grid). With the fix installed the user reported that it did not
  occur again.
- A question from the run, not a defect: a Desaturate filter layer inside
  a group and a Desaturate filter mask on the group look different when
  the group also has a Color Reference mask. A group's masks are applied
  after its children, bottom mask first, so the filter layer runs before
  the Color Reference mask and the filter mask above it runs after. The
  CPU does the same.

## 2026-11-12 GPU engine: the Ctrl+Y diagnostic does nothing in float documents

- The white-rectangle entry of `docs/agent/gpu-engine.md` ("Risks and open
  questions") asked for a soft proofing toggle (Ctrl+Y twice) to refetch
  the canvas. The user tried it: "Soft Proofing doesn't work in floating
  point". `KisView::slotSoftProofing()` returns before the canvas refetch
  for float documents, so the step never did anything where the GPU
  engine runs. Replaced by turning a channel off and on in the Channels
  docker (`KisCanvas2::channelSelectionChanged()`), from the code.
- Lesson: try a diagnostic step in the application before writing it into
  a checklist; the step had been written from the canvas code alone,
  without the view's early return.

## 2026-11-12 GPU engine: default on only on verified GPUs

- The user asked how other GPUs should be handled, having only a Blackwell
  card and no plan for another. Decision: the engine starts by itself on
  NVIDIA Blackwell only; other capable GPUs need the new option "Also use
  it with graphics cards it was not verified with"
  (`Solstice/GpuEngineUnverifiedDevice`).
  [Decision](decisions/gpu-verified-devices.md); reference in
  `docs/agent/gpu-engine.md` ("Verified devices").
- This replaces the 2026-10-14 entry "other GPUs are untested, not
  CPU-only": they are CPU-only now until the option is checked.
- A refused device goes down the path a machine without a usable Vulkan GPU
  already took, so no call site needed a new case.
- The settings status line could not have named the card before the first
  float document was opened (the backend is created lazily), and would have
  said "Enabled; starts with the first RGBA float document" on a card where
  it never starts. `KisGpuContext::probeDevice()` asks Vulkan without
  creating a device.
- Not verified: the settings and the refusal in the running application
  (checklist item 24); the behavior on a GPU other than Blackwell, which is
  only simulated with `KRITA_GPU_TREAT_DEVICE_AS_UNVERIFIED=1`.

## 2026-11-13 GPU engine: manual check of the verified-device rule

- The user ran checklist item 24 (the refusal, the status line and the
  opt-in, with `KRITA_GPU_TREAT_DEVICE_AS_UNVERIFIED=1` on the Blackwell
  machine) and reported it OK. No other GPU was tried.

## 2026-11-13 Solstice 1.0.0 prepared

- The user asked for the next release to be 1.0.0 and for the build, the
  GitHub Release and the website to be done by a cloud session. The local
  session set the version, wrote the history row and a
  [handoff page with draft notes](history/release-1.0.0.md).
- The user stated no meaning for 1.0.0 beyond the number, so the documents
  claim none: the GPU Engine guide keeps "(experimental)", and
  `docs/versioning.md` says that limits stay as each guide describes them.
- A cloud session starts from the repository alone. What it needs from the
  local session (what was checked by hand, what was not, the behavior
  change of PR #86 for the notes) has to be in the repository before it
  starts, not in the local conversation.

## 2026-11-13 release: Solstice 1.0.0

- Released `v1.0.0` at `0bb81c7190dd` (PR #87, run 43246462782) on
  2026-11-13 08:47 JST and published the website the same day
  (tidalboxstudio-web #37, #38). Evidence:
  [1.0.0 release verification](history/release-1.0.0.md).
- README, the guide index and the [version ledger](../versioning.md#history)
  now describe 1.0.0 as released.
- Lessons: a cloud session can build and check a release but cannot create
  the GitHub Release (HTTP 403), so the release itself needs a local
  session. The packaged `SHA256SUMS.txt` has CRLF line endings; strip them
  before `sha256sum -c` on Git Bash.

## 2026-11-13 ingest: Show in File Explorer

- Recent Images and both Asset Library menus got **Show in File Explorer**
  (`libs/ui/utils/KisShowInFileExplorer.*`); documented in
  `docs/asset-library.md`, `docs/agent/asset-library.md` and
  `feature-inventory.md`.
- Lesson: `update_translations.py --lang ja` reorders `po/ja` on Windows
  too, not only with Linux gettext; added to
  `pitfalls/translation-extraction.md`.

## 2026-11-13 feature: a Layer Comp per Fast Image Export saved export

- Saved exports can export one Layer Comp each, applied to a snapshot;
  Layer Comps got a persistent id. Decision and reasons:
  [saved exports live in the `.kra`](decisions/fast-export-saved-exports-in-kra.md#layer-comps-2026-11-13);
  details in [Lazy Tools](../lazy-tools.md) and [Layer Comps](../layer-comps.md).
- Lessons: applying a comp hides nodes it does not record, including a
  selection mask made later, and a hidden selection mask is no longer the
  global selection, so take the selection from the live document. Adding a
  data member to a `libs/image` class changes the size every `new` in other
  libraries compiles in: build everything that includes the header before
  installing. `clang-format-diff.py` re-sorted a whole include block and
  re-indented a neighbouring comment in upstream files; compare the diff
  after formatting (see [build pitfalls](pitfalls/build-format-test.md)).
- Layer Comps: double-clicking a name now renames it in place instead of
  applying the comp (user request while testing). `QAbstractItemView` emits
  `doubleClicked` before it opens the editor, so a handler that applies on
  double-click must skip editable indexes.
- Fast Image Export: the configured export folder is the default Destination
  and the choice is remembered (`Solstice/FastExportDestination`). Tests and
  test-control scenarios that relied on the old default now choose the
  document's folder explicitly.

## 2026-11-13 release: Solstice 1.1.0

- Open PRs #89 and #90 merged, version 1.1.0 (PR #91), regular release
  `v1.1.0` at `9c6299a73fe5` (run 43359604919), website published (web #39,
  #40). Record: [release 1.1.0](history/release-1.1.0.md); README, the user
  guide index and the versioning history updated.
- Lesson: a merge of two feature PRs that each add a wiki log entry for the
  same day conflicts only there; keep both entries in merge order.

## 2026-11-13 verification: Lazy Tools manual check 15

- The user ran manual check 15 (saved exports with Layer Comps) in 1.1.0
  and reported no problems; recorded in `lazy-tools.md` and
  [release 1.1.0](history/release-1.1.0.md).

## 2026-11-13 fix: Reload Original Preset keeps the stroke previews

- User report: Reload Original Preset made the Brush Presets docker load
  the images of all brushes again. `KisAllResourcesModel::reloadResource()`
  emits `dataChanged` for the row without roles, and
  `KisBrushStrokePreviewCache` invalidated its whole lookup state for any
  such signal of the preset model. A preset's row now only concerns that
  preset ([Brush Stroke Preview](../brush-stroke-preview.md),
  "Architecture and lifecycle"). Scratch instance with 18 visible
  previews: 18 lookups after the action before, none now; the brush size
  goes back to the saved one as before.
- Lesson: `dataChanged` without roles means "anything in these rows", not
  "anything in the model". A cache that listens to a model has to use the
  row range, and say why the rest is unaffected (here: the request id
  holds the saved checksum).
- Lesson: an A/B inside one build is cheap for such a check. A temporary
  environment variable switched the old behavior back on, and temporary
  log lines counted lookups; both were removed before the commit.
- Lesson: write the failing test first when the user reports a symptom.
  `testPresetChangeKeepsOtherPreviews` failed on the old code at the line
  that states the symptom.
## 2026-11-13 size: preset text leaves the resource database's thumbnails

- The user's `resourcecache.sqlite` was 500.7 MB. 187 MB of it were the
  `preset` text chunk of 636 brush preset thumbnails (the whole preset,
  embedded brush tips included, stored by Krita 5.0 and 5.1; the database
  dates from 2022 and was imported). `KisResourceCacheDb::initialize()`
  now removes the text chunks from large preset thumbnails and compacts the
  file ([feature inventory](../feature-inventory.md), "Undocumented custom
  changes"). Rehearsed on a scratch copy of the user's whole resource
  folder: 177.2 MiB removed from 253 thumbnails, 222.7 MB afterwards,
  `registerResources` 3.0 s on that start and 0.47 s on the next, all
  resources and storages still there, nothing done on the second start.
- User decisions: clean automatically at start (not a one-off script), and
  leave the pattern thumbnails (166 MB, stored at full size) alone.
- Lesson: a guess about SQLite was wrong and cheap to check. Columns behind
  the thumbnail blob do not make queries slow (a full scan of `resources`
  takes 5 ms); the cost of the text was disk, memory and decoding on first
  display.
- Lesson: a database built by the current build has no such text (276
  presets, 8 MB of thumbnails), so the fix is a clean-up, not a change of
  what is stored.
- Lesson: test instances with a scratch profile ask the first-start
  question on a machine that has a Krita profile; the user pressed No many
  times before saying so. Set `SOLSTICE_LEGACY_CONFIG_DIR` and
  `SOLSTICE_LEGACY_RESOURCE_DIR` to empty folders
  ([Test control](../test-control.md#scenario-runner)). And
  `solstice.com --version` opens a message box instead of printing.
- Open, found on the way: a scratch profile that held only a copy of the
  database (no bundle files) crashed at start in
  `KisStorageModel::removeStorage()`, reached from
  `KisResourceLocator::synchronizeDb()` for a storage whose file is gone.
  Not looked into; a normal profile whose bundle was deleted outside
  Solstice may hit it.
- Open: three test launches in a row ended with exit code 0xC0000135 and no
  output, then the same commands worked. Cause not found.
## 2026-11-13 performance: brush setting changes skip the closed Brush Editor

- Every change of the current preset refreshed the closed Brush Editor and
  searched the preset lists. Measured first, with temporary
  `KisScopedPerformanceLogger` scopes in a scratch instance (276 presets,
  size set 15 times through test control): 1.4 ms per change, of which
  `KisPaintOpPresetsEditor::resourceSelected()` was 0.63 ms (about 1.7 calls
  per change) and eight `KisPresetChooser` instances together 0.3 ms. After
  the change: 0.01 ms with the Brush Presets docker hidden, 0.17 ms with it
  shown ([feature inventory](../feature-inventory.md), "Undocumented custom
  changes"). The cost grows with the number of presets; the user has 989.
- The static audit had described this as "builds a resource model and scans
  all presets on every setting change". True, but small: about 5 % of the
  GUI thread during a size drag at most. Worth the change only because the
  fix is a visibility check.
- Lesson: a widget that skips its updates while hidden needs a refresh on
  show that already exists and is checked. Here it did
  (`brushEditorShown()`), and a test control run confirmed it: after size
  and preset changes with the editor closed, the name label, the dirty and
  reload buttons and the save button were right when it opened, and
  followed changes while open.
- Lesson: `KisTagResourceModel::indexForResourceId()` returns an index in
  another column than the proxy's `indexForResource()` loop, so the two
  lookups of `KisTagFilterResourceProxyModel` are not interchangeable; the
  row search there was left alone.
- Lesson: check that a cache test can fail. Without the invalidation in
  `resetQuery()`, `testIndexForResourceIdFollowsChanges` fails.
- Open: with the Brush Presets docker shown, every setting change still
  emits `dataChanged`, which restarts the stroke preview requests
  (`updatePreviewRequests()` walks all rows).
## 2026-11-13 performance: Quick Adjust polls only while shown

- `QuickAdjustDock`'s 200 ms timer ran for the whole session in every main
  window, hidden or not, and each tick built four status icons, set them
  (a repaint) and, with the Tool Options pad on, laid the borrowed Tool
  Options out again. The timer now runs
  only between `showEvent()` and `hideEvent()`, and a status icon is set
  only when its state changes ([Quick Access](../quick-access.md),
  "Preserved behavior"). The polling itself stays: an event-driven version
  would have to cover every path that changes the brush, the active layer,
  the selection outline action, the gesture setting and the Tool Options'
  size, for no measured gain.
- Lesson: a button that is checkable toggles on the click, before the state
  it shows follows. "Skip when the state is unchanged" has to compare the
  shown state and the checked state, or a click that changed nothing leaves
  the button checked.
- Lesson: `QIcon::cacheKey()` tells a test whether an icon was set again,
  but only for icons that load: the test program needs the image files in
  its resources (a missing file gives a null icon with key 0).
- Not measured: the per-tick cost before and after. The change removes
  work; it was not profiled.
## 2026-11-13 performance: Text Properties docker loads on first show

- Found by a logged start (`krita.performance`): of about 6.6 s to the end
  of `KisApplication::start()`, 1.04 s were `createDockWidget(TextProperties)`,
  the docker's QML, loaded whether the docker is shown or not.
  `TextPropertiesDock` now loads it when its contents are first shown
  ([feature inventory](../feature-inventory.md), "Undocumented custom
  changes"). Scratch instance through test control: 3 ms at start, one
  load of 0.87 s on the first `docker_show`, none on the second, no QML
  errors, clean quit.
- Lesson: `docker_show` and the `krita.performance` log are enough to check
  a lazily built docker without the user's profile. The QML's "Binding loop
  detected" warnings mark the moment it is instantiated.
- Lesson: the development build exits at once when started without
  `env.bat` and the Python environment; start `solstice.com` the way
  `build-tools/paint-trace/run.cmd` does.
- Not verified by an agent: the docker's contents on screen (test control
  has no capture of a docker) and editing text properties with it.
## 2026-11-13 audit and fix: CPU time from start to everyday use

- The user asked where the CPU side could improve. A static read of the
  start, painting and UI paths was followed by measurements on scratch
  copies of four of their documents and one logged start; the saved answer
  is [CPU performance audit](queries/cpu-performance-audit-20261113.md).
- Fixed: `KisPaintDevice::calculateExactBounds()` scans tile by tile
  (`Impl::calculateExactBoundsTileWise()`). All layers of a 5319x4705 RGBA8
  painting: 3.5 s to 72 ms; the slowest layer 422 ms to 9 ms
  ([exact bounds scan](benchmarks/exact-bounds-scan.md)). Same rect as
  before (`testExactBoundsTileWise`), no tile inside the content is read
  (`testExactBoundsReadsBorderTilesOnly`).
- Lesson: the static ranking was wrong at the top. The item it put first
  (layer styles growing update rects) cost nothing measurable in the
  user's documents, and the largest real cost was fourth. A second corpus,
  the paintings in the Asset Library folders (RGBA8, large canvases, tiles
  far outside the canvas), behaves differently from the game assets.
- Lesson: check that a new test can fail. Removing the per-pixel fallback
  of the alpha test made `testExactBoundsTileWise` fail (RGBA16, an alpha
  that rounds to 0), as intended.
- Lesson: a brute-force reference over `extent()` never ends for a device
  with a visible default pixel (its extent is infinite); search
  `region().boundingRect()` there.
- Open, not started: the start-up candidates of the audit (Text Properties
  docker 1.0 s, 2.9 s of the main window constructor not yet split, the
  OpenGL probe 0.5 s).

## 2026-11-13 verification and merge: the CPU performance changes

- The user ran the manual checks of the six changes of this day in the
  development build (a local branch that merged all of them) and reported
  no problems: the exact bounds scan, the Text Properties docker, Quick
  Adjust's timer, the closed Brush Editor, the resource database clean-up
  and Reload Original Preset. The first start on the real profile removed
  177.2 MiB of preset text from 253 thumbnails; the database went from
  500.7 MB to 222.7 MB (usage log).
- Merged in order at the user's request. Each pull request appended to
  this log, and three added a row to the feature inventory, so every one
  after the first conflicted with `main` there; main was merged into the
  branch and both sides were kept.
- Lesson: for a series of small pull requests made on one day, the log and
  inventory conflicts are certain. Resolving them in a separate worktree
  avoids touching the checkout that the build tree compiles. Under the
  scratch folder a full worktree fails on Windows path lengths, and one
  with only `docs` and `dev-tools` makes `check_docs.py` report every link
  to a source file as missing (166 errors that were not real): check out
  everything except the few folders with over-long paths.
- Lesson: `main` requires the documentation check, so a branch cannot be
  merged right after a push. Stacking the branches (each one merged with
  the one before) let all checks run at once, and no branch needed another
  push after its predecessor was merged.

## 2026-11-13 documentation: README restructured, benchmarks added

- The user asked what could be improved in how the repository and the
  website look and read. Found and fixed first: the README's download link
  still pointed at v0.5.0 (now `/releases/latest`), and four places said
  the GPU engine is on by default (only on NVIDIA Blackwell since 1.0.0).
  The repository got its website field, a corrected description and less
  redundant topics.
- README: badges and a link row under the tagline, the screenshot before
  the text, a short GPU summary instead of the eleven-row table, and
  representative benchmark rows with a speed-up column. The complete lists
  and the measurement details live in `docs/gpu-engine.md`, which already
  had the lists.
- New benchmark rows, from numbers the wiki already held: the layer stack
  updates of 1.0.0 (Move Tool, masks, Stroke style, filter layers) and the
  exact bounds scan. They compare the GPU engine before and after, or the
  CPU before and after, and say so; the earlier tables compare CPU and GPU.
- Lesson: I reported the site's "New in 0.6.0" as a stale statement. It is
  the site's convention to name the version a feature arrived in. Check
  whether a pattern repeats before calling one instance an error.
- Not done: start-up time is not in the benchmarks (it needs a new
  measurement on the user's profile after the Text Properties change), and
  a custom social preview image has to be uploaded in the repository
  settings by the user.

## 2026-11-13 release: Solstice 1.1.1

- The user asked for the day's CPU performance work and the Reload
  Original Preset fix to be released as 1.1.1, then the website published.
  Record: [1.1.1 release verification](history/release-1.1.1.md).
- Order kept: version preparation (PR #102), build on the merged commit,
  package checks, GitHub Release, then the site's `develop` into `main`.
  The site's version change waited on `develop` during the build, so the
  publication was one merge after the release existed.
- Lesson: the live site still answered with the old version for a short
  time after the merge. Waiting on `/go/release` in a loop until it names
  the new tag is a better check than one request and a guess.
- Not verified: the release package was not started.

## 2026-11-16 intake: upstream 2026-W47

- Reviewed the 2026-W47 report against `main` 1da1bd50e7. Adopted
  W47-01 (`savingImage` not restored in `serializeToNativeByteArray()`),
  W47-02 (eraser button actions mark the preset dirty) and W47-03 (MyPaint
  sensor curves loaded as non-corner points). All three applied without
  3-way fallback conflicts and the merged code was read against `main`.
- Ledger: W47-04 to -07 held, W47-08 to -12 rejected, W45-06 held until
  2026-11-23 (same file and same kind of rewrite as held U-2026W44-11).
  W45-07 to -16 and W46-03 to -08 are still not recorded.
- The share answers at `192.168.1.22`; `192.168.1.37` is gone. The helper
  `scripts/intake.sh` on the share still names the old address, so a
  scratch copy was used.
- `cmd /c "call env.bat >nul && ..."` from Git Bash fails with "The system
  cannot find the path specified" and a piped `tail` hides the failure:
  do not redirect `env.bat`, and print a marker after the build.
- Built `kritaimage`, `kritaui`, `kritamypaintop`; `kis_cubic_curve_test`,
  `KisMyPaintOpTest` and `KisMyPaintParityTest` passed; the three were
  installed. Not verified: the zip-handler assert, the eraser toggle and
  MyPaint preset activation in the running app (manual checks pending).

## 2026-11-18 ingest: brush strokes on vector layers

- New feature on `claude/vector-layer-brush-strokes` (not committed when
  this entry was written): the brush tools draw on a vector layer and each
  stroke becomes a `KisBrushStrokeShape`. Documents:
  `docs/vector-brush-strokes.md`, `docs/agent/vector-brush-strokes.md`.
- Source of the idea: the user's request, pointing at a custom build shown
  in krita-artists.org topic 48515. That thread describes no design; this
  one reuses the Brush Stroke Layer's recording and replay.
- New pitfall:
  [temporary image destroyed outside the GUI thread](pitfalls/temporary-image-destroyed-off-gui-thread.md),
  with the test deadlock against `TransformShapeLayerDeferred`.
- Lessons: a vector layer's repaint is a spontaneous job and waits for open
  strokes, so the finished stroke is painted into the layer's device before
  the preview goes; `clang-format --lines` re-sorted four include blocks
  again (restored from `HEAD`).
- Measured: redrawing 100 short strokes at twice the size took 863 ms in
  `KisVectorBrushStrokeTest::testManyStrokesRedrawTime`.
- Not verified: pen input, Multibrush, Dynamic Brush, canvas mirror, the
  Select Shapes Tool, the Transform Tool, the GPU engine, upstream Krita.

## 2026-11-18 ingest: autosave freeze with a vector layer

- The user tested the vector brush strokes and Solstice froze while they
  were in another application. `lldb --batch -p <pid>` with
  `thread backtrace all` on the frozen process (then detach) gave the
  cause without killing it: autosave copying the document.
- Cause and fix: [strong image reference during a copy](pitfalls/strong-image-ref-during-copy.md),
  new section. The path is from the 2026-W44 intake and needs only a
  vector layer and a resolution other than 72 ppi; a path shape reproduces
  it in `KisVectorBrushStrokeTest::testDocumentCopyWithVectorLayer`. `main`
  itself was not run to confirm it there.
- Lesson: the earlier tests used 72 ppi images, where the copied layer
  resets nothing. New documents are 300 ppi; the `.kra` test now is too.
- `kis_shape_layer_test` `testMergeDown`/`testScaleAndMergeDown` fail as
  recorded for `main` on 2026-10-27 (alpha 150 against 255).
- After the fix: the copy test passes for both shapes; in a scratch
  instance with `AutoSaveInterval=10` the autosave file appeared and
  painting continued. A first attempt used `document_export_png` as the
  check, which proves nothing: `exportDocumentSync()` does not copy the
  document. The scenario runner also closes every document when a run
  ends, so the wait has to be inside one session.

## 2026-11-18 ingest: vector eraser for brush strokes

- The user asked for CSP-style editable vector lines and a vector eraser,
  pointing at CSP's "Mastering vector layers" article and Blender's Grease
  Pencil. Findings: the recorded stroke already is a path of control points
  with pen values; a prototype cut one and bent one. Grease Pencil's eraser
  (`editors/sculpt_paint/grease_pencil/erase.cc`) inserts points on the
  eraser circle and starts a new curve at each cut; its trim tool finds
  stroke crossings by brute force. Ideas only, no code taken.
- Built the first step: the eraser in the brush tools cuts strokes
  (Touched Part, Whole Line), documented in
  `docs/agent/vector-brush-strokes.md` ("Vector eraser").
- New pitfall: [resizing a copied shape resizes its source](pitfalls/koshape-copy-shares-size.md).
- Lessons: `update_translations.py` lists files with `git ls-files`, so
  strings in new, untracked files are skipped until `git add -N`; the
  catalog entries for `KisBrushStrokeShape.cpp` were missing after the
  first run for that reason. `clang-format --lines` re-sorted include
  blocks again.
- Measured: after a cut on the test stroke, 2 of 731 covered pixels differ
  beside the cut (G-pen); the prototype showed 59 of 1184 (soft round, size
  40) and 125 of 1502 (rough image tip), nearly all after the cut.
- Verified in a scratch instance through test control: a cut across a
  stroke with undo and redo, and Whole Line chosen in the combo box. Not
  verified: pen input.

## 2026-11-18 ingest: vector eraser, Up to Intersection

- Third eraser mode: a touched line is removed as far as the nearest line
  crossing it on each side. Design and limits in
  `docs/agent/vector-brush-strokes.md` ("Vector eraser"); the approach
  follows Grease Pencil's trim tool (brute-force segment crossings), with
  line ends extended by half of both widths so that a line ending at
  another counts.
- Lesson from the tests: a check area for "nothing left here" has to keep
  clear of the other stroke's ink, not only of its path; two failures were
  the test's areas, not the cut.
- Verified: `KisVectorBrushStrokeTest` (20 cases) and the scenario
  `vector-eraser-intersection.json` in a scratch instance. Not verified:
  pen input, T junctions and loops in the application, speed with many
  strokes.

## 2026-11-18 ingest: Edit Brush Strokes Tool, and a race in the image hand-off

- New tool for the paths of brush strokes on a vector layer (Move Points
  with a reach, Change Width, Cut): `docs/agent/vector-brush-strokes.md`
  ("Editing the path").
- A crash in the test suite on busy runs led to a race in this morning's
  fix for the temporary replay image; see the new section of
  [temporary image destroyed outside the GUI thread](pitfalls/temporary-image-destroyed-off-gui-thread.md).
  Found by crashing inside a Qt message handler on the timer warning;
  20 rounds of the 100-stroke test under CPU load were clean afterwards.
- Lessons: the document's undo stack skips steps while the image is busy
  (test flakiness until every step settled the image first); parallel
  instances of one brush test fight over the shared test resources and
  fail to load presets, so load a machine with unrelated work instead;
  `canvas_capture` does not show decorations, so the tool's overlay could
  not be checked by an agent.
- Verified: `KisVectorBrushStrokeTest` (now with path editing cases) and
  the scenario `edit-brush-strokes-tool.json` in a scratch instance. Not
  verified: the overlay's look, pen input, zoomed and rotated views.

## 2026-11-18 ingest: assert dialog at autosave after the vector layer fix

- The user left Solstice idle and got "SAFE ASSERT
  !KisLayerUtils::hasDelayedNodeWithUpdates(newRoot)" (KisDocument.cpp).
  My autosave fix deferred the copied layer's repaint, which left the copy
  with a pending update. Root fix: a copied vector layer keeps its
  resolution and ignores empty updates, so it keeps its picture and needs
  no repaint; see
  [strong image reference during a copy](pitfalls/strong-image-ref-during-copy.md).
- Lessons: `KRITA_NO_ASSERT_MSG=1` in my scratch run hid the assert (now:
  read the log); a scratch launch exits with 0 while the user's Solstice is
  running; the test changed the image resolution after creating the layer,
  which the layer never hears of, so it did not show what a real 300 ppi
  document does.
- Verified after installing: `testDocumentCopyWithVectorLayer` (picture
  kept, nothing pending); autosave in a scratch instance at a 10-second
  interval, once with `KRITA_NO_ASSERT_MSG=1` (no "ASSERT" in three logs)
  and once with assert dialogs enabled (the session kept answering); the
  five brush and vector scenarios.

## 2026-11-18 ingest: color, size and brush of selected lines

- The Edit Brush Strokes Tool selects lines by click and applies the
  current color, brush size or brush preset to them
  (`docs/agent/vector-brush-strokes.md`, "Editing the path").
- Bug found by the new save/load test: a picture whose rectangle starts on
  a half pixel came back one pixel off, because saving rounded the
  difference between two offsets while painting rounds each offset. Both
  are now rounded as `paint()` does, and piece rectangles lie on whole
  pixels. It affected eraser pieces and edited lines saved since this
  morning's builds only (never released).
- The user registered a backlog item in `docs/agent/todo.md`: a CSP
  feature comparison table on the vector layer page, after the vector
  layer work is complete.
- Verified: `KisVectorBrushStrokeTest` and the extended scenario
  `edit-brush-strokes-tool.json`. Not verified: the orange selection
  overlay (captures leave out decorations), pen input.

## 2026-11-18 ingest: transform previews for brush strokes on vector layers

- The Transform Tool's in-place stroke now previews a vector layer's brush
  strokes with scaled pictures and draws them exactly when the transform is
  applied or cancelled (`docs/agent/vector-brush-strokes.md`, "Transform
  previews"). Chosen over an idle-timer refinement because nothing
  approximate can then outlive the stroke: saving and export never see it.
- Finding: with Instant Preview off, `finishAction()` does not apply the
  transform again; the last preview step is the result. The exact repaint
  therefore has to be requested when the stroke finalizes.
- Measured: 15 ms against 107 to 109 ms for 30 short strokes
  (`testTransformPreview`).
- Harness limit: `input_key` Escape does not cancel a transform (same on a
  paint layer), and `query_pixels` refuses while a transform is open; a
  vector layer reports no `exactBounds` in `query_state`.
- Verified after installing: the unit suites; in a scratch instance a
  corner drag with Apply, undo and redo (no assert lines in the logs); the
  vector and brush scenarios and two Transform Tool scenarios with assert
  dialogs enabled. Once in four runs `vector-brush-stroke.json` failed at
  `query_state` with "The image is busy" right after `wait_idle` following
  Add Vector Layer; three reruns passed. Not explained: either a delayed
  job starting after `wait_idle` saw the image idle, or something new.

## 2026-11-18 ingest: simplifying brush strokes on vector layers

- `KisBrushStrokePathEdit::simplified()` and Simplify Lines in the Edit
  Brush Strokes Tool (`docs/agent/vector-brush-strokes.md`, "Editing the
  path"). Curve fitting (Schneider) was chosen over thinning the control
  points (Ramer-Douglas-Peucker): a recorded stroke may already consist of
  long curves, where the control points alone do not describe the path, and
  a second pass over thinned points would drift.
- The pen pressure is part of the fit's error because a CURVE job
  interpolates the pen values linearly between its ends; without it a
  straight line with a pressure bump would lose the bump.
- Test pitfall: `KisBrushStrokePathEdit::nearestPoint()` measures a curve
  as 16 chords, so on a strongly bent curve of about 100 px it is off by
  0.2 px. A test that checks a path deviation below that has to measure
  another way.
- A job that is split into several by the fit must be ordered by its
  place in its own line, not by the original job's index, or all parts of
  one mirrored copy are drawn before the other copy's.
- Verified after installing: `KisVectorBrushStrokeTest` (25 passed) and
  the related suites; `edit-brush-strokes-tool.json` with assert dialogs
  enabled; a scratch run with two tablet strokes at 1 px and 5 px.

## 2026-11-18 ingest: adding and deleting control points of brush strokes

- `insertPoint()`, `nearestControlPoint()` and `deletePoint()` in
  `KisBrushStrokePathEdit`, and the modes Add Point and Delete Point of the
  Edit Brush Strokes Tool (`docs/agent/vector-brush-strokes.md`, "Editing
  the path").
- Deleting fits one curve to the two jobs' path instead of only joining
  their far handles: on a freshly drawn line (short LINE jobs) the handles
  carry no shape, and on a simplified line the fit keeps what one curve
  can.
- `nearestPoint()` returns the POINT job at a line's start for a cursor
  there (it comes first and ties do not replace it); anything that turns a
  hit into a control point has to treat that job as the path's first
  point.
- Harness: `query_state`'s `undo.count` does not drop after `edit_undo`
  (it counts the stack, not the index); compare `undo.lastCommand` or
  pixels to tell whether a click made a step.
- In one of six scratch runs the first Delete Point click after Simplify Lines did nothing (no undo step, same picture) while the identical sequence worked in the other five; not explained. The tool's path is deterministic, and a window appearing over the pointer suppresses a synthetic press (wiki: synthetic canvas input), which the floating message shown by Simplify Lines may have done.

## 2026-11-18 ingest: joining brush strokes on vector layers

- `KisBrushStrokePathEdit::joined()`, `KisBrushStrokeShapeEdit::joinStrokes()`
  and Join Lines in the Edit Brush Strokes Tool
  (`docs/agent/vector-brush-strokes.md`, "Editing the path").
- A reversed or appended line makes the recorded pen time run back; the
  joined stroke's time is rewritten job by job. Nothing was seen to break
  with time running back, but timed spacing compares times, so it is not
  left to chance.
- The connection between two ends takes their pen values. Pen strokes
  taper, so the joint is thin; seen in the scratch run. Left as it is
  (the record stays what was drawn); Change Width fixes it by hand.
- Scenario detail: with a 20 px brush two strokes 20 px apart already
  shade the gap; the join scenario keeps 40 px between them.
- Verified after installing: `KisVectorBrushStrokeTest` and the related
  suites, the four vector scenarios with assert dialogs enabled, and the
  scratch run with tapered tablet strokes.

## 2026-11-18 ingest: comparison with Clip Studio Paint in the vector guide

- The backlog entry from `docs/agent/todo.md` is done: the user guide
  lists the functions of the official "Mastering vector layers" page
  against Solstice (31 rows: 16 yes, 7 partly, 8 no). The rules for keeping it are in
  `docs/agent/vector-brush-strokes.md`.
- Largest gaps it shows: no curve/corner setting or handles on control
  points, no per-point opacity, no redraw-by-tracing tools, no ruler from
  a vector line, and SVG export writes pictures.

## 2026-11-18 ingest: switching control points between corner and curve

- `KisBrushStrokePathEdit::isCorner()`, `switchCorner()` and the corner
  flags of `controlPoints()`, and the mode Switch Corner of the Edit Brush
  Strokes Tool (`docs/agent/vector-brush-strokes.md`, "Editing the path").
  The comparison table's row is now Yes (17 yes, 7 partly, 7 no).
- No flag is stored: a corner is a control point without handles or with
  a turn above 10 degrees. That keeps the record format as it is, and
  makes every inner point of a freshly drawn line a corner, which is why
  the squares show only in the Switch Corner mode.
- A LINE job made a CURVE for a curve point has to come back as a LINE
  when the point is a corner again; a CURVE with its handles on the chord
  is straight but spreads the pen's values differently along it.
- Harness: a read right after `wait_idle` near a scenario's start failed
  with "The image is busy" in 2 of 5 runs of the four vector scenarios in
  one instance (`docs/agent/test-control.md`); suspected idle tasks, not
  checked.
- Verified after installing: `KisVectorBrushStrokeTest` (28) and the
  related suites, the four vector scenarios with assert dialogs enabled
  (each passed in at least four of five runs; the failures were the busy
  reads above), and the scratch run with pictures.

## 2026-11-18 ingest: density of brush strokes at control points

- `KisPaintInformation::densityFactor()`, `KisBrushStrokePathEdit::scaleDensity()`,
  `applyDensity()` in `KisBrushStrokeShape.cpp` and the mode Change Density
  of the Edit Brush Strokes Tool (`docs/agent/vector-brush-strokes.md`,
  "Editing the path"). The comparison table's row is now Yes (18 yes, 7
  partly, 6 no).
- First design, dropped before it was built into the tree: multiply each
  dab's opacity in `KisBrushOp::paintAt()`. With Wash the alpha-darken
  composite caps the ink at the dab's opacity, but a Build-up stroke
  composites every dab with Over, so overlapping dabs add up again:
  ten overlapping dabs at half opacity are nearly opaque. Ink pens are
  Build-up with close spacing, the main use of vector layers. The density
  is therefore applied to the finished picture along the path, which also
  makes it independent of the brush engine.
- Carrying the value in `KisPaintInformation` (mixed like the pressure)
  made cuts, added points, simplifying and joining keep it without
  changes; storing it beside the jobs would have needed code in each.
- The stroke data gets a new version only when a density is used, so a
  document without one stays readable by builds that know version 3.
- Verified with `KisVectorBrushStrokeTest` (30) and the related suites. In the application: the scenario's Change Density step (the four vector scenarios passed three times in a row) and a scratch run with an ink pen, a Wash brush and a looped line (ink at the place 255 to 60 and 65, the crossing stays dark, a drag back and undo restore it).

## 2026-11-18 ingest: width of brush strokes by a fixed amount

- `KisBrushStrokePathEdit::addWidth()`, `widthShare()`,
  `sizeFollowsPressure()` and the mode Add Width of the Edit Brush Strokes
  Tool (`docs/agent/vector-brush-strokes.md`, "Editing the path"). The
  comparison table's row is now Yes (19 yes, 7 partly, 5 no).
- The first version took the width as brush size times pressure. The
  unit test on the layer showed it wrong at once: after the brush grew
  from 12 to 18 px, the places that should have kept 12 px were 7 px
  wide. The Size option's pressure curve of `b) Basic-5 Size` is far from
  straight (0.23 at a pressure of 0.5). A width in pixels needs the
  brush's own curve; the pressure is not a width.
- The curve is read from the preset's settings by key, because the
  option's classes live in `plugins/paintops/libpaintop`, above
  `libs/ui`. The keys are those of `KisKritaSensorPack::read()`; a change
  there has to be followed in `sizeResponse()`.
- `KisPaintOpSettings::setPaintOpSize()` does not keep a double exactly
  (18.0036 came back equal to six digits only): compare sizes with a
  tolerance in tests.
- The "image is busy" read right after `wait_idle` showed up again in a
  scratch run (this branch does not have the fix of pull request 105);
  the scratch script retries its reads.
- Verified with `KisVectorBrushStrokeTest` (31) and the related suites,
  the scenario (three runs in a row) and a scratch run with measured
  widths (+10 px: 11.8 to 22.0, 13.3 to 23.1, 9.4 to 19.2).

## 2026-11-18 ingest: Free Transform of selected brush strokes

- `KisBrushStrokePathEdit::mapped()` and `canMapPoints()`, and the mode
  Free Transform of the Edit Brush Strokes Tool: a frame around the
  selected lines with corner and side handles
  (`docs/agent/vector-brush-strokes.md`, "Editing the path"). The
  comparison table's row is now Yes (20 yes, 7 partly, 4 no).
- Why not the Transform Tool: it transforms a vector layer through the
  layer's transformation, Free Transform only, in a stroke of its own
  with previews; limiting it to selected shapes would reach into
  `tool_transform2` and its in-place stroke. Why not shape
  transformations: a stroke shape is drawn again with its brush and
  cannot hold a projective transformation. Mapping the control points
  needs neither.
- The strokes are drawn again only at the release; during the drag the
  paths are shown through the frame's transformation. Redrawing every
  selected stroke on each move event was the alternative and would have
  needed one edit object per shape and a combined undo command.
- A scenario step failed in a way that looked like a bug of the feature:
  a vertical drag moved the line 169 px to the left. The canvas of the
  test instance is 228 px wide, the drag was outside it, and the
  autoscroll moved the view under the remaining synthesized points
  (`docs/agent/test-control.md`, "A drag outside the canvas scrolls the
  view"). Found by writing the event positions and
  `KisCanvas2::documentOffset()` to a file from the tool; `qWarning()`
  does not reach a log the harness can read.
- The unit test's line vanished partly after a move by 40 px: the test
  document is 100 px high and a stroke's picture is clipped to the image.
- Verified with `KisVectorBrushStrokeTest` (32) and the related suites,
  the scenario (three runs in a row) and a scratch run (three steps, the
  unselected line unchanged, a folded frame refused, undo restores).

## 2026-11-18 ingest: background color of selected brush strokes

- `KisBrushStrokePathEdit::withBackgroundColor()` and the button Apply
  Background Color of the Edit Brush Strokes Tool. The comparison table's
  "Change sub color" row is now Yes (21 yes, 7 partly, 3 no).
- The test first measured the red channel and saw no change: a mix of
  black with white and a mix of black with red have the same red. Measure
  the channel the new color lacks.
- The harness has no tool for the background color; the scenario swaps
  the colors with the action `toggle_fg_bg` around the click.
- Free Transform now takes the frame's target from the release position
  instead of the last move. The scenario's second frame drag made no
  undo step in one run before that change and in one run after it; the
  cause was not found. With the tool writing each press and release to a
  file, 41 more runs (8 of the block alone, 15 of the scenario, 14 of the
  four vector scenarios, plus the earlier ones) showed the frame, the
  handle and the selection as expected every time. The other failures in
  those runs were the known busy read (twice) and once the eraser
  scenario's stroke making no "Erase Brush Strokes" step, so single
  synthesized drags do get lost on this computer now and then.
- Verified with `KisVectorBrushStrokeTest` (33) and the scenarios.

## 2026-11-19 ingest: redrawing a part of a brush stroke

- `KisBrushStrokePathEdit::redrawn()` and the mode Redraw of the Edit
  Brush Strokes Tool (`docs/agent/vector-brush-strokes.md`, "Editing the
  path"). The comparison table's "Redraw vector line" row is now Yes (22
  yes, 7 partly, 2 no: redrawing the width by tracing, rulers from
  vectors).
- The pen's values of the new part come from the old part at the same
  share of its length, through `KisPaintInformation::mix()`. That keeps
  the width's course and the time without inventing values from the
  mouse or pen that draws the correction.
- The part is described by distances along the line, not by job indices:
  inserting points first would shift the indices of the second place, and
  both places can lie in one job.
- A test expected a path drawn 3 px beside the line to keep that offset
  in the middle. It does not: both ends are 3 px off, and the blend of
  two equal shifts is that shift everywhere. The header's sentence was
  wrong the same way and was corrected.
- Verified with `KisVectorBrushStrokeTest` (34), the scenario and a
  scratch run with three kinds of redraw.

## 2026-11-19 ingest: redrawing the width of a brush stroke by tracing

- `KisBrushStrokePathEdit::redrawnWidth()` and the mode Redraw Width of
  the Edit Brush Strokes Tool (`docs/agent/vector-brush-strokes.md`,
  "Editing the path"). The comparison table's "Redraw vector line width"
  row is now Yes (23 yes, 7 partly, 1 no: rulers from vectors).
- The width of the trace is what the current brush would paint: its size
  times the share its Size option gives the trace's pressure
  (`widthShare()` for a preset). A mouse traces at full pressure.
- The share-to-pressure step of Add Width became `withShares()`, used by
  both; Add Width's test covers the change.
- Control points are added where the width is to change, because a width
  lives at a control point and a simplified line has few. The distances
  along the line are kept from before the division: a curve's length is
  measured by sampling, so the divided line's distances differ in the
  last digits, enough to put a boundary point on the wrong side.
- A test helper that checked every job's end point failed on the POINT
  job, whose `pi2` is unset (0, 0). The function was right.
- Verified with `KisVectorBrushStrokeTest` (35), the scenario and a
  scratch run with a mouse trace, a pen trace of rising pressure and a
  trace that leaves the line.

## 2026-11-19 ingest: assistants along brush strokes

- `KisBrushStrokePathEdit::pathPieces()` and the button Create
  Assistants of the Edit Brush Strokes Tool
  (`docs/agent/vector-brush-strokes.md`, "Editing the path"). The
  comparison table's "Ruler from vector, Selection from ruler" row is now
  Partly (23 yes, 8 partly, 0 no): no selection from a line.
- Solstice's rulers are painting assistants. A line becomes a chain of
  Spline and Ruler assistants; a brush follows the chain only with "Snap
  to Single Line" off.
- For the path alone, simplify a copy with one pressure: the pressure
  counts as width in `simplified()` and costs pieces (10 jobs against 9
  on the test's wave).
- A fitted curve of a straight path is a CURVE job with its handles on
  the chord; `isOnChord()` tells it from a curve.
- Assistants are in document coordinates (`KisImage::pixelToDocument()`),
  a spline's handles are start, end, control 1, control 2.
- The Freehand Brush's assistant check boxes had no object names; they
  have now, for test control.
- Four scenario runs in a row failed at unrelated steps and the next four
  passed, same build, same canvas size. Not explained.

## 2026-11-20 ingest: a selection from brush strokes

- `KisBrushStrokePathEdit::closedPath()` and the button Select Inside of
  the Edit Brush Strokes Tool (`docs/agent/vector-brush-strokes.md`,
  "Editing the path"). The comparison row "Ruler from vector, Selection
  from ruler" stays Partly: the selection comes from the lines, and a
  line gives several assistants, not one ruler.
- A pixel selection from a tool outside the selection tools:
  `KisPainter::paintPainterPath()` into a `KisPixelSelection` with
  `KisDefaultBounds`, then `KisSelectionToolHelper::
  selectPixelSelection()`, which makes the undo step.
- `query_state` reports `selection.active`, its bounds and pixel count:
  enough to check a selection without a picture.

## 2026-11-18 fix: test control reads after wait_idle

- Cause of "The image is busy; call wait_idle first" right after
  `wait_idle`: `KisIdleTasksManager` starts its strokes 50 to 300 ms after
  the image fell idle, after `wait_idle` returned. Confirmed with lldb
  (backtraces of `KisImage::startStroke()` around the failed reads).
- `query_state`, `query_pixels` and `query_layers` now retry the barrier
  lock for up to one second (`TestControlSupport::lockImageForRead()`) and
  report `lockWaitMs`; `wait_idle` is unchanged. Before: 4 of 60 driver
  rounds and 4 of 40 scenario runs failed; after: 0 of 140 and 0 of 40.
- New pitfall page [An idle image turns busy by itself](pitfalls/idle-image-turns-busy.md);
  counts and the `--all` comparison are in `docs/agent/test-control.md`
  ("Busy reads after wait_idle").
- lldb from llvm-mingw 20251118 works on the development build with
  `-p <pid> -o "breakpoint set -n <symbol> -G true -C \"bt 14\"" -o continue`
  and stdin from the null device; `--batch -s <file>` ran none of the
  commands. Take the process ID from the launcher, never by image name: a
  syntax test attached to an unrelated `python.exe`, and lldb crashed on
  its PDB symbols while attached.
- Not verified: Linux, the GPU engine, and `ctest` (the plugin was built
  out of tree because `_build` compiles another checkout).

## 2026-11-20 ingest: the shape of an edited canvas-mirror line

- Found by the user's manual test: after Move Points on a line drawn with
  the canvas mirror, the mirrored side was cut off at a straight edge.
  `KisBrushStrokeShape::createPiece()` made the new shape's rectangle from
  the jobs alone; the mirror's copies are painted without jobs. It now
  adds the jobs' mirror images (`docs/agent/vector-brush-strokes.md`,
  the eraser's paragraph on canvas mirror flags). The eraser's pieces had
  the same rectangle.
- A rectangle taken from a stroke's jobs misses what the canvas mirror
  paints. Anything that bounds a stroke has to mirror the points too, as
  `applyDensity()` and the layer transform do.
- No unit test had a canvas-mirror stroke go through
  `KisBrushStrokeShapeEdit`; `testShapeEdit` has one now.

## 2026-11-20 ingest: a resize changed the size of painting copies

- Found by the user's manual test: after shrinking an enlarged brush
  stroke with the Select Shapes Tool, pieces of its ink stayed outside
  the shape. `KoShape::setSize()` wrote through the data shared with the
  shallow copies a vector layer paints in its worker thread; it detaches
  now (`docs/agent/vector-brush-strokes.md`, "Resizing and the painting
  copies").
- `KoShape`'s size is `mutable` in its shared data and `setSizeImpl()` is
  const: any holder of a copy sees a later size. The transformation and
  everything else detach as usual.
- The cause was found by reading, not reproduced: the unit test shows the
  shared size, not the race. Whether the leftovers are gone is for the
  manual check.

## 2026-11-20 ingest: the vector eraser with the Multibrush

- The user asked whether it was intended that the Multibrush in eraser
  mode cut one copy only. It was not designed: the vector eraser lives in
  `KisToolFreehand` and used the pen's place alone. It now erases through
  `vectorEraserTransformations()`, which `KisToolMultihand` overrides
  (`docs/agent/vector-brush-strokes.md`, "The Multibrush's eraser").
- Scenario `vector-eraser-multibrush.json` passes on the fixed build; it
  was not run on a build without the change.
- A scratch launch of the installed `solstice.exe` from a plain shell
  exits with 0xC0000135: the toolchain's `bin` has to be on `PATH`
  (`run_scenarios.py --launch` inherits the environment).

## 2026-11-20 manual check of the three fixes

- The user checked all three in the application and found them working:
  the edited canvas-mirror line keeps its copy, no ink is left after
  shrinking a stroke with the Select Shapes Tool, and the Multibrush's
  eraser cuts every copy. The resize fix is confirmed by this check
  only; the race itself was never reproduced in a test.

## 2026-11-20 ingest: a message when the background color does not show

- The user found Apply Background Color without effect: their brush does
  not use the background color, which is as designed. The button now
  tells (`docs/agent/vector-brush-strokes.md`, known gaps, "Apply
  Background Color").
- Whether a brush uses a color is asked by drawing: two pictures with
  different colors, compared. Option names differ by engine; the picture
  does not.
- The Mix option gives the foreground color alone at full pressure, so a
  line drawn with the mouse shows no background color even with Mix on.

## 2026-11-20 ingest: assistants from vector shapes

- Create Assistants of the Edit Brush Strokes Tool takes selected vector
  path shapes too (`docs/agent/vector-brush-strokes.md`, known gaps,
  "Create Assistants for vector shapes"): a whole ellipse is one Ellipse
  assistant, other outlines Ruler and Spline assistants.
- Vector shapes are in document coordinates, like assistants; brush
  stroke records are in pixels and go through `pixelToDocument()`.
- An Ellipse assistant's handles are the two ends of one axis and a
  point on the ellipse. Under a sheared transformation the mapped axes of
  a shape are not the ellipse's axes: `ellipseAxes()` finds them.
- `EllipseShape` lives in a plugin; from outside it is told by
  `KoPathShape::pathShapeId()`.
- Scenario `vector-shape-assistants.json` passed on the first run:
  drawing with the Ellipse Tool, selecting with `InteractionTool` by a
  click on the outline, and the selection kept across the tool change
  all work through test control.

## 2026-11-20 manual check before the merge

- The user checked the Apply Background Color message and Create
  Assistants for vector shapes in the application, with the three fixes
  above, and found all working.

## 2026-11-20 ingest: Vector Brush Strokes as a second headline feature

- User decision (2026-11-20): brush strokes on vector layers are presented
  at the same rank as the GPU engine, in the README and on the website.
  Public name: **Vector Brush Strokes**; the guide keeps its file name
  `docs/vector-brush-strokes.md`.
- README: tagline, link row, the cover animation under the main window,
  a column of the three-column summary, the first row of New Features,
  and a "Vector brush strokes" section before "GPU engine". The Brush
  Stroke Layer is no longer described as "like a vector layer".
- Animations are in `docs/images/vector_brush_strokes/` (the user's
  recordings): `cover.gif` for the main page, `1_basic.gif` at the head
  of the feature page, 2 to 7 in the guide's sections.
- The README says the feature is not in a release yet. Remove that note
  with the first release after 1.1.1; the website pages follow that
  release (AGENTS.md, "Releases and the website").

## 2026-11-20 ingest: Solstice 1.2.0 released

- Regular GitHub Release `v1.2.0` at `f4041d71cfc1` (run 44678851678);
  record: [1.2.0 release verification](history/release-1.2.0.md).
- The website shows Vector Brush Strokes beside the GPU engine: a section
  on the top page and `/vector-brush-strokes/` in both languages
  (tidalboxstudio-web #44 to #46).
- Animations for a README go in compressed: the user's eight recordings
  were 41 MB, 14 MB after `palettegen`/`paletteuse` with 64 colors, 8 fps
  and 640 px (the cover kept its size and 10 fps). The originals are
  outside the repository, in the development folder.
- The cover animation was replaced after the build commit, so the tag
  holds the older one; the README and the release notes show the file on
  `main`.
- The guide's comparison section now says the functions were checked by
  hand with a pen tablet (PR #110).

## 2026-11-21 ingest: Docker Tray design and phase 1

- The user approved a Docker Tray: a right-click popup with several dockers,
  hidden ones included, in columns with individual sizes
  ([plan](history/docker-tray-development.md)).
- Phase 1 added `KisDockerBorrowRegistry`; the toolbar docker box and the
  Quick Adjust Tool Options pad now borrow through it. Before, the docker
  box could have borrowed the pad's placeholder label.
- New concept page: [showing a docker's content elsewhere](concepts/docker-content-borrowing.md),
  with the per-docker audit of dependencies on the `QDockWidget` itself.

## 2026-11-21 ingest: Docker Tray phase 2

- `KisDockerTray` opens at the cursor from the `show_docker_tray` action or
  a right-click with any `KisToolPaint` tool, borrows every docker of the
  `kritarc` layout and returns them on close ([plan](history/docker-tray-development.md#phase-2-results-2026-11-21)).
- `KisInputManager::deregisterPopupWidget()` calls `dismiss()` and then
  reads its popup pointer again: a popup must not emit `finished()` from
  `dismiss()`, or the re-entrant deregistration nulls the pointer and the
  `KIS_ASSERT` fires. The tray splits `dismiss()` (hide only) from
  `closeTray()` (hide and `finished()`).
- Overriding a virtual that a base class defines inline
  (`KoToolBase::popupWidget()`) in `KisToolPaint` changes what the tool
  plugins' own vtables point to: they must be rebuilt and installed, not
  only `kritaui`.

## 2026-11-21 ingest: Docker Tray phase 3

- The tray's configure button opens `KisDlgDockerTray`: available dockers,
  columns with their dockers, move, add/remove columns, numeric sizes
  ([plan](history/docker-tray-development.md#phase-3-results-2026-11-21)).
- A tray with no existing docker now opens with a hint: a popup that only
  ever shows configured content needs another way to reach its settings.
- On a Japanese Windows console, Python scripts that print `krita.po`
  entries stop with `UnicodeEncodeError` (cp932); run them with
  `PYTHONUTF8=1` and write to a file.

## 2026-11-21 ingest: Docker Tray phase 4

- Layers thumbnails, the Quick Adjust sync timer and Rest Note's font
  scaling now follow their content widget's Show/Hide/Resize events instead
  of the dock's, so they work on the tray while the docker is hidden
  ([plan](history/docker-tray-development.md#phase-4-results-2026-11-21),
  [concept](concepts/docker-content-borrowing.md)).
- A `.bat` file written from bash with `printf` turned `\r` in a Windows
  path (`...\scratchpad\r_Test.txt`) into a carriage return, and the
  test runs wrote nothing: write batch files from Python with raw strings.

## 2026-11-21 ingest: HueSVC popup and false Leave under a pen

- The Quick Access HueSVC popup closed as soon as its shortcut opened it
  while a pen hovered (Windows, Qt 6.8); with a mouse it stayed open. A
  Leave event is no longer trusted: `QuickColorPopup` checks the pointer
  (recent tablet position, else `QCursor::pos()`) and polls every 100 ms
  until it is outside. New page:
  [A hovering pen sends false Leave events](pitfalls/pen-hover-false-leave.md);
  lifecycle rule in `docs/agent/quick-access.md`.
- `QuickColorPopup` moved to its own header so the interaction test can
  drive it with a replaced cursor source instead of moving the real cursor.

## 2026-11-21 ingest: Docker Tray phase 5

- Docker sizes on the tray are dragged with grips between cells and saved
  on release ([plan](history/docker-tray-development.md#phase-5-results-2026-11-21)).
- A window with `QLayout::SetFixedSize` lags behind content that is nested
  in more widget levels: each child widget's layout updates in its own
  posted `LayoutRequest`. Activate the layouts innermost first when the
  size must be right at once (the tray did not grow in a test until then).
- Clamp an interactive size to the same floor the stored value is clamped
  to, or the shown and saved sizes differ (a 48 px cell was saved as 50).
- Bash on this machine failed with "unexpected EOF while looking for
  matching quote" on long Python heredocs that contain quotes; writing the
  script to a file and running it works.

## 2026-11-21 ingest: Docker Tray phase 6 (documentation)

- The Docker Tray has a user guide ([docker-tray.md](../../docker-tray.md))
  and a maintained reference ([docker-tray.md](../docker-tray.md)); the plan
  and phase record moved to
  [history/docker-tray-development.md](history/docker-tray-development.md),
  with a pointer at the old path.
- README's "Popup Palette removed" entry now says what right-click does:
  open the Docker Tray.

## 2026-11-21 ingest: preparing Solstice 1.2.1

- The user asked for the Docker Tray to be released as 1.2.1 and added a
  recording, `docs/images/docker_tray.gif` (800 × 585, 12 s, 1.7 MB), shown
  in the user guide and under the Docker Tray entry of README's "Other Major
  Changes". README marks 1.2.1 as in development until the release exists.

## 2026-11-21 ingest: Solstice 1.2.1 released

- Regular GitHub Release `v1.2.1` at `948ac276816b` (run 44880267082);
  record: [1.2.1 release verification](history/release-1.2.1.md).
- The first attempt of the release build failed while packaging:
  `add-shellex.py` downloads the Krita shell extension from files.kde.org,
  which redirects to a mirror chosen per request, and the runner rejected
  that mirror's certificate chain. The download is pinned by SHA-256, so
  re-running the failed job was safe, and it passed. If it recurs, give
  the script fallback mirrors rather than weakening the certificate check.
- The website shows the Docker Tray in "Other major changes" with a
  640 px copy of the recording (tidalboxstudio-web #47, #48).

## 2026-11-27 ingest: upstream intake 2026-W48 (items 01 to 03)

- Adopted U-2026W48-01 (remote messages queued during startup), 02 (32-bit
  float copy blending clamp) and 03 (news language codes); rows in the
  [ledger](../upstream-intake.md#ledger). Items 04 and 05 and the held
  items were reviewed, not adopted.
- A clean apply can still carry a defect of its own. U-2026W48-02 applied
  cleanly, but replacing `unitValue` by `max` also changed the value written
  for a NaN, so fully transparent RGBA F32 pixels would have received
  FLT_MAX colours. Read what every changed constant is used for, not only
  the line the commit message is about. Solstice writes zero there.
  `TestCompositeOpInversion::testCopyF32KeepsHdrAndClearsTransparent` fails
  on the upstream-only code with 3.40282e+38 and covers both halves. (In a
  `KoCompositeOp::ParameterInfo`, a source stride of 0 repeats the first
  source pixel; a test row needs a real stride.)
- A renamed identifier that is persisted needs a migration even when
  upstream ships none: U-2026W48-03 renamed the news language codes and
  left saved `FetchNewsLanguages` lists pointing at the old ones.
- Before U-2026W48-05 (Luminosity/Shine (SAI) alpha) can be adopted, the GPU
  shader must change with it: `OpLuminositySai` in
  `libs/gpu/shaders/composite_blend.glsl` implements the old CPU formula,
  and the GPU parity tests compare against the CPU. The new formula does
  not overflow for 8-bit channels (checked exhaustively).
- The recorder half of U-2026W46-01 (`08aca5ef2d`) emits
  `<font color=''>` while paused; give it the normal text colour when it is
  adopted.

## 2026-11-29 restructuring: local docs hub renders the documentation

- The user set up a docs hub (Hugo + OINK) on the LAN that renders the
  documentation of several projects, Solstice included. It is the "future
  site" that `AGENTS.md` anticipated: a generated copy, refreshed by the
  user, never a second editable source. The rules are in `AGENTS.md`,
  Documentation organization.
- The hub's import needs a few things from the sources: one `# Heading` at
  the top of each file, relative `.md` links between documents, and no
  `README.md` beside an `index.md` in one folder. A `type` key in
  frontmatter is kept but renamed to `doc_type` on the hub, because Hugo
  uses `type` to pick the page layout.
- Not done: the existing documents were not edited to fit; they imported
  with no broken link between documents.

## 2026-12-01 ingest: Clipping Mask skips hidden layers

- User request: a clipped layer above a hidden layer or group vanished,
  because the hidden layer was its base. Hidden layers now take no part
  in clipping; the rule, the leaf tree shape and the tests are in
  [clipping-mask-plan.md](../clipping-mask-plan.md#phase-5-hidden-layers-take-no-part-2026-12-01).
- Every node needs exactly one place in the projection leaf tree. A node
  that a structure skips cannot simply be left out: the hidden layers
  inside a run became children of the clip stack, where they are not
  composited. A hidden pass-through group cannot move there (its children
  are leaves of its parent), so it still ends a run.
- A structure that depends on a property needs that property in the
  refresh rect of `KisNodePropertyListCommand`: visibility now adds
  `KisLayer::clipRunBounds()`, like clipping and inherit alpha. A clip
  stack device that went out of use keeps its last pixels, so the rect
  also covers its extent.
- In this Git Bash tool a quoted heredoc that contains an apostrophe
  fails with "unexpected EOF"; write scripts with the file tools instead.
- A merge walker never descends into the lower siblings of its start node:
  it composites them from their projections. `setDirty()` on a node that
  has just left or split a clip stack (or any structure the leaf tree builds)
  leaves that structure stale; dirty a node inside the surviving stack when
  the updated node sits outside it (`KisClipStackRefresh_p.h`). This applies
  not only to `KisNodePropertyListCommand`, but also to layer add, remove,
  batch modification, cross-parent move (`KisImageLayerMoveCommand`,
  `KisNodeJugglerCompressed`), and empty-layer creation
  (`KisLayerManager::addLayerCommon()` otherwise passes `updateImage = false`
  even when the new empty layer steals or splits a clip run above it); and
  same-parent moves (`KisRefreshSubtreeWalker` in `NoFilthyMode`) must still
  descend into `KisClipStackLayer` children. A test that compares only with a
  full refresh after `setVisible()` does not see this: go through the
  commands (both redo and undo) and compare the incremental result
  (`testChangeOfLeavingLayerRefreshesStack`,
  `testStructureCommandsRefreshClipStack`,
  `testEmptyLayerInsertedIntoClipRun`).

## 2026-12-01 ingest: Solstice 1.2.2 released

- Regular GitHub Release `v1.2.2` at `4ad00d2c3aab` (run 46577223132, first
  attempt passed); record:
  [1.2.2 release verification](history/release-1.2.2.md).
- A fix release changes only the version and release link on the website
  (tidalboxstudio-web #49, #50).

## 2026-12-08 ingest: upstream intake 2026-W50 (items 01 and 18)

- Adopted U-2026W50-01 (refcycle in `KisOverlayPaintDeviceWrapper`) and
  18 (vector layer save crash, BUG 527561); rows in the
  [ledger](../upstream-intake.md#ledger). The other items were reviewed,
  not decided.
- "Same problem in Solstice" in a report can miss a Solstice fix made
  another way. U-2026W50-18 fixes the crash that Solstice had already fixed
  on 2026-11-18 ([pitfall](pitfalls/strong-image-ref-during-copy.md)):
  upstream stops the reset in the layer's initialization, Solstice stopped
  the copy from seeing a change. Search the wiki and feature documents for
  the functions an item touches before rating its urgency; keep both fixes
  when they cover different paths.
- A member that becomes a weak reference (U-2026W50-01) is safe only when
  every caller owns the object elsewhere. Check that no caller hands over
  the only reference: interstroke data is not copied with a device, so the
  color smudge data never outlives its device while it is in use.
- Read the preprocessor guards of an item: U-2026W50-05 is inside
  `#if defined Q_OS_LINUX`, so it changes nothing on Windows.
- A blend fix in `KoCompositeOpGeneric.h` reaches every separable mode, and
  the GPU shaders copy the CPU's half rules (`fuzzyZeroT()` in
  `libs/gpu/shaders/composite_blend.glsl` uses 0.002): U-2026W50-19 needs
  the shaders and the GPU parity tests changed with it, as U-2026W48-05
  did.
- Checked in the application by the user on 2026-12-09: color smudge
  with a lightness map tip, saving and autosave of a 300 ppi document with
  a vector layer, and merging two vector layers at 300 ppi.

## 2026-12-10 ingest: Transform overlay update race and paste null-projection crash fixes

- Investigated two Windows crash logs/dumps from 2026-12-10 (`solstice.exe.38236.dmp`
  at 23:17:05 and `solstice.exe.2724.dmp` at 22:02:25) and fixed both on
  `fix/transform-update-race-and-paste-null-projection`.
- Added [pitfalls/concurrent-batch-node-update.md](pitfalls/concurrent-batch-node-update.md):
  `TransformStrokeStrategy`'s concurrent `TransformData` jobs wrote
  `m_updateData` without a mutex, causing a delayed undo crash in
  `KisUpdateCommandEx::partB()`. Fixed with `TransformStrokeStrategy::addUpdate()`
  locking `m_updateDataMutex` and covered by
  `KisAnimatedTransformParametersTest::testOverlayTransformManyLayersUndo`.
- Added [pitfalls/node-projection-can-be-null.md](pitfalls/node-projection-can-be-null.md):
  `KisMimeData::insertMimeLayers()`, `clipFromKritaLayersImpl()`, and
  `loadNonNativeNodes()` dereferenced `node->projection()` without checking
  for null (crashing when pasting a `KisTransformMask`), and empty
  `clipVisualBounds` shifted pasted nodes by `image->bounds().center()`.
  Fixed and covered by `KisClipboardTest::testInsertMimeLayersWithNullProjection`.

## 2026-12-11 ingest: Solstice 1.2.3 released

- Regular GitHub Release `v1.2.3` at `4f018394eec2` (run 48692072415, first
  attempt passed); record:
  [1.2.3 release verification](history/release-1.2.3.md).
- Contents: the 2026-W50 intake (PR #120) and the 2026-12-10 crash fixes
  (PR #121), both recorded above; the website change was again only the
  version and release link (tidalboxstudio-web #69, #70).

## 2026-12-11 ingest: Transform Tool start lag and Recent Images gaps

- Investigated a long pause when the Transform Tool starts (user report,
  GPU engine on, Instant Preview off). With the default preview mode
  "Accurate with Instant Preview" (`forceLodMode`) the in-place stroke uses
  level of detail 1 or more when the content is wider than 2000 px or the
  zoom is below 50 %, and its last init job rebuilds the LoD planes of every
  layer of the image, reading every GPU-resident tile back. Fixed in
  `InplaceTransformStrokeStrategy::calculatePreferredLevelOfDetail()`: no
  forced level while Instant Preview is off and the image composites on the
  GPU. Added [benchmarks/transform-start.md](benchmarks/transform-start.md)
  and `KisTransformStartBenchmark`.
- Fixed the wide gaps between Recent Images cells on the welcome page
  (`RecentItemDelegate` with a fixed width); added
  [pitfalls/uniform-item-sizes-last-item.md](pitfalls/uniform-item-sizes-last-item.md).

## 2026-12-11 ingest: Solstice 1.2.4 released

- Regular GitHub Release `v1.2.4` at `f98c4ba21d10` (run 48725844240,
  second attempt: the first could not download the Krita Shell Extension
  from files.kde.org while packaging); record:
  [1.2.4 release verification](history/release-1.2.4.md).
- Contents: the Transform Tool start and Recent Images fixes (PR #124),
  recorded above; the website change was again only the version and
  release link (tidalboxstudio-web #71, #72).

## 2026-12-12 ingest: deleted layers stayed on the canvas

- Deleting every layer of a group that keeps a Transparency Mask left the
  canvas and the group's thumbnail unchanged (user report).
  `KisGroupLayer::originalImpl()` cleared the group's original only when
  `childCount()` was 0, and masks count; it now checks for child layers.
  Added `testRemoveLastLayerKeepingMask` and
  [pitfalls/group-with-only-masks.md](pitfalls/group-with-only-masks.md).

## 2026-12-14 ingest: upstream intake 2026-W51 (items 01 and 02)

- Adopted U-2026W51-01 (null tool proxy after a canvas closes, BUG 528462)
  and 02 (interaction strategy cleared before its command, BUG 528799);
  rows in the [ledger](../upstream-intake.md#ledger). The other items were
  reviewed, not decided.
- A krita/6.0 backport without a `cherry picked from` line is not matched to
  its master commit by the collector: U-2026W51-02 is the same patch as the
  undecided U-2026W50-04 and came back as a new item. The ledger records the
  master commit as adopted with the backport, so it is not reported again.
- Checked in the application by the user on 2026-12-14: a tool shortcut
  after closing a canvas, and moving and resizing a vector shape with undo.

## 2026-12-14 ingest — brush batches, transform state and layer stacks

- A later queued dab source can hide a shared device across a batch cut.
  The retained source after queue cleanup determines which copies need
  isolation before mirroring. For small GPU batches, concurrent generation
  jobs can sit ahead of the next freehand input.
- The [layer stack measurements](benchmarks/layer-stack-bookkeeping.md)
  separate update aggregation from the cold and warm costs of row lookup.
- Resampling settings affect transform equality. Perspective edges include
  transparent neighbours. Mask cancellation must restore the settled image
  and history even when several requests coalesce into one regeneration.
  See [editing and update boundaries](../gpu-engine.md#editing-and-update-boundaries).

## 2026-12-14 ingest — document close diagnostics

- [Weak image probes](pitfalls/image-close-probe.md) need a live owner at
  construction. Sharing the probe lets callbacks check for delayed release
  without extending image lifetime. A controlled close traced two different
  holders back to their acquisition lines and distinguished their lifetimes.

## 2026-12-14 ingest — selection border movement

- [A drag that ends short](pitfalls/synthetic-canvas-input.md#a-result-one-step-short-has-more-than-one-cause)
  can lose its last offset in the stroke even when the input manager
  delivers every move. Check the final mask and its undo history together.

## 2026-12-14 ingest: Solstice 1.2.5 released

- Regular GitHub Release `v1.2.5` at `7d85188d8447` (run 49239814508);
  record: [1.2.5 release verification](history/release-1.2.5.md).
- Contents: PRs #127, #129, #130, #131 and #132, recorded above; the
  website change was again only the version and release link
  (tidalboxstudio-web #73, #74).

## 2026-12-17 ingest — retained layer drags

- Two acquisition stacks led from the layer model to live drag MIME
  data. Holding both payloads across document destruction reproduced
  the close assertion. See [image lifetime probes](pitfalls/image-close-probe.md)
  and [layer drag cleanup](../document-close-diagnostics.md#layer-drags-that-outlive-the-document).

## 2026-12-21 ingest — group thumbnail bounds

- A slow first preview changed the next group crop to the tile extent.
  [GPU readback measurements](benchmarks/exact-bounds-scan.md#group-thumbnails)
  cover the fix and the cost of individual submissions. The
  [idle task](../gpu-engine.md#group-thumbnails-in-layers) keeps groups
  precise and leaves provisional previews available during open strokes.

## 2026-12-28 ingest — PSD guide padding

- [W53-01](../upstream-intake.md#ledger) restored the ICC resource boundary
  after odd guide counts. [Selective intake](decisions/upstream-selective-intake.md)
  records why checking the declared byte count matters even when a file
  reopens. The four PSD test suites passed. The two JPEG-compressed TIFF
  comparisons in [known failures](pitfalls/build-format-test.md) failed at
  the same pixels with the original and updated headers.

## 2026-12-30 ingest — duplicated group visibility

- [Local and inherited visibility](concepts/layer-visibility.md) records
  how to distinguish two identical groups and verify their hidden children.
  [Layer Comps](../layer-comps.md) covers duplicate insertion, overwrite
  selection checks and the Windows docker run.
