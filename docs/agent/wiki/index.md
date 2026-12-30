---
type: index
updated: 2026-12-30
---

# Agent wiki

A persistent knowledge base maintained by coding agents, following the LLM
wiki pattern (sources -> wiki pages -> schema). It holds what the feature
documents do not: cross-cutting technical knowledge, the reasons behind
decisions, pitfalls found while working, benchmarks and archived phase
records.

Read this index before starting work; open the pages whose one-line summary
matches the task.

Document ownership and lifecycle are defined in
[Documentation maintenance](../documentation.md); the
[agent guide](../README.md) identifies maintained references, plans and archived records.

## Conventions (schema)

- **Single source of truth.** Feature behavior, invariants, build/test
  commands and manual checks live in the feature documents under
  `docs/agent/` (index in `AGENTS.md`). Wiki pages link to them instead of
  copying them. A wiki page may summarize, but the feature document wins in
  a conflict; fix the wiki page.
- **Page types and folders:**
  - `concepts/`: technical knowledge that spans features (how Krita/Qt
    behave, techniques);
  - `decisions/`: one decision per page, with the reason and date;
  - `pitfalls/`: things that went wrong and how to avoid them;
  - `benchmarks/`: measured numbers with date, hardware, workload and source;
  - `history/`: archived phase logs, superseded designs and expired handoffs,
    with bodies preserved. Add provenance/archival notices and repair relative
    links when relocating them; append new phase results only to the newest
    phase page, not to frozen snapshots;
  - `queries/`: saved answers to questions that are likely to come up again.
- **Frontmatter** on every page: `type`, `updated` (YYYY-MM-DD), `sources`
  (commits, `path:line` or symbols, documents, external URLs) and `related`
  (paths to other wiki pages, relative to the containing page). Quote source
  strings containing `: ` so YAML does not interpret them as mappings.
  History pages carry `status` instead of `updated`,
  and no `related`. All history pages are listed here; the GPU phase section
  index also lives in `docs/agent/gpu-engine.md`.
- **Names:** lowercase-hyphenated file names; one topic per page; update a
  page instead of adding a near-duplicate.
- **Evidence:** name the symbol or file a claim depends on, so a lint pass can
  check it still exists. Mark unverified statements as such.
- **Language:** English, like the other agent documents.

## Workflows

- **Ingest** (after each committed task): add or update the pages the work
  taught something about: a new concept, a decision with its reason, a
  pitfall, a benchmark. Append an entry to [log.md](log.md). Phase records
  of the GPU engine go to the newest `history/gpu-phases-*.md` page.
- **Query** (before a task): read this index, then the relevant pages and
  the feature documents they link to. Save a reusable answer in `queries/`.
- **Lint** (periodically, or when asked): check that referenced files and
  symbols still exist, benchmarks are not stale, pages do not contradict
  `AGENTS.md` or the feature documents, and every page is listed here. Log
  the pass. Run the [automated navigation/schema checks](../documentation.md#automated-checks)
  locally; the same checks run on PRs. Source accuracy and dated evidence
  still need review.

## Pages

### Concepts

- [Local and inherited layer visibility](concepts/layer-visibility.md)
  explains why turning off a group can preserve the eyes of its children
  and how to check this across a duplicate and a document reload.

- [Reference image filter cache](concepts/reference-image-filter-cache.md): shape
  effects, preview isolation and asynchronous result ownership.

- [Showing a docker's content elsewhere](concepts/docker-content-borrowing.md):
  the borrowing registry, what moves with `widget()` and what stays with the
  `QDockWidget` (visibility events, `widget()` returning the placeholder).

- [Native refactor boundaries](concepts/native-refactor-boundaries.md): sharing
  services without changing compatibility or QObject/deferred-work ownership.

- [CPU/GPU bit-identical parity](concepts/cpu-gpu-bit-parity.md): which
  parity rule applies (bit-identical transforms, tolerance for the FFT-based
  Gaussian blur); how the GPU transform paths reproduce CPU results bit for bit (planning with CPU
  classes, `precise` doubles, correctly rounded division and square root,
  rounding to float and half, ordering, fallback), and the test pattern.
- [Krita copy and sampling semantics](concepts/krita-copy-semantics.md):
  `copyAreaOptimized()`, `bitBlt()`'s `fastBitBlt()` path, the Copy
  composite op clearing transparent pixels and clamping HDR colors in SIMD
  batches,
  `KisRandomSubAccessor` weights.
- [Updating many layers at once](concepts/updating-many-layers.md): one
  `refreshGraphAsync()` instead of a `setDirty()` per layer, whose merge
  walkers each composite the whole stack.
- [Qt numeric and geometry semantics](concepts/qt-numeric-and-geometry.md):
  `qRound()`, `QPolygonF::containsPoint()`, `boundingRect()` /
  `toAlignedRect()`, fuzzy comparisons in Qt 6.8.

### Decisions

- [Repository-owned documentation](decisions/documentation-source-of-truth.md):
  canonical Markdown stays with the code; document roles, stable indexes and
  explicit archival prevent conflicting copies.

- [Feature branches before main](decisions/feature-branch-workflow.md): push
  feature branches and merge PRs; no direct main pushes, including releases.

- [Release and feature documentation](decisions/release-feature-documentation.md):
  a single latest-release summary in README, stable guides, illustrated website
  pages, and publication ordering.
- [The GPU engine starts by itself only on verified GPUs](decisions/gpu-verified-devices.md):
  NVIDIA Blackwell by default, other GPUs by an option; replaces "other
  GPUs are untested but run".
- [GPU engine phase numbering](decisions/gpu-phase-numbering.md): how phase
  numbers are reserved and checked before reuse.
- [`krita5.xmlgui` stays unchanged](decisions/xmlgui-unchanged.md): why menu
  changes avoid the main XMLGUI file.
- [Solstice version vs. Krita compatibility version](decisions/versioning.md):
  why the public product version is separate from the internal compatibility version.
- [Upstream: weekly review, selective cherry-picks](decisions/upstream-selective-intake.md):
  Hermes reports, the user decides, Claude cherry-picks; dry-run lessons.
- [Fast Image Export: saved exports live in the `.kra`](decisions/fast-export-saved-exports-in-kra.md):
  why per-document export settings use a `.kra` entry, and the user's choices.
- [Translations: Solstice owns `krita.po`](decisions/translation-policy.md):
  direct catalog edits, AI translation stated in release notes, English
  feature names, no upstream translation updates.
- [Through-Layer Eraser: alpha locked layers](decisions/through-layer-eraser-alpha-locked.md):
  why they are erased by default, behind an option.

### Pitfalls

- [GPU tiles are read back soon after every stroke](pitfalls/gpu-tiles-read-back-after-strokes.md):
  the Layers and Overview dockers read new GPU strokes back within seconds
  and PNG export reads only the projection, so a GPU loss during a save
  needs hidden dockers and a layer format to reproduce.
- [Build, format and test pitfalls](pitfalls/build-format-test.md):
  building a worktree out of tree (`_build` compiles the main checkout),
  clang-format include sorting, shells, shader and struct layout mistakes,
  test environment (filter registry in plugin tests, per-case output),
  installation (including plugins after a vtable change), smart-pointer
  default arguments and lambda captures.
- [Observing an image after document close](pitfalls/image-close-probe.md):
  copying a weak image pointer can touch the dying image.
- [No strong image reference during a copy](pitfalls/strong-image-ref-during-copy.md):
  `toStrongRef()` in code reached from `setImage()` deletes an image whose
  copy constructor is still running (crash on saving clipped layers; freeze
  on autosave with a vector layer, through a signal compressor).
- [Weak pointers as ordered map keys](pitfalls/weak-pointer-map-keys.md):
  a `KisWeakSharedPtr` key turns into `nullptr` when its object dies and
  corrupts the map (missing layer docker thumbnails).
- [Python bindings declare their own return types](pitfalls/sip-return-types.md):
  a `.sip` file that says `void` gives Python `None` for a C++ `bool`
  (`Node.save()`); `.sip` edits do not trigger a rebuild.
- [Compressed updates can outlive their model](pitfalls/compressed-updates-outlive-their-model.md):
  a signal compressor fires after its source is gone; `KisNodeModel`
  crashed when a document closed within 100 ms of two layer changes.
- [Iterating a Qt 6 container is a write](pitfalls/qt6-detach-on-iteration.md):
  a non-const `begin()`/`rbegin()` detaches even a never-allocated list;
  a GUI-thread loop over `KisImage`'s filter stack lost a worker's filter
  (crash in `enableDirtyRequests()` during repeated `Node.save()`).
- [Transform Tool input](pitfalls/transform-tool-input.md): click-only
  changes need `acceptsClicks()` to be committed; the strategies' "Alt" flag
  is the SampleFgNode action (Ctrl+Alt by default); cache keys must hold every
  input.

- [Idle tasks wait for every open stroke](pitfalls/idle-tasks-wait-for-open-strokes.md):
  thumbnails, Overview and Histogram idle tasks wait until no stroke is open;
  Duplicate Layer's node juggler kept the new layer's thumbnail empty for
  about 4.5 s (now a provisional worker-thread thumbnail).
- [An idle image turns busy by itself](pitfalls/idle-image-turns-busy.md):
  idle tasks start strokes 50 to 300 ms after `KisImage::isIdle()` became
  true, so a single `tryBarrierLock()` after an idle wait fails now and
  then; retry it for a bounded time, never `barrierLock()` in a probe.
- [Synthetic canvas input](pitfalls/synthetic-canvas-input.md): events
  reach the input manager only on its current canvas widget; a pen press
  eats the next mouse press and blocks mouse input until proximity leaves;
  modifiers are resynced from the physical keyboard; modal dialogs block a
  serialized call queue; some combo boxes act only on `activated`.
- [Closing a window under its modal dialog](pitfalls/closing-under-a-modal-dialog.md):
  closing a main window deletes a dialog still in `exec()` on the stack
  (heap corruption); Qt blocks user input but not code or a second window,
  so `KisPart::closeSession()` refuses while a modal dialog is open.
- [Closing on press moves the next tab under the cursor](pitfalls/close-on-press-shifts-tabs.md):
  `QMdiArea` closes a document tab on middle press, so a repeated press
  closed the next tab too; act on release over the same item.
- [Group projections stop at the canvas](pitfalls/group-projection-outside-canvas.md):
  updates are cropped to the image bounds, so pixels a group or filter
  layer copied from another document left outside the canvas stayed in
  its thumbnail.
- [A group left with only masks kept its old pixels](pitfalls/group-with-only-masks.md):
  `childCount()` counts masks, so deleting a group's last layers kept its
  original, and the canvas did not change.
- [Nodes outside the image never render](pitfalls/nodes-outside-the-image.md):
  no update reaches a node that is not in the image's graph, so a script's
  fill layer stays empty there and Merge Down silently does nothing.
- [A node's color space can be GrayA](pitfalls/node-color-space-of-selections.md):
  filter and fill layers and masks report `nodeColorSpace()` as GrayA, which
  turns `KisVisualColorSelector` into one lightness bar (HueSVC).
- [Exported options are remembered](pitfalls/script-export-replaces-saved-options.md):
  a non-batch `exportImage()` shows the options dialog and saves its result
  over the File > Export options, so a script's own values reach the user's
  next export.
- [Paint ops read the temporary target when created](pitfalls/paint-ops-read-temporary-target.md):
  `KisOpacityOption` moves opacity sensors to the flow if a temporary target
  exists, so a forced indirect Build-up stroke must attach it afterwards.
- [Writing a paint op setting clears the brush caches](pitfalls/paintop-settings-setproperty-clears-caches.md):
  `KisPaintOpSettings::setProperty()` drops the cached brush tip and the
  resource cache; write stroke-only values into a snapshot's preset clone
  with the `KisPropertiesConfiguration` base setter.
- [Translation extraction on Windows and Linux](pitfalls/translation-extraction.md):
  `.ui` `comment=` contexts, CRLF resource names, missing `Archive::Zip`,
  reference fix-up order, `QT_TRANSLATE_NOOP` not extracted; Linux gettext
  rewraps the catalogs; `.action` texts fall back to the context-free
  translation.
- [Two views writing one settings file](pitfalls/shared-settings-file-stale-writes.md):
  a view that saves its whole in-memory copy overwrites the other view's
  changes; save only owned keys over the current file and notify the others.
- [GPU readers need a tile data reference](pitfalls/gpu-readers-need-a-tile-data-reference.md):
  a read-only GPU access used tile data that a CPU writer in another
  thread had freed; holding the tile is not enough.
- [A device extent smaller than its tiles](pitfalls/extent-smaller-than-tiles.md):
  compositing skips a layer outside its extent; "compute, then lock and
  store" let an older extent win. A test that compares two results reading
  the same cache cannot see it.
- [A hovering pen sends false Leave events](pitfalls/pen-hover-false-leave.md):
  on Windows a window shown under a hovering pen can get `QEvent::Leave`
  while the pointer is inside (HueSVC popup closed at once); check the
  position and poll instead of closing on Leave.

- [A temporary image destroyed outside the GUI thread](pitfalls/temporary-image-destroyed-off-gui-thread.md):
  `KisImage` lives in the GUI thread and starts timers there; deleting it
  in a worker left a timer for a dead object (crash in the event loop). A
  test that blocks in `waitForDone()` can also deadlock with a vector
  layer's GUI-thread transform.
- [Resizing a copied shape resizes its source](pitfalls/koshape-copy-shares-size.md):
  `KoShape::setSize()` does not detach the data a copy shares; set the
  transformation first.
- [Tests load the installed plugins](pitfalls/tests-load-installed-plugins.md):
  a new virtual function in a plugin base class crashes in stale installed
  plugins; build everything and install first.
- [Exact bounds after a move](pitfalls/exact-bounds-after-move.md):
  `exactBounds()` scans a device's whole tile extent, and a move dropped
  the cache, so the Move Tool spent 330 ms per step in a real document; a
  synthetic benchmark did not show it.
- [Concurrent writes to `KisBatchNodeUpdate` corrupt later undo](pitfalls/concurrent-batch-node-update.md):
  `TransformStrokeStrategy`'s `CONCURRENT` `TransformData` jobs called
  `m_updateData->addUpdate()` unlocked, underflowing `std::vector::__begin_`
  under `libc++` and crashing later in `KisUpdateCommandEx::partB()` on Undo.
- [`KisNode::projection()` can return null](pitfalls/node-projection-can-be-null.md):
  `KisTransformMask::projection()` is null, so pasting one crashed in
  `KisMimeData::insertMimeLayers()` on `projection()->nonDefaultPixelArea()`;
  empty visual bounds also triggered recentering.
- [`uniformItemSizes` sizes every item like the last one](pitfalls/uniform-item-sizes-last-item.md):
  one long file name without spaces at the end of Recent Images made every
  welcome page cell as wide as that name.

### Benchmarks

- [Transform and filter costs](benchmarks/transform-and-filter-costs.md):
  CPU baseline and GPU results for affine transforms, Liquify, Puppet Warp,
  Gaussian blur and other filters on a 2480x3508 RGBA32F layer.
- [Clone Layer updates](benchmarks/clone-layer-updates.md): update time and
  GPU downloads per dab for clone offsets, masks, RGBA8/F32 and nesting,
  before and after phases 4.110 and 4.111.
- [Filter layer updates](benchmarks/filter-layer-updates.md): update time
  and GPU downloads per dab below Desaturate, Posterize, curves and Color
  Reference filter layers and with filter masks, before and after phases
  4.115 and 4.116.
- [Layer style updates](benchmarks/layer-style-updates.md): update time
  and GPU downloads per dab on a layer with a Stroke style, before and
  after phase 4.114.
- [Masked layer updates](benchmarks/masked-layer-updates.md): update time
  and GPU downloads per dab on a layer with transparency masks, before and
  after phase 4.113.
- [Move Tool updates](benchmarks/move-layer-updates.md): time and GPU
  downloads per Move Tool step for a full-canvas layer, an object layer
  and a group, aligned and unaligned offsets, before and after phase 4.112.
- [Exact bounds scan](benchmarks/exact-bounds-scan.md): what an uncached
  `calculateExactBounds()` costs per layer in the user's documents (up to
  430 ms where tiles reach far outside the canvas), with the pixel sweeps
  and with the tile-wise scan.
- [Paint trace overhead](benchmarks/paint-trace-overhead.md): what
  `KRITA_PAINT_TRACE` costs in the GUI (CPU time and frame cadence
  unchanged, a few ms of stroke tail for projection Build-up), measured
  without the trace from canvas frames; end-of-stroke medians jump by
  whole frames.
- [Transform Tool stroke start](benchmarks/transform-start.md): the forced
  LoD sync of every layer at the start of an in-place transform (2.4 s and
  38,853 GPU tile downloads on a 110-layer F16 document), and the start
  without it under the GPU engine (6-9 ms).
- [Layer stack bookkeeping](benchmarks/layer-stack-bookkeeping.md) covers
  dirty rectangles for multi-node transforms and Layers docker row lookup.

### History

- [Illustration filters development](history/illustration-filters-development.md):
  original designs, stage S/C/G/D1/L results and timings; the maintained
  reference retains the current contracts and pending Line Art verification.

- [CPU effects and G'MIC development](history/cpu-effects-and-gmic-development.md):
  original plan, phase results and measurements; native effects and the
  separately built G'MIC runtime have their own maintained references.

- [Settings location and profile migration](history/settings-location-development.md):
  pre-migration inventory, provisional design and dated implementation checks;
  the stable settings reference owns current paths and startup behavior.

- [UI modernization development](history/ui-modernization-development.md):
  original proposal, visual baseline and dated implementation results;
  the feature reference owns current defaults and maintenance checks.

- [Brush option shared model development](history/brush-option-shared-model-development.md)
  and [phase 0 investigation](history/brush-option-shared-model-phase0.md):
  complete proposals and dated migration results; the feature reference owns
  current synchronization, compatibility and regression checks.

- [ABR import development](history/abr-import-development.md): original
  investigation, interim conversion rules and dated results; the feature
  reference owns current support, compatibility and remaining verification.

- [Duplicate selection plan](history/duplicate-selection-in-layer-plan.md):
  forum findings, the three options and the open questions before option A
  (Move Tool Ctrl-drag) was implemented; the feature reference owns the
  current contract.

- [Docker Tray development](history/docker-tray-development.md): request,
  user decisions, docker audit and the dated results of phases 1-5; the
  feature reference owns the current contract.

- [Brush Stroke Layer development](history/brush-stroke-layer-development.md):
  complete original plan, investigations, measurements and dated verification;
  current recording/replay/persistence rules live in the feature reference.

- [GPU engine development snapshot](history/gpu-engine-development.md):
  complete mixed reference, initial architecture, phase plan and measurements;
  current rules remain in the maintained GPU reference.
- [GPU work-order development snapshot](history/gpu-work-priorities-development.md):
  original priority decisions, progress and benchmark diary; the maintained
  work-order page owns unfinished work and user deferrals.

- [Expired GPU handoff](history/gpu-engine-handoff.md): former session context,
  measurements and instructions; current work uses GPU architecture/priorities.
- [Feature touch-point record](history/feature-touchpoints-20261016.md):
  accumulated per-phase source changes removed from the maintained inventory.
- [Brush Stroke Preview design](history/brush-stroke-preview-design.md):
  original design, assessment and dated verification, superseded by the
  maintained feature contract.

- [GitHub Actions development](history/github-actions-development.md): original
  trial failures, dependency refreshes and package verification records; use
  the maintained Actions guide for current operation.
- [0.3.0 release verification](history/release-0.3.0.md): exact build identity,
  package checks, publication and the boundary of existing feature-test evidence.
- [0.4.0 release verification](history/release-0.4.0.md): Reference Tool release,
  package integrity, isolated version checks and dependency-lock line endings.
- [0.5.0 release verification](history/release-0.5.0.md): Remove Dust release,
  package integrity, the legacy-profile prompt in version checks, website publication.
- [0.5.1 release verification](history/release-0.5.1.md): Lazy Tools and Quick
  Access release, package integrity, catalog update, website publication.
- [0.5.2 release verification](history/release-0.5.2.md): Fast Image Export
  format-options fix release, package integrity, website publication.
- [0.6.0 release verification](history/release-0.6.0.md): Clipping Mask and
  same-layer duplication release, package integrity, website publication with
  the new `/features/` page.
- [0.6.1 release verification](history/release-0.6.1.md): group and filter
  layer thumbnail and middle-click tab fix release, package integrity,
  website publication.
- [0.7.0 release verification](history/release-0.7.0.md): Through-Layer Eraser
  release, package integrity, website publication with the animated feature
  card.
- [0.8.0 release verification](history/release-0.8.0.md): Fast Image Export
  saved exports release, package integrity, website publication with the
  duplicate GIF.
- [0.8.1 release verification](history/release-0.8.1.md): Through-Layer
  Eraser alpha lock option release, package integrity, website publication.
- [0.9.0 release verification](history/release-0.9.0.md): At least 1 pixel
  release, open pull requests merged first, package integrity, website
  publication.
- [0.9.1 release verification](history/release-0.9.1.md): device extent fix
  release, merges done by the user, package integrity, website publication.
- [1.0.0 release verification](history/release-1.0.0.md): GPU engine
  release, a cloud session that could not create the release, package
  integrity, website publication.
- [1.1.0 release verification](history/release-1.1.0.md): Layer Comp saved
  exports and Show in File Explorer, open pull requests merged first,
  package integrity, website publication.
- [1.1.1 release verification](history/release-1.1.1.md): CPU performance
  and fix release, package integrity, website publication.
- [1.2.5 release verification](history/release-1.2.5.md): group mask,
  mirrored dab, transform, layer stack and selection border fixes.
- [1.2.4 release verification](history/release-1.2.4.md): Transform Tool
  start under the GPU engine and Recent Images cells; a packaging retry.
- [1.2.3 release verification](history/release-1.2.3.md): Transform,
  paste and vector layer save crash fixes; package checks and the website.
- [1.2.2 release verification](history/release-1.2.2.md): Clipping Mask
  fix release; package checks and the website.
- [1.2.1 release verification](history/release-1.2.1.md): the Docker Tray;
  a KDE mirror's certificate failed the first build; package checks and
  the website.
- [1.2.0 release verification](history/release-1.2.0.md): Vector Brush
  Strokes as a second headline feature; package checks and the website.

GPU engine phase records moved from `docs/agent/gpu-engine.md` (section index
there, under "Phase history"):

- [Reviews and memory budgets](history/gpu-reviews-and-memory.md)
- [Pixel brush and Wash (phases 4.1-4.16)](history/gpu-phases-4.01-4.16.md)
- [Blend modes, RGBA16F and transfers (phases 4.17-4.57)](history/gpu-phases-4.17-4.57.md)
- [Paint trace and latency analysis (phases 4.58-4.81)](history/gpu-phases-4.58-4.81.md)
- [Generated dabs and brush latency (phases 4.82-4.92)](history/gpu-phases-4.82-4.92.md)
- [Filters and transforms (phases 4.93-)](history/gpu-phases-4.93-.md) (newest)
- [GPU Engine user guide, development notes](history/gpu-user-guide-archive.md):
  the status and measurement sections removed from `docs/gpu-engine.md`
  before the first public release (2026-10-13)

### Queries

- [CPU performance audit, 2026-11-13](queries/cpu-performance-audit-20261113.md):
  where the CPU time goes from start to everyday use, measured (start
  6.6 s with its stages, dab updates, exact bounds), what a static read got
  wrong, and the candidates left.
- [Maintenance review, 2026-10-15](queries/maintenance-review-20261015.md):
  document/device tool state, float redraw comparison, record validation,
  key-hold ownership, and conversion-policy compatibility.
