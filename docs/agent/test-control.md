# Test control (MCP) — agent development notes

## Status and scope

An application plugin that, when enabled by environment variables, serves a
Model Context Protocol (MCP) endpoint inside Solstice. An MCP client such as
Claude Code can create a document, switch tools, play synthetic mouse and
tablet strokes through the canvas input manager, wait for the image to become
idle, and read state and pixel hashes. The user guide is
[Test control](../test-control.md); the plan, user decisions and later phases
are in [UI test automation plan](ui-automation-plan.md).

Scope: phase 0 of the plan (feasibility, done 2026-10-27), phase 1
(minimum protocol) and phase 2 (runner, recorded expectations, tolerance
comparison), both on `claude/test-control-phase1`, and phase 3 (selection
tools, Transform Tool, Lazy Tools and Quick Access coverage) and phase 4
(the [paint trace series](#paint-trace-series)), both on
`claude/test-control-phase3`: 24 tools, documents in the current window,
RGBA documents created by `document_new` or opened from the test root, the
layer tree, modifier and other keys with canvas focus, widgets and dialogs
found by object name, text, tool tip, class or window title,
[scenario files](#scenarios-format-version-1) and the
[scenario runner](#scenario-runner).

Verification (2026-10-26, cloud session, no Krita build available):

- `TestControlProtocolTest` (11 cases) and `TestControlInputInjectorTest`
  (7 cases) pass when built standalone against Qt 6.4.2 on Linux (offscreen
  platform), outside Krita's CMake. Not yet run through `ctest`.
- Every plugin source passed `g++ -fsyntax-only -Wall -Wextra` against the
  repository headers, with stub headers for generated export/config files
  and KDE Frameworks. This is not a compile of the real target.
- The official MCP TypeScript SDK client (1.32.2, Streamable HTTP transport)
  connected to a standalone server built from the protocol sources:
  initialize, tools/list, two concurrent calls (run in order), a failing
  tool, an unknown tool and an unauthenticated connection behaved as
  specified.
- Windows (2026-10-26, clang, Qt 6.8): built in `_build` with the full
  tree; both tests pass through `ctest` after two test-only fixes (a
  `quint64` timestamp narrowed to 32-bit `ulong`, and a read loop that
  starved the same-thread server).
- Linux (2026-10-26, Ubuntu 26.04, GCC 15, Qt 6.10, Xvfb without a window
  manager, `xcb`): full build and install; both tests pass through `ctest`.
  The [manual checks](#manual-regression-checklist) were run against a
  running Solstice through the MCP endpoint; results are recorded there.
  Three input defects they found are fixed (spontaneous events, the hover
  move before a pen press, `wait_idle` settling). Step 10 stayed a known
  limitation until 2026-10-27 (fixed, see below).
- Windows (2026-10-27, Windows 11 25H2, Qt 6.8, `_install`, scratch
  `SOLSTICE_PROFILE_ROOT`, branch `claude/test-control-linux`): both tests
  pass through `ctest`; the manual checks were run against a running
  Solstice through the MCP endpoint; results are recorded there. They found
  that `wait_idle` returned before a vector selection had its pixels;
  fixed (600 ms settle while the current selection is a vector selection).
  Step 10 works on Windows.
- Linux re-run (2026-10-27, same setup as 2026-10-26, branch
  `claude/test-control-linux` at `a83b58884c`): both tests pass through
  `ctest` (three runs); the manual checks give the same results as on
  2026-10-26, now with the 600 ms settle; results recorded there.
- Step 10 fix (2026-10-27, Linux): the cause was a `Leave` the canvas got
  when a window covered the pointer, not focus; strokes now begin with an
  `Enter`. Step 10 passes on Linux; the rest of the checklist passes again.
  Windows has not been re-run with this change.
- Phase 1 (2026-10-27, Linux, same setup, branch `claude/test-control-phase1`):
  `TestControlPathsTest` (7 cases) and the injector test with the new
  modifier case (8 cases) pass through `ctest`. Live, through the endpoint:
  the new tools behave as described below, including rejected paths
  (`..`, absolute, wrong extension, missing directory, a test root that does
  not exist); a Shift drag with the rectangle selection tool adds to the
  selection (union bounds 400x300); the [three scenarios](#scenarios-format-version-1)
  pass in four runs each, and a copy with two wrong expectations fails on
  exactly those steps. The phase 0 checklist still passes. Windows not yet
  checked.
- Phase 2 (2026-10-27, Linux, same setup and branch, full tree rebuilt and
  installed): `TestControlImageCompareTest` (8 cases) and the runner's tests
  (7) pass through `ctest`. The runner ran all four scenarios against a
  running Solstice: `pressure-stroke` reported `unrecorded`, then `--record`
  stored its hash and a 680x80 reference, and three `--all --strict` runs
  passed; a copy drawn with a 60 px brush failed on the reference
  (`matches` false) and the recorded hash. `--launch` started Solstice,
  passed all four strictly and quit it, leaving no process, temporary
  directory or autosave. Windows not yet checked; nothing is recorded for
  `windows-*` keys.
- Phase 3 (2026-10-27, Linux, same setup, branch `claude/test-control-phase3`,
  test control and `tool_transform2` rebuilt and installed): the injector
  test (9 cases, with the hover move and double click) and the other test
  control tests pass through `ctest`. The eleven new
  [scenarios](#scenarios-format-version-1) pass against a running Solstice,
  and each was changed to expect a wrong value once to see it fail on that
  step. `--all --strict --launch` passed all 15 scenarios twice in a row,
  with `LANG=ja_JP.UTF-8` and with `--language system` (this machine has no
  Japanese locale, so the UI stayed English); a profile with a Japanese
  language override failed `brush-stroke-undo` on the undo text, as
  expected. Windows not yet checked.
- Phase 3, Lazy Tools and Quick Access (2026-10-27, Linux, same setup and
  branch; test control and `kritaui` rebuilt and installed): the eight new
  [scenarios](#scenarios-format-version-1) pass against a running Solstice;
  `--all --strict --launch` passed all 23 scenarios twice; a wrong
  expectation in each new scenario failed on that step. The test control
  tests, `kis_node_model_test` and the runner's tests pass through `ctest`.
  `KisLazyToolsTest` failed one case on Linux (`explorerFolders`, which
  expected `C:\Art\Root` with backslashes to normalize as on Windows); the
  test now uses native separators and passes. The rename scenario found a
  crash in `KisNodeModel` (see below), fixed on the same branch. Windows not
  yet checked.
- Phase 4 (2026-10-27, Linux, same setup and branch): a feasibility pass per
  mode, then a nine-process series; all runs accepted (results in the
  [run sheet](paint-trace-baseline-runs.md#synthetic-series-linux-2026-10-27-test-control)).
  The series tool's tests (5) and the runner's tests pass. Every launch on
  this machine showed Vision ML's startup warning, closed by a scratch
  click helper during the series. Windows not yet checked.
- Windows, phases 1-4 (2026-10-28, Windows 11 25H2 at 150 % scaling, Qt 6.8,
  branch `claude/test-control-phase4` at `86c7fe214a`, full tree built and
  installed): the test control tests pass through `ctest` except
  `TestControlPathsTest::testSymbolicLinkOutOfRoot` (`QFile::link()` makes a
  `.lnk` shortcut on Windows); `TestControlTimingTest` passes 7 of 7. Step 10
  passes with the `Enter` change. With a large enough canvas all 26
  scenarios pass (`pressure-stroke` unrecorded: no `windows-*` values yet);
  with `--launch` six fail and the paint trace series cannot start, because
  a fresh profile leaves a narrow canvas. Details and the other findings in
  [Windows, phases 1-4](#windows-phases-1-4-2026-10-28).
- `gpu_fault` (2026-11-11, Windows 11, NVIDIA RTX PRO 6000 Blackwell, driver
  596.86, branch `claude/test-control-gpu-fault`, `kritatestcontrol` rebuilt
  and installed into an existing `_install`): `TestControlProtocolTest`,
  `ImageCompareTest`, `TimingTest` and (on rerun) `InputInjectorTest` pass;
  `PathsTest` fails only the known `testSymbolicLinkOutOfRoot`. Live, on an
  RGBA F32 document with GPU brush strokes: -1, 1.5 and `"3"` are rejected;
  1 failure followed by `query_pixels` recovered (no loss, 67 tiles read
  back); 1000000 then `query_pixels` lost 5 tiles, set `failed` and opened
  the "GPU Engine Stopped" message box; `reset` cleared `failed`, and the
  next stroke and read worked (52 tiles read back, `lostTiles` stayed 5).
  The message box said "1 tile(s)": it counts the tiles lost when it is
  shown, and tiles lost later are not added (see
  [GPU checklist item 16](gpu-engine.md#manual-regression-checklist)).
  "Worked" after `reset` meant the stroke and read succeeded, not that the
  stroke stayed on the GPU; the acceptance run later found it did not.
- `gpu_fault` drove the GPU failure UI acceptance (2026-11-11), recorded in
  [GPU checklist item 16](gpu-engine.md#manual-regression-checklist).
- Busy reads after `wait_idle` (2026-11-18, Windows 11 25H2, CPU engine,
  `--launch` with a scratch profile, branch `claude/test-control-busy-read`;
  the plugin's three changed sources compiled from a worktree against
  `_build` and the DLL copied into `_install`): cause and counts in
  [Busy reads after wait_idle](#busy-reads-after-wait_idle-2026-11-18). The
  reads now wait for the image; 0 busy reads in 140 rounds and in 40 scenario
  runs, against 4 of 60 and 4 of 40 before. `--all`: 21 pass, 1 unrecorded,
  6 fail, the same six as without the change. `ctest` was not run: `_build`
  belongs to another checkout, and no unit test covers the canvas tools.

## Source locations

| Part | Files |
| --- | --- |
| Plugin entry, environment gate | `plugins/extensions/testcontrol/TestControlPlugin.{h,cpp}`, `kritatestcontrol.json` |
| HTTP endpoint (QtNetwork only) | `TestControlHttpServer.{h,cpp}` |
| JSON-RPC/MCP handling, call queue (QtCore only) | `TestControlMcpServer.{h,cpp}` |
| Synthetic pointer strokes and modifier keys (QtWidgets only) | `TestControlInputInjector.{h,cpp}`, `TestControlSpontaneous.h` (spontaneous delivery, shared with key input) |
| Canvas tools: session, documents from scratch, tools, input, keys, waits, queries | `TestControlCanvasTools.{h,cpp}` |
| Widget tools: query, click, set, close windows; dockers | `TestControlUiTools.{h,cpp}` |
| Document tools: open, export, close, view reset, brush, layer tree, active layer | `TestControlDocumentTools.{h,cpp}` |
| Helpers shared by the tool classes, `pollUntil`, `lockImageForRead` | `TestControlSupport.{h,cpp}` |
| Clock, process CPU time, canvas frame recorder (QtWidgets only) | `TestControlTiming.{h,cpp}`, `tests/TestControlTimingTest.cpp` |
| Test root path checks (QtCore only) | `TestControlPaths.{h,cpp}` |
| Tests | `tests/TestControlProtocolTest.cpp`, `tests/TestControlInputInjectorTest.cpp`, `tests/TestControlPathsTest.cpp`, `tests/TestControlTimingTest.cpp` |
| Reference image comparison (QtGui only) | `TestControlImageCompare.{h,cpp}`, `tests/TestControlImageCompareTest.cpp` |
| Scenario runner (developer tool) | `dev-tools/test-control/run_scenarios.py`, `test_run_scenarios.py` |
| Paint trace series (developer tool, phase 4) | `dev-tools/test-control/paint_trace_series.py`, `test_paint_trace_series.py`; summaries by `build-tools/paint-trace/summarize.py` |
| Scenarios (next to the covered feature's tests) | `plugins/paintops/defaultpaintops/brush/tests/scenarios/brush-stroke-undo.json`, `eraser-stroke.json`, `pressure-stroke.json` (with `.expected.json` and `.refs/`), `vector-brush-stroke.json`, `vector-eraser-intersection.json`, `vector-eraser-multibrush.json`, `vector-shape-assistants.json`, `edit-brush-strokes-tool.json`, `vector-join-lines.json`; `libs/ui/tests/scenarios/rect-select-fill.json`; `plugins/tools/selectiontools/tests/scenarios/` (6); `plugins/tools/tool_transform2/tests/scenarios/` (9); `libs/ui/tests/scenarios/lazy-*.json` (4); `plugins/dockers/layerdocker/tests/scenarios/` (1); `plugins/dockers/quickaccess/tests/scenarios/` (3) |
| Object names for the Puppet Warp options (no behavior change) | `plugins/tools/tool_transform2/kis_tool_transform_config_widget.cpp` |
| Hook in an upstream file | `plugins/extensions/CMakeLists.txt` (`add_subdirectory(testcontrol)` only when `BUILD_WITH_QT6`) |

## Build, test, and install

```bat
cmd.exe /d /s /c "call <krita-dev-root>\env.bat && cmake --build <krita-dev-root>\_build --target kritatestcontrol TestControlProtocolTest TestControlInputInjectorTest TestControlPathsTest TestControlImageCompareTest -j 2"
cmd.exe /d /s /c "call <krita-dev-root>\env.bat && ctest --test-dir <krita-dev-root>\_build -R TestControl --output-on-failure"
cmd.exe /d /s /c "call <krita-dev-root>\env.bat && cmake -DCMAKE_INSTALL_LOCAL_ONLY=1 -P <krita-dev-root>\_build\plugins\extensions\testcontrol\cmake_install.cmake"
```

The new directory needs a CMake reconfigure (triggered by the build). The
plugin links `kritaui` and `Qt6::Network`; it changes no shared library.
The protocol and injector sources build without Krita, which is how they were
tested in the cloud session.

## Configuration and compatibility

| Variable | Meaning |
| --- | --- |
| `SOLSTICE_TEST_CONTROL_PORT` | Port 1024-65535. Unset: the plugin does nothing. |
| `SOLSTICE_TEST_CONTROL_TOKEN` | Required bearer token, at least 16 characters; otherwise a warning is logged and nothing listens. Never logged. |
| `SOLSTICE_TEST_CONTROL_ROOT` | Optional. An existing absolute directory, the only place `document_open` and `document_export_png` read and write. Logged at start. Unset: those two tools fail; set but not an existing directory: a warning, and they fail. |

- Endpoint: `http://127.0.0.1:<port>/mcp`, MCP Streamable HTTP, JSON
  responses only (no SSE stream; `GET` returns 405). Protocol versions
  `2025-06-18`, `2025-03-26` and `2024-11-05`; an unknown requested version
  gets `2025-06-18`.
- Server name `solstice-test-control`, version
  `KritaVersionWrapper::solsticeVersionString()`.
- No `kritarc` keys, no persisted data, no actions, no menu entries and no
  new translatable strings. `document_new` passes an empty document name for
  that reason.
- The plugin ships in release packages (user decision 2026-10-26) and is
  inert there unless both variables are set.
- Built only with Qt 6 (`QPointingDevice`, `QTabletEvent` constructors).
- Use a scratch `SOLSTICE_PROFILE_ROOT` for test sessions
  ([Settings location](settings-location.md)). Start no test instance while
  another Solstice runs: the single-instance check in `krita/main.cc` is not
  keyed by the profile root, so the second launch hands its arguments to the
  running instance and exits (operational rule, user decision 2026-10-26).

### Tools (phases 0-4)

| Tool | Arguments | Result |
| --- | --- | --- |
| `session_info` | none | Solstice/Krita/Qt versions, platform, UI languages (`uiLanguages`), window count, active tool, document, canvas widget (class, size, focus), GPU/trace environment variables, `gpuEngine`: the device, driver, failed state, lost tiles (`lostTiles`, `contentLossCount()`) and tiles read back so far (`downloadedTiles`) once the GPU engine has started (null before, or without it), and `process`: the process's CPU time so far (`cpuUserMs`, `cpuSystemMs`, all threads; `getrusage`/`GetProcessTimes`) and the current time (`clockMs`) |
| `document_new` | `width`, `height` (1-16384, default 800x600), `colorDepth` (`U8`/`U16`/`F16`/`F32`) | Document and canvas once the new view is active (RGBA, one transparent paint layer, white canvas color, 300 ppi). Every `document` result has size, color model, depth and profile, the file name (`fileName`, without the folder, empty for an unsaved document) and `modified` |
| `tool_activate` | `id` (factory ID) | Active tool ID and `restarted`; a tool that is already active is switched away (to the rectangle selection, or from it to the brush) and back, so it starts fresh; an unknown ID lists all IDs |
| `input_stroke` | `points` (`x`, `y`, optional `pressure`, `xTilt`, `yTilt`, `t` from 0 to 120000 ms), `device` (`mouse`/`tablet`), `coordinates` (`image`/`widget`), `button`, `realtime`, `releaseDelayMs` (0-1000, default 50), `keyAfterRelease` (one key in `QKeySequence` portable text, sent with canvas focus right after the release), `modifiers` (`shift`, `ctrl`, `alt`, `meta`) | Events sent, press/release accepted flags, duration, when the first press and the last release were sent (`pressedAtMs`, `releasedAtMs`, on the `canvas_frames` clock; null without one), points outside the canvas widget, modifiers, active tool |
| `input_click` | `x`, `y`, `device`, `coordinates`, `button`, `pressure`, `modifiers`, `doubleClick` (mouse only) | As `input_stroke`; one press and release, or with `doubleClick` press, release, `MouseButtonDblClick`, release |
| `input_key` | `key` (`QKeySequence` portable text: `Return`, `Escape`, `Delete`, `Ctrl+Z`), `modifiers` | `ShortcutOverride`, `KeyPress` and `KeyRelease` to the canvas widget after it got focus, wrapped in the modifier keys' presses and releases |
| `input_drag` | `from`, `to` (`x`, `y`), `steps` (default 20), `durationMs` (default 200), `device`, `coordinates`, `button`, `pressure`, `realtime`, `releaseDelayMs`, `keyAfterRelease`, `modifiers` | As `input_stroke`; a straight line in equal steps |
| `wait_idle` | `timeoutMs` (default 10000) | `KisImage::isIdle()` held on three polls 20 ms apart, and, while the current selection has a shape selection, for 600 ms plus twice the longest poll gap, measured with a clock; waited time (at least 40 ms, or about 640 ms), longest gap between polls (`maxPollGapMs`) |
| `query_state` | `includeLayerHash` | Active tool, document, undo count/index/last command text, selection (bounds, selected pixel count, SHA-256 of the selection projection), active layer (name, class, exact bounds, color space, SHA-256 of its pixels). Waits up to 1 s for a busy image, then fails; `lockWaitMs` is how long it waited (0 when the image was free) |
| `action_trigger` | `name`, `async` | Triggers a main window action (`edit_undo`, `deselect`, tool actions, ...). With `async`, replies first and triggers from the event loop afterwards, for actions that open a modal dialog (Rename Alternative) |
| `canvas_capture` | `maxSize` | PNG of the canvas widget as an MCP image block; diagnostic only. It shows the image but not the canvas decorations: tool overlays, the crop rectangle and selection outlines were all missing (Windows, OpenGL canvas, 2026-11-18) |
| `canvas_frames` | `action` (`start`/`read`/`stop`, default `read`), `sinceMs` | Times when the current canvas presented frames, for timing without the paint trace: `start` clears the record and follows the canvas widget (`frameSwapped()` of the OpenGL canvas, connected by name, the paint trace's command-swap endpoint; otherwise the start of each paint event, `kind` `paint`); `read` returns the frames after `sinceMs`, `recording`, `overflowed` (more than 100000 frames) and `nowMs`. All times are milliseconds on one monotonic clock (`TestControlTiming::clockMs()`, `std::chrono::steady_clock`) |
| `query_pixels` | `x`, `y`, `width`, `height` (image pixels, default the whole image, at most 4096x4096), `source` (`layer`/`projection`), `includePng`, `maxPngSize`, `fullResolutionPng` (at most 2048x2048), `reference` (base64 PNG), `maxChannelDiff`, `maxMismatchPixels` | SHA-256 of the device's pixels, non-transparent and opaque counts, mean alpha, mean color of the non-transparent pixels (8-bit sRGB), color space; optional PNG; with a reference, `reference` (`matches`, `maxChannelDiff`, `mismatchPixels`, `tolerance`). Waits for a busy image like `query_state` (`lockWaitMs`) |
| `document_open` | `path` (relative to the test root) | Opens without dialogs (`KisMainWindow::BatchMode`); document and canvas once its view is active |
| `document_export_png` | `path` (relative, `.png`) | Exports the active document's image without dialogs, replacing a file; size in bytes |
| `document_close` | `all` | Closes the active document or every document without asking; documents closed and left |
| `view_reset` | `width`, `height` (window, default 1280x900) | Normal window of that size, zoom 100 %, no rotation or mirroring, image centered; zoom, rotation, image rectangle in the canvas |
| `brush_set` | `preset` (name), `size` (1-1000), `opacity` (0-1), `eraser`, `color` (`#RRGGBB`), `paintMode` (`buildup`/`wash`, the preset's `PaintOpAction` as an unsaved change) | Current preset, size, opacity, flow, blending mode (`compositeOp`), eraser mode, painting mode, preserve alpha and foreground color (`color`, and `colorRgb` as three numbers for tolerances); without arguments it only reports; an unknown preset lists up to 200 names |
| `query_layers` | none | The layer tree from top to bottom as the Layers docker lists it: name, class, visibility, opacity (0-255), blending mode, color label, lock, alpha lock (paint layers), `active`, and `children` of groups; the active node's name. Waits for a busy image like `query_state` (`lockWaitMs`) |
| `layer_activate` | `name`, `select` (names) | Makes the first node with that name (from the top, parents before children) active and selects it, or selects the listed nodes, through `KisNodeManager::slotImageRequestNodeReselection()`; active and selected names |
| `ui_query` | `nameFilter`, `within` (object name of a container), `window` (window title), `includeUnnamed` | Visible widgets with object name, class, enabled state and value (button text and checked state, combo items and index, spin box value, label text, tool tip, window title of top-level widgets) |
| `ui_click` | selectors `objectName`, `text`, `toolTip`, `className`, or `standardButton` (`Apply`, `Reset`, `Ok`, ...) of the `QDialogButtonBox` they find; `within`, `window`, `index`, `async` | Clicks a visible, enabled button with `QAbstractButton::click()`; its state afterwards. With `async`, replies first and clicks afterwards, for buttons that may open a modal dialog |
| `ui_set` | selectors `objectName`, `toolTip`, `className`; `value`, `within`, `window`, `index` | Combo box (index or item text, then `activated` and `textActivated`), spin box (number, then `editingFinished`), check box or checkable button (bool), line edit (text, then `editingFinished`); the new state |
| `ui_close` | `window` (title) | Closes every visible window with that title (`QWidget::close()`), for modeless dialogs and popups; how many closed |
| `docker_show` | `id` (docker object name, e.g. `sharedtooldocker`), `visible` | Shows or hides the docker; an unknown ID lists the IDs |
| `gpu_fault` | `reset`, then `downloadFailures` (integer 0-1000000) | Development only (2026-11-11): `KisGpuTileBackend::injectDownloadFailuresForTesting()` makes that many of the next read-back submissions fail; 0 clears pending ones. `reset` clears pending failures, leaves the failed state (`resetFailureForTesting()`) and sets `KisGpuEngineUi`'s acknowledged loss to the current count, so later saves are not refused for the loss so far. Without arguments it only reports. Result: `gpuEngine` as in `session_info`. Fails when the engine has not started or the build has no GPU engine |

Tool failures are MCP tool results with `isError: true` and an `error`
field; protocol errors (unknown tool, malformed arguments) are JSON-RPC errors.

## Architecture and lifecycle

- **Loading.** `Krita/ApplicationPlugin`, loaded once with `qApp` as parent
  while the first main window is constructed (`KisMainWindow` constructor).
  The constructor reads the environment and opens the socket only; tools
  resolve `KisPart::currentMainwindow()`, its view manager, canvas and image
  on every call and fail with a message when none exists. On
  `QCoreApplication::aboutToQuit` the server stops listening.
- **HTTP.** `TestControlHttpServer` binds `QHostAddress::LocalHost` (IPv4;
  clients should use `127.0.0.1`, not `localhost`). Checks in order: Host
  must be `127.0.0.1:<port>` or `localhost:<port>`, Origin (if present) the
  same as `http://`, path `/mcp`, `Authorization: Bearer <token>` (constant
  time), method `POST`, no `Transfer-Encoding`, `Content-Length` up to 8 MiB,
  head up to 32 KiB. `Expect: 100-continue` gets an interim response. One
  request per connection (`Connection: close`); idle connections close after
  30 s. A reply after the client disconnected is dropped.
- **MCP.** `TestControlMcpServer` answers `initialize`, `ping` and
  `tools/list` immediately and queues `tools/call`: calls run one at a time in
  arrival order, each started from the event loop, because they share one
  canvas. Notifications and client responses get 202. A handler's reply is
  accepted once.
- **Input.** `TestControlInputInjector` delivers events to the canvas
  widget, so `KisInputManager::eventFilter()` (installed on that widget)
  handles them like device input and passes them to the shortcut matcher and
  the active tool. Every event is marked spontaneous
  (`QSpontaneKeyEvent::setSpontaneous()` from the inline
  `QtTest/qtestspontaneevent.h`; the plugin does not link QtTest) and
  delivered with `QCoreApplication::notify()`, as QTest does:
  `KisToolRectangleBase` and `KisToolOutlineBase` cancel the shape on a
  non-spontaneous release, and `sendEvent()` clears the flag in Qt 6.
  Every stroke starts with an `Enter` at the first point, as when a real
  pointer reaches the canvas: after a `Leave` (for example when another
  window appeared over the pointer) `KisShortcutMatcher` suppresses all
  actions until the next `Enter`. Mouse: a hover move (no buttons) at the
  first point, the press `HoverSettleMs` later, moves, and the release
  `ReleaseSettleMs` (50 ms, `releaseDelayMs`) after the last move; a double
  click adds `MouseButtonDblClick` and a second release. The pause is how a
  hand lets go. Tablet strokes wait the same before `TabletRelease`; clicks
  without moves do not wait. With `releaseDelayMs` 0 the release follows the
  last move at once, as a quick hand's does, and `keyAfterRelease` presses a
  key (for example Return) right after the release in the same call, so
  Apply can follow a drag within a millisecond. The hover move is
  what a real pointer sends before a click; the polygonal selection tool
  snaps to its first point and decides about closing the shape from the
  hover position. Tablet: `TabletEnterProximity` (to the
  application object, where `ProximityNotifier` listens), one hover
  `TabletMove` (no buttons, no pressure) at the first point, `TabletPress`
  `HoverSettleMs` (50 ms) later, a `Qt::MouseEventSynthesizedBySystem` mouse
  press, `TabletMove`s, `TabletRelease`, a synthesized mouse release and
  `TabletLeaveProximity`. The hover move lets `KoToolProxy::tabletEvent()`
  switch the canvas to the stylus before the press: the first stylus event
  on a canvas creates new tool instances (`KoToolManager::switchInputDevice`),
  which ended a stroke already started, so the first pen stroke on each new
  canvas painted only a dot. The wait outlasts the input manager's move
  compression (`tabletEventsDelay`, 10 ms), which a press would discard.
  The synthesized press reproduces the one Windows generates after a pen
  press; the input manager eats exactly one mouse press after each
  `TabletPress` (`EventEater::peckish`), and without it the next mouse stroke
  would lose its press. Leaving proximity re-enables mouse events
  (`allowMouseEvents()`). Events carry timestamps on a monotonic clock; in
  real-time mode each point is sent at its `t` offset.
- **Modifiers.** With `modifiers`, the canvas tools activate the window,
  give the canvas widget keyboard focus and wait up to 2 s for it, then the
  injector sends `ShortcutOverride` and `KeyPress` for Ctrl, Shift, Alt and
  Meta after the `Enter`, sets the modifiers on every pointer event and ends
  with `KeyRelease`s. A modifier key's own event carries the state before it,
  as from the platform (`QKeyEvent::modifiers()` toggles that key's flag).
  Without focus, `KisInputManager` reads the real keyboard instead
  (`fixShortcutMatcherModifiersState()`), so the call fails if the canvas
  cannot get focus.
- **Keys.** `input_key` uses the same focus step as modifiers and sends the
  key's `ShortcutOverride`, `KeyPress` and `KeyRelease` to the canvas widget,
  so canvas shortcuts and tools (Return applies a transform, Escape cancels
  it) see it as from the keyboard. Window-level shortcuts that the canvas
  does not override go through `action_trigger` instead.
- **Widgets.** `TestControlUiTools` searches the visible top-level widgets
  (main window, floating dockers, popups, dialogs), optionally only the
  window with a given title or inside the widget named `within`, and drives
  them with their own setters and `click()`, so they emit their usual
  signals. A widget matches when every given selector matches: object name,
  button text (without `&`), exact tool tip, and class (`inherits()`).
  `index` picks one of several matches in `ui_query` order. Most Lazy Tools
  and Quick Access widgets have no object name, so their scenarios use tool
  tips, button texts, and class plus index inside a docker or dialog; an
  index breaks when a widget is added before it. `ui_set` emits a combo
  box's `activated` too, because some controls (the Layers docker's color
  label combos) act only on it. This tests what a widget does, not the mouse
  handling inside it.
- **Modal dialogs.** A tool call runs inside the call queue, so an action or
  button that opens a modal dialog (`QDialog::exec()`, `QMessageBox`) would
  block every later call. With `async`, `action_trigger` and `ui_click` reply
  first and trigger from a zero-delay timer; the dialog's own event loop then
  serves the next calls, which operate the dialog by its window title.
  `action_trigger` `file_quit` while any modal dialog is open does nothing:
  `KisPart::closeSession()` refuses it, as Qt refuses user input. Solstice
  keeps running (the runner's `--launch` terminates it after 30 s), so
  answer the dialog first. Before 2026-11-03 such a quit deleted the dialog
  with its window and crashed (`0xC0000374` with the GPU conversion prompt;
  [pitfall](wiki/pitfalls/closing-under-a-modal-dialog.md)).
- **Documents.** `document_close` follows libkis `Document::close()`: clear
  the modified flag, `closePath(false)`, close and delete the document's
  views, then `KisPart::removeDocument()`. `document_open` uses
  `KisMainWindow::openDocument()` with `BatchMode`, and the document keeps
  batch mode. `document_export_png` switches the document to batch mode
  around `exportDocumentSync()` and restores it.
- **Test root.** `TestControlPaths` accepts only relative paths and resolves
  `..` and symbolic links (`QFileInfo::canonicalFilePath()`); the result must
  stay inside the canonical root (case-insensitive on Windows). An export
  target's directory must exist.
- **Coordinates.** Image coordinates are converted with
  `KisCoordinatesConverter::imageToWidget()` of the current canvas; points
  outside the widget are still sent and counted.
- **GPU faults.** `gpu_fault` exists for the GPU engine's failure UI check
  ([checklist item 16](gpu-engine.md#manual-regression-checklist)); there is
  no other way to lose GPU content on purpose in a running Solstice. A
  read-back runs when the CPU needs tiles the GPU wrote: `query_pixels`, a
  save or export, a CPU filter, a stroke over them, and the Layers and
  Overview dockers within about three seconds of every stroke. A failed
  batch is retried tile by tile, and every retry is one more submission, so
  `downloadFailures` 1 recovers (no loss) and 1000000 stands for a lost
  device. The failure listener runs once per process; `reset` re-arms it.
  Lost tiles stay marked lost, and `reset` restores less than a new
  process: read-backs resume, but in the 2026-11-11 acceptance strokes
  painted after a reset were not left on the GPU (cause not investigated).
  Start a fresh Solstice for each check that needs GPU-only tiles.
- **Reads.** `query_state`, `query_pixels` and `query_layers` take
  `KisImage::tryBarrierLock(true)` through
  `TestControlSupport::lockImageForRead()`: when the image is busy they try
  again every 20 ms for up to one second (`ImageLockTimeoutMs`), then fail
  with "The image is busy". They never block the GUI thread and never use
  `barrierLock()`, which asks running strokes to end (the Transform Tool
  would apply). The wait exists for strokes Solstice starts by itself on an
  idle image ([Busy reads after wait_idle](#busy-reads-after-wait_idle-2026-11-18));
  it does not replace `wait_idle`, which also lets work queued to the GUI
  thread run. Events are processed during the wait, so each read resolves
  the view again afterwards and fails with "The document changed while the
  image was busy" when the current view shows another image. `query_state`
  reads everything, undo stack included, after the wait. Undo commands reach
  the stack before the image reports idle (`KisDocument`'s undo stack pushes
  from stroke threads through a blocking queued call).

## Invariants

- Without `SOLSTICE_TEST_CONTROL_PORT` the plugin creates no server, timer,
  device or object besides itself.
- Never listen on a non-loopback address; never accept a request without the
  token, with a foreign Host, or with a foreign Origin.
- The token never appears in logs, results or documents.
- Tool calls stay serialized; input goes through the canvas widget's event
  filters, not directly to tools or strokes, so tests exercise the real
  input path.
- No user-visible strings, settings, actions or persisted formats.
- `gpu_fault` changes only the running process's GPU engine state; it
  persists nothing and is unreachable without the port and token.

## Manual regression checklist

Phase 0 exit criteria. Start Solstice from a shell with a scratch profile and
the two variables (see the [user guide](../test-control.md)), connect an MCP
client, and record the results with the date in this document.

1. Without the variables: no "Test control" log line, and nothing listens on
   the port (`netstat -ano | findstr :8765`).
2. With a token shorter than 16 characters: a warning, nothing listens.
3. With both variables: the log shows the endpoint; `session_info` returns
   versions and `"document": null` on the welcome screen.
4. `document_new` (800x600): the document appears and `canvas` reports the
   canvas widget class and size.
5. `tool_activate` `KritaShape/KisToolBrush`, then a mouse `input_stroke`
   from (100,100) to (400,300) with about 30 points, `wait_idle`,
   `query_state`: undo count 1, a freehand stroke command, non-empty layer
   bounds around the line, `pressAccepted` true.
6. A tablet stroke with pressure rising from 0.1 to 1.0 using a preset with
   pressure-controlled size: undo count 2; `canvas_capture` shows the width
   growing along the stroke.
7. A mouse stroke right after the tablet stroke paints (undo count 3), which
   confirms the eaten-press and proximity handling.
8. `tool_activate` `KisToolSelectRectangular`, a two-point mouse stroke from
   (100,100) to (300,200), `wait_idle`, `query_state`: selection bounds about
   (100,100) 200x100 and about 20000 selected pixels.
9. `action_trigger` `deselect`, then `edit_undo`: the selection and undo
   index change accordingly.
10. Repeat 5 with another application's window in front of Solstice; record
    whether the stroke works without focus.
11. Close Solstice during a real-time stroke of a few seconds: no crash.
12. `curl` without the token gets 401; with `-H "Origin: http://example.com"`
    gets 403.

Results, Linux (2026-10-26, Ubuntu 26.04, Qt 6.10, `xcb` on Xvfb without a
window manager, scratch `SOLSTICE_PROFILE_ROOT`, branch
`claude/test-control-linux`):

| Step | Result |
| --- | --- |
| 1 | Pass: no log line; nothing listens on 8765 (`ss -ltn`). |
| 2 | Pass: "must have at least 16 characters; not started"; nothing listens. |
| 3 | Pass: endpoint logged, listens on `127.0.0.1` only; eight tools listed; `"document": null`. |
| 4 | Pass: 800x600 RGBA; canvas `KisOpenGLCanvas2` 1266x1529. |
| 5 | Pass: undo 1 "Freehand Brush Stroke", bounds (80,80) 340x240, press accepted; the canvas had no focus. |
| 6 | Pass after the hover fix: the first pen stroke on the canvas paints along the whole line, width and opacity growing with pressure. Before it, that stroke painted a dot (later pen strokes were fine). `pressAccepted`/`releaseAccepted` are `false` on Linux by design (see limitations). |
| 7 | Pass: undo 3, bounds extended by the mouse line. |
| 8 | Pass after the spontaneous fix: "Select Rectangle", bounds (100,100) 200x100, 20000 pixels. Before it, the tool showed the 200x100 drag and cancelled it on release. |
| 9 | Pass: `deselect` adds "Deselect" and clears it; `edit_undo` restores the 200x100 selection. |
| 10 | Limitation: with another application's window holding X focus, a synthetic stroke is accepted but paints nothing (undo unchanged). With no application focused, or Solstice focused, strokes paint. Same before and after the fixes. |
| 11 | Pass: Ctrl+Q during a 4 s real-time stroke closes Solstice (exit 0); the injector reports "The target widget was destroyed during the stroke". With an unsaved change (run on the build before the fixes), the save prompt appears mid-stroke and "No" exits cleanly too. |
| 12 | Pass: 401 without or with a wrong token, 403 for a foreign Origin or Host, 405 for GET, 200 for a valid ping; the token is not in the log. |

A read right after `wait_idle` once returned an empty selection after "Select
Rectangle" (1 in 25 runs) when `wait_idle` returned on its first check; with
the three-poll settle it did not recur in 75 runs.

Results, Windows (2026-10-27, Windows 11 25H2, Qt 6.8, scratch
`SOLSTICE_PROFILE_ROOT` under `%LOCALAPPDATA%\Temp`, Japanese UI, Solstice
started from `_install`, MCP calls from a Python client):

| Step | Result |
| --- | --- |
| 1 | Pass: no log line; nothing listens on 8765 (`netstat -ano`). |
| 2 | Pass: "must have at least 16 characters; not started"; nothing listens; the token is not in the log. |
| 3 | Pass: endpoint logged, listens on `127.0.0.1` only; eight tools listed; `"document": null`. |
| 4 | Pass: 800x600 RGBA; canvas `KisOpenGLCanvas2` 1370x1260. |
| 5 | Pass: undo 1 "Freehand Brush Stroke", bounds (80,80) 340x240, press accepted. |
| 6 | Pass: the first pen stroke on the canvas paints along the whole line, width and opacity growing with pressure. `pressAccepted`/`releaseAccepted` are `true` on Windows. |
| 7 | Pass: undo 3, bounds extended by the mouse line. |
| 8 | Pass after the `wait_idle` fix: "Select Rectangle", bounds (100,100) 200x100, 20000 pixels. Before it, the check passed only with a pause before the read; back-to-back calls read an active, empty selection or a busy image (see below). |
| 9 | Pass: `deselect` adds "Deselect" and clears it; `edit_undo` restores the 200x100 selection. |
| 10 | Pass, unlike Linux: with another window in the foreground (`windowActive` and `hasFocus` false), mouse and pen strokes paint (undo, bounds and hash change). |
| 11 | Pass: closing the window 1.5 s into a 4 s real-time stroke with an unsaved change shows the save prompt while the stroke goes on (all 81 events sent); "No" exits with 0. With no unsaved change, Solstice exits 0.4 s after the close request (exit 0); the HTTP call gets no response (the connection closes) instead of the "target widget was destroyed" error seen on Linux. No crash either way. |
| 12 | Pass: 401 without or with a wrong token, 403 for a foreign Origin or Host, 405 for GET, 200 for a valid ping. |

The selection tools default to vector selections, whose pixels Krita renders
from timers that `KisImage::isIdle()` does not report
([pitfall](wiki/pitfalls/synthetic-canvas-input.md)). With the three-poll
settle, a read right after `wait_idle` was correct in 1 of 25 back-to-back
selections (2 of 15 in a second series); the selection was always right
0.5 s later. With the 600 ms settle: 75 of 75 correct, no busy reads;
`wait_idle` then takes 0.6-1.1 s while such a selection exists and still
about 40 ms without one.

Results, Linux re-run (2026-10-27, Ubuntu 26.04, Qt 6.10, `xcb` on Xvfb
without a window manager, fresh scratch `SOLSTICE_PROFILE_ROOT` and `HOME`,
branch `claude/test-control-linux` at `a83b58884c`):

| Step | Result |
| --- | --- |
| 1-2 | Pass, as on 2026-10-26. |
| 3 | Pass: endpoint logged, listens on `127.0.0.1` only; `"document": null`. |
| 4 | Pass: 800x600 RGBA; canvas `KisOpenGLCanvas2` 1266x1529. |
| 5 | Pass: undo 1 "Freehand Brush Stroke", bounds (80,80) 340x240. |
| 6 | Pass: the first pen stroke on the canvas paints the whole line (bounds to x 718); accepted flags `false` as expected on Linux. |
| 7 | Pass: undo 3. |
| 8 | Pass: "Select Rectangle", bounds (100,100) 200x100, 20000 pixels, read right after `wait_idle`. |
| 9 | Pass: `deselect` clears it; `edit_undo` restores it. |
| 10 | Limitation unchanged: with xclock holding X focus, the stroke is accepted but paints nothing (undo 0). Investigated and fixed afterwards; see below. |
| 11 | Pass: Ctrl+Q 1.5 s into a 4 s real-time stroke (no unsaved change) closes Solstice with exit 0; the injector reports "The target widget was destroyed during the stroke" after 72 events. No crash. |
| 12 | Pass: 401 without the token, 403 for a foreign Origin, 200 for a valid ping; the token is not in the log. |

Back-to-back reads (new document, brush stroke, rectangle selection,
`wait_idle`, `query_state`): 75 of 75 correct, no empty and no busy reads.
`wait_idle` after the selection grows with the number of open documents, as
measured in one session that adds a document per round:

| Open documents | `wait_idle` after the selection |
| --- | --- |
| 1-4 | 600-617 ms |
| 5-7 | 721-775 ms |
| 8-11 | 886-958 ms |
| 12 | 1180-1254 ms |
| up to 75 | median 6.1 s, maximum 10.5 s (past the 10 s default timeout) |

A second `wait_idle` right after the first, with nothing new queued, takes
as long, and `wait_idle` after a brush stroke (no selection) stays at 40 ms.
The explanation first assumed here (the image going busy and restarting the
31-poll count) was wrong; see the investigation below.

The slowdown, investigated 2026-10-27 with temporary instrumentation of
`wait_idle` (polls, busy polls, gaps between polls):

- The image never went busy (0 busy polls in every call). The 20 ms polls
  were stretched: the longest gap grew from 20 ms (20 documents without
  selections) to 60 ms (one selection), 172 ms (16 selections in 36
  documents) and about 300 ms. Documents without selections added no load.
- Stack samples of the GUI thread (gdb, 25 samples) were all in
  `QWidgetRepaintManager::paintAndFlush`, mostly `KisOpenGLCanvas2::paintGL`
  and framebuffer blits (software OpenGL under Xvfb).
- `KisSelectionDecoration` runs a 150 ms "marching ants" timer in every view
  with an active selection and repaints the canvas on each tick. Background
  documents in the tabbed document area are covered, not hidden
  (`isVisible()` stays true), so they keep repainting. A temporary check that
  skipped the tick when `visibleRegion()` was empty brought 36 documents with
  selections from 5.4 s to 0.9 s (longest gap 73 ms); not kept (a change to
  core behavior, for the user to decide).
- Fix in test control: the 600 ms are measured with a clock instead of 31
  polls, plus twice the longest poll gap (the selection's own timers run on
  the same slowed event loop). Worst case, core unchanged and documents with
  selections accumulating: 40 of 40 reads correct; `wait_idle` after the
  selection 683 ms with 5 documents (gap 41 ms), 1006 ms with 25 (179 ms),
  1246 ms with 40 (296 ms). The whole checklist passes again.

Step 10 on Linux, investigated 2026-10-27 with `DEBUG_MATCHER` traces of
`KisShortcutMatcher` (a temporary local build): the failing strokes reached
`buttonPressed()` but started no action, because `prepareReadyShortcuts()`
returns nothing while `actionsSuppressed()` is true, which it is whenever
`cursorEntered` is false. The canvas gets a `Leave` when another window
(xclock) is mapped over the pointer, and nothing sends an `Enter` again
until the pointer moves or Solstice gets focus (`CanvasSwitcher` sends a
synthetic `Enter` on `FocusIn`). Focus itself is not the cause: with xclock
focused but not covering the pointer, or covering it while Solstice had
focus, strokes painted. On Windows the foreground window was not over the
pointer, so step 10 passed there. Fix: the injector sends a spontaneous
`QEnterEvent` before each stroke. After it, with xclock covering the canvas
and holding focus, mouse and pen strokes paint in full (5 of 5 rounds), and
the whole checklist passes again on Linux, including step 11 with a save
prompt during the stroke (202 events sent, "No" exits 0).

### Windows, phases 1-4 (2026-10-28)

Windows 11 25H2, 150 % display scaling (3840x2160), Qt 6.8, NVIDIA RTX PRO
6000 Blackwell (driver 596.86), local `RelWithDebInfo` build without
`HIDE_SAFE_ASSERTS` from `86c7fe214a`, installed in `_install`; the user's
desktop was in use, with Solstice behind another application.

| Check | Result |
| --- | --- |
| `ctest -R testcontrol` | 6 of 7 pass. `TestControlPathsTest` fails only `testSymbolicLinkOutOfRoot`: `QFile::link()` writes a `.lnk` shortcut, which `canonicalFilePath()` does not follow. |
| Step 10 with the `Enter` change | Pass: with a topmost window covering Solstice and holding focus (`windowActive` false), three rectangle drags each selected 200x100 and a brush stroke painted. |
| 26 scenarios, one runner call each, against a Solstice started with a scratch profile used since 2026-10-27 (canvas 631x744, GPU engine on, English, `Solstice/GpuEngineConvertDocuments=2`) | 25 pass; `pressure-stroke` unrecorded. The six selection scenarios that failed in the first pass passed when rerun (see the canvas row). |
| `run_scenarios.py --launch` with all 26 (GPU engine off, `KRITA_NO_ASSERT_MSG=1`) | 19 pass, 1 unrecorded, 6 fail: `rect-select-fill`, `contiguous-select`, `ellipse-select`, `outline-select`, `selection-modifiers` (drags end early, for example width 114 instead of 200) and `color-label-controls` (image busy at `query_layers`). |
| `paint_trace_series.py --launch --modes cpu projection brush` | Stops at the first run: "The visible image area 730x924 is too small for the stroke set". |

Findings:

- **A drag outside the canvas scrolls the view (2026-11-18).** With the
  228 px canvas, a synthesized drag whose points lie outside the canvas
  widget starts the tool proxy's autoscroll about 100 ms after the press.
  The remaining points keep the widget positions computed for the old
  scroll position, so they arrive at other image coordinates (a vertical
  drag at image x 360 continued at x 191). Tools that add up a drag in
  image pixels then do something else than the scenario says. Call
  `view_reset` before such a drag and keep it inside the visible part
  (image x 286 to 514 for an 800 px document), or ask for a larger
  window in a scratch run (`view_reset` with 1920x1080).
- **Fresh profile, narrow canvas.** With a new profile's default dockers,
  `view_reset` (window 1280x900) leaves a canvas 228 px wide; image
  coordinates beyond it miss the canvas (19 of a drag's 24 points), so
  selections end early. The series asks for 1920x1080 and still gets a
  730x924 visible area. Neither `QT_ENABLE_HIGHDPI_SCALING=0` nor
  `QT_SCALE_FACTOR=0.6667` helps (the latter gives 99 px heights). The
  scratch profile used since 2026-10-27 has a 631 px canvas at the same
  window size.
- **GPU conversion prompt.** A fresh profile on a machine where the GPU
  engine is usable asks whether to convert an opened 8-bit file
  (`lazy-fast-export` step 9 opens a PNG). The modal box blocks the call
  queue: every later call times out. `Solstice/GpuEngineConvertDocuments=2`
  (Keep) in the profile, or `KRITA_GPU_PROJECTION=0`, avoids it.
- **Safe assert in Lazy Tools.** `create_selection_mask_alternative`
  (`lazy-selection-masks` step 7) raises `!m_d->parent || !parent` in
  `KisPaintDevice::setParentNode()` (`kis_paint_device.cc`) once or twice
  per run. Release packages hide safe asserts; a development build shows a
  modal dialog, which stops a `--launch` run because the runner does not set
  `KRITA_NO_ASSERT_MSG`. Not caused by test control; recorded in
  [Lazy Tools](lazy-tools.md#status-and-locations).
- **Two-point strokes.** An `input_stroke` with exactly two points (press,
  one move, release) paints only the dab at the end, with the mouse and with
  the pen; three or more points paint the whole line. Not checked on Linux.
- **Running the tools on Windows.** `--launch` needs the `env.bat`
  environment (otherwise 0xC0000135, a missing DLL), empty folders in
  `SOLSTICE_LEGACY_CONFIG_DIR` and `SOLSTICE_LEGACY_RESOURCE_DIR` on a
  machine with a Krita profile (otherwise the import prompt waits), and
  `KRITA_NO_ASSERT_MSG=1` with a development build. `--all` also finds the
  scenarios of Git worktrees under `.claude/worktrees/`.
- A scratch profile's `klanguageoverridesrc` needs `solstice=` as well as
  `krita=`; with only `krita=en_US` the UI followed the system language
  (Japanese), and scenarios that click buttons by text failed.

### Busy reads after wait_idle (2026-11-18)

Found while running several scenarios in one instance: a read right after
`wait_idle` sometimes failed with "The image is busy; call wait_idle first"
(`query_state`, `query_pixels`; `color-label-controls` had failed the same
way at `query_layers` on 2026-10-28). Windows 11 25H2, CPU engine
(`KRITA_GPU_PROJECTION=0`), `--launch` with a fresh scratch profile,
development build of `88da60c8f2`.

Reproduction, one instance, per round: `document_close` (all),
`document_new` 800x600, `view_reset`, `action_trigger add_new_paint_layer`,
`wait_idle`, then `query_state` or `query_pixels` (alternating), from a
scratch Python driver built on the runner's `Launched` and `Client`.

| Build | Driver rounds with a busy first read | Scenario runs failing on a busy read |
| --- | --- | --- |
| Before | 2 of 5, 5 of 40, 4 of 60 | 4 of 40 (ten runs each of `color-label-controls`, `through-layer-eraser`, `lazy-rename-layer`, `brush-stroke-undo`; all four in `color-label-controls`, at `query_layers`) |
| With the lock wait | 0 of 60, and 0 of 80 with `add_new_shape_layer` and `query_pixels` on the projection; four reads waited 19-22 ms (`lockWaitMs`) | 0 of 40 |

In the failing rounds the image was busy 1-16 ms after `wait_idle` returned
and free again 28-40 ms after it. Rounds in which `wait_idle` itself took
80-100 ms instead of 40 ms never failed: there the same busy period fell
inside the wait.

Cause, confirmed with lldb attached to the scratch instance (a breakpoint
with a backtrace on `KisImage::startStroke()` and on the two failure
replies, 16 rounds, 3 busy reads): in every round the next strokes after the
layer's own (`KisNodeCommandsAdapter::addNodeAsync()`) were two idle tasks
started by `KisIdleTasksManager::slotImageIsIdle()`, the first from the
`KisIdleWatcher` timer and the second when the first finished; each busy
read came right after that pair started, and nothing else started a stroke
on the image in between. `KisIdleTasksManager` waits for
`KisImage::isIdle()` like `wait_idle` does: one 50 ms tick after a no-delay
trigger (`setImage()` for a new view, `addIdleTask()` by a docker), which a
change does not postpone, or a 50 ms compressor and five 50 ms ticks after a
change. `wait_idle` returns after three polls 20 ms apart, so the tasks
start just after it, and `tryBarrierLock()` fails while their strokes are
queued or running. The idle tasks only read the image, so a read that waits
for them sees the same pixels.

Fix: the reads wait for the lock (see **Reads** under
[Architecture and lifecycle](#architecture-and-lifecycle)). `wait_idle` is
unchanged.

`run_scenarios.py --all --launch`, same machine and day
(`KRITA_NO_ASSERT_MSG=1`; the log's only asserts were the known Lazy Tools
one): before, 20 pass, 1 unrecorded, 7 fail; with the change, 21 pass, 1
unrecorded, 6 fail. The six fail both ways and are not busy reads:
`rect-select-fill`, `contiguous-select`, `ellipse-select`, `outline-select`
and `selection-modifiers` (the narrow canvas of a fresh profile, see
[Windows, phases 1-4](#windows-phases-1-4-2026-10-28)), and
`quick-access-brush-item` (step 7 `brush_set`: `eraser` false, expected
true; not investigated). The seventh was `color-label-controls`, busy at
`query_layers`.

## Scenarios (format version 1)

A scenario is a JSON file next to the covered feature's tests (user
decision): the steps are tool calls, each with optional expectations and
saved values. The [scenario runner](#scenario-runner) replays them without an
LLM; an LLM or a person can also replay one step by step through the endpoint.

```json
{
  "format": "solstice-test-control-scenario",
  "version": 1,
  "name": "brush-stroke-undo",
  "description": "What the scenario shows.",
  "covers": "What it exercises.",
  "steps": [
    {"call": "query_pixels", "save": {"emptyLayer": "sha256"}},
    {"call": "input_stroke", "args": {"points": [{"x": 100, "y": 150}]}},
    {"call": "wait_idle"},
    {"call": "query_state", "expect": {"undo.count": 1, "undo.lastCommand": "Freehand Brush Stroke"}},
    {"call": "query_pixels", "expect": {"sha256": {"notEquals": "$emptyLayer"}, "nonTransparentPixels": {"min": 10000}}}
  ]
}
```

- `call` and `args`: a tool and its arguments. A step fails if the tool
  returns an error, unless it has `"expectError": true`. In `args`, a string
  `"$name"` is replaced by a saved value and `"@path"` by the base64 content
  of that file (relative to the scenario).
- `expect`: dotted paths into the tool's structured result (list items by
  index). A plain value must be equal; an object with `equals`, `notEquals`,
  `min` and/or `max` compares accordingly. A string starting with `$` names a
  saved value. `{"recorded": "<key>"}` compares with the value recorded for
  this platform (below).
- `save`: stores result values under names for later steps; a missing value
  fails the step.
- `"reference": "@ref:<name>"` in `query_pixels` arguments compares the
  rectangle with the reference image recorded for this platform, within
  `maxChannelDiff` and `maxMismatchPixels`; expect `reference.matches`.
- Prefer state (undo, bounds, counts) and values saved earlier in the same run
  (a hash before and after) over absolute hashes, which can differ between
  platforms and builds. Every step that changes the image is followed by
  `wait_idle`; scenarios end with `document_close`.

| Scenario | Shows |
| --- | --- |
| `plugins/paintops/defaultpaintops/brush/tests/scenarios/brush-stroke-undo.json` | A Basic-5 mouse stroke paints black pixels within the expected bounds; undo restores the empty layer's hash; redo restores the painted hash |
| `libs/ui/tests/scenarios/rect-select-fill.json` | A mouse-drawn 200x100 selection (vector) is exact; Fill with Foreground Color fills exactly those 20000 pixels red; deselect |
| `plugins/paintops/defaultpaintops/brush/tests/scenarios/eraser-stroke.json` | On a layer filled blue, a 40 px eraser-mode stroke leaves no pixel under its center line and none touched far from it; undo restores the filled hash |
| `plugins/tools/basictools/tests/scenarios/through-layer-eraser.json` | The Through-Layer Eraser Tool erases every visible layer in one undo step and leaves a hidden layer; with Selected layers only it erases the selected layers and leaves the others |
| `plugins/paintops/defaultpaintops/brush/tests/scenarios/pressure-stroke.json` | A pen stroke with pressure rising from 0.1 to 1.0 stays thin at its start and wide at its end, and matches its recorded reference image (tolerance 8 per channel, 200 pixels) and exact hash (`pressure-stroke.expected.json`, `pressure-stroke.refs/linux-cpu/`) |
| `plugins/tools/selectiontools/tests/scenarios/ellipse-select.json` | A 200x100 drag with the elliptical selection tool gives bounds of exactly 200x100 and 15600-16100 selected pixels (the inscribed ellipse, about 15708); undo removes it |
| `plugins/tools/selectiontools/tests/scenarios/polygon-select.json` | Polygonal selection: a square closed by clicking its first point again selects 40000 pixels; a triangle finished with a double click selects 19800-20400 |
| `plugins/tools/selectiontools/tests/scenarios/outline-select.json` | A freehand (outline) path around a 200x200 square selects exactly 40000 pixels |
| `plugins/tools/selectiontools/tests/scenarios/contiguous-select.json` | On a layer with one filled 200x100 rectangle, a contiguous selection click inside selects its 20000 pixels and a click outside selects the other 460000 |
| `plugins/tools/selectiontools/tests/scenarios/selection-modifiers.json` | With A (100,100) 200x100 selected, B (200,150) 200x100 drawn with Shift adds (35000 pixels), Alt subtracts (15000), Shift+Alt intersects (5000), Ctrl+Alt takes the symmetric difference (30000) and Ctrl replaces (20000, bounds of B); undo returns to A each time |
| `plugins/tools/tool_transform2/tests/scenarios/transform-move.json` | A free transform drag inside the content (off the pivot) and Apply add one "Transform" step and move the bounds by the drag; undo restores the original hash; after `tool_activate` restarts the tool, a second drag applied with Return moves it again |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-pin-drag.json` | Puppet Warp on a bar: Free then Puppet mode (so the lock state is known), three pins in Draw mode, Lock Points; dragging the right pin up bends the bar's right end, while the area at the untouched left pin keeps its hash |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-unlock-identity.json` | Rotating a locked pin by its ring deforms the bar; Unlock Points resets positions and rotations, and Apply leaves the original hash |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-reset.json` | After a pin drag, the Reset button restores the source; Apply leaves the original hash |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-show-mesh.json` | The same pin drag gives the same hash with Show mesh on, off and on again |
| `plugins/tools/tool_transform2/tests/scenarios/transform-quick-release.json` | A free transform drag of 50 moves sent back to back, released at once, ends exactly 100 px right and 50 px down, with the mouse and (after a pen click switches the canvas to the pen's tool instances) with the pen; it checks that `KisInputManager` delivers the move its compression holds before a release. The rectangle is drawn in the default window and the drags run in a 640x480 one, where repaints are short enough for moves to arrive within the 10 ms compression. On a build without the fix it failed 10 of 10 runs |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-quick-apply.json` | A Puppet Warp pin drag with a pause before the release and Apply clicked afterwards sets the reference pixels; then five times the same drag whose last move comes 5 ms after the one before, released at once and applied with Return in the same call (`keyAfterRelease`), must give the same pixels. It checks that Apply flushes the strategy's 40 ms recalculation; without that fix about one quick pass in three applied the previous position, and the scenario failed 9 of 10 runs |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-mixed-devices.json` | Puppet pins placed with mouse clicks and dragged with the pen, in two transforms: the second transform's first mouse click used to crash on a stale pin index, and its result must equal a mouse-only reference (the first mixed transform deforms differently because the canvas switches to the pen's tool instances; not checked) |
| `plugins/tools/tool_transform2/tests/scenarios/puppet-pin-delete.json` | Deleting the right of three pins with Ctrl+Alt-click, and with a plain click while "Click pin" is "Delete pin", each give the same result as placing only the two other pins |

| `plugins/dockers/layerdocker/tests/scenarios/color-label-controls.json` | Lazy Tools label control: labels the active layer only, then a group without its child, then two selected layers; the visibility control toggles every layer with that label, inside groups too, each time it is chosen |
| `libs/ui/tests/scenarios/lazy-selection-masks.json` | Create Selection Mask Alternative stores the selection in the hidden `Selection_Mask_Group` and deselects; two undos restore the selection and remove the mask, two redos bring both back; the Selection Masks popup restores the saved selection (same hash and bounds) |
| `libs/ui/tests/scenarios/lazy-foreground-slots.json` | The nine Set Foreground Color actions set their default colors, each channel within 3 (slot 7 `#5badda` reads `#5baddc` on Linux after the conversion to the canvas color space) |
| `libs/ui/tests/scenarios/lazy-rename-layer.json` | Rename Alternative with a typed name and color renames and labels only the active layer, as one "Node Rename" step; undo restores the name; with Save checked the name becomes a preset button that renames and labels another layer |
| `libs/ui/tests/scenarios/lazy-fast-export.json` | Fast Image Export of a document opened from the test root: a typed name exports the same pixels next to it; an invalid name and Export Region without a selection warn; Export Region writes exactly the selected 200x100 area; JPEG keeps the size; the document keeps its file name and modified state |
| `libs/ui/tests/scenarios/lazy-fast-export-presets.json` | Fast Image Export saved exports: two added from the form (a PNG, then a JPEG by editing the second) run with Run All Saved Exports and no dialog; the PNG has the document's pixels, the JPEG its size; the PNG document keeps its file and stays unmodified |
| `plugins/dockers/quickaccess/tests/scenarios/quick-access-brush-item.json` | Add Current Brush puts the preset on the palette; clicking the item selects it again |
| `plugins/dockers/quickaccess/tests/scenarios/quick-adjust-controls.json` | Quick Brush Adjustments: size, opacity, flow and blending mode reach the brush; the reload button restores the saved preset; eraser and preserve alpha toggle; layer opacity and blending mode change the layer as undoable steps |
| `plugins/dockers/quickaccess/tests/scenarios/huesvc-values.json` | HueSVC's V, S, H and R, B, G rows set the foreground color (`#ffffff`, `#ff0000`, `#00ff00`, `#00ffff`, `#80ffff`, `#8000ff`) |

Scenario texts (undo command names, button and combo texts) are English.
`--launch` sets the scratch profile's UI language to English; against a
Solstice running in another language, compare by object name and state, or
expect the text checks to fail.

### Selection border movement

[selection-border-release.json](../../plugins/tools/selectiontools/tests/scenarios/selection-border-release.json)
draws and fills a rectangle, moves its border by (60, 40) in one mouse
move, checks undo and redo, then moves it back with a pen. Both drags
release immediately. Compare selection bounds and hashes as well as the
paint layer hash. A `Move` undo entry alone also appeared on a failed drag.

In [KisToolSelectBase](../../libs/ui/tool/kis_tool_select_base.h),
`continuePrimaryAction()` queues absolute offsets from the press.
`MoveStrokeStrategy` can defer applying them for 30 ms or while the image
has updates running. Queue `KisAsynchronousStrokeUpdateHelper::UpdateData(true)`
after the last move and before `endStroke()` so the worker applies any
pending offset before it records undo. No new offset is needed on release,
which can also be a synthetic event on focus loss.

Rebuild and install `kritaselectiontools` and `kritavisionml` after editing
this template. For a manual check, try short and slow border drags in both
vector and pixel modes, then hold Ctrl before pressing on the border to
replace the rectangle with default shortcuts.

Windows 11, 2026-12-14, Qt 6.8, CPU engine, fresh profile. Before the fix
the scenario failed at step 12, with the origin still at (20, 20) after
a drag to (80, 60). It passed three times after the fix. In a separate
two-layer check all 24 border drags reached the requested offset across
both selection modes, simulated mouse and pen, and one, five and twenty
moves per drag. The active layer and projection hashes stayed unchanged.
Physical tablet input remains unverified.

### Recorded values and reference images

Expectations that only hold on one platform and engine are recorded next to
the scenario, per platform key `<os>-<cpu|gpu>` (`linux-cpu`, `windows-gpu`;
`gpu` when `KRITA_GPU_PROJECTION` or `KRITA_GPU_BRUSH` is set in Solstice's
environment, as `session_info` reports):

- `<name>.expected.json` (format `solstice-test-control-expected`, version 1):
  `values.<key>.<platform key>`, for `{"recorded": "<key>"}` expectations;
- `<name>.refs/<platform key>/<reference>.png`: 8-bit sRGB images at the
  rectangle's size, for `"@ref:<reference>"` arguments, compared in the plugin
  (`TestControlImageCompare`: largest channel difference per pixel, fully
  transparent pixels equal whatever their color).

`run_scenarios.py --record` writes both for the current platform key; review
them like code. A run on a key with nothing recorded passes the step as
`unrecorded`, or fails it with `--strict`.

## Scenario runner

`dev-tools/test-control/run_scenarios.py` (Python 3.8+, standard library only;
a developer tool, not an application feature) replays scenarios against the
endpoint and writes a report:

```bat
rem Solstice already running with test control (port and token from the environment)
python dev-tools\test-control\run_scenarios.py --all --report report.json
rem or let the runner start and quit a scratch instance
python dev-tools\test-control\run_scenarios.py --all --strict --launch <krita-dev-root>\_install\bin\solstice.exe
```

| Option | Effect |
| --- | --- |
| `SCENARIO ...`, `--all` | Files to run; `--all` finds every `*/tests/scenarios/*.json` outside `_build`; `--list` only lists them |
| `--port`, `--token` | Endpoint; default `SOLSTICE_TEST_CONTROL_PORT` (8765) and `SOLSTICE_TEST_CONTROL_TOKEN` |
| `--launch EXE` | Starts that executable with a temporary profile, test root, port and token, waits for `session_info` (`--launch-timeout`, 180 s), and at the end closes every document, triggers `file_quit` and removes the temporary directory |
| `--record` | Stores recorded values and references for the current platform key instead of comparing them |
| `--strict` | Unrecorded values and references fail |
| `--fail-fast` | Stops a scenario at its first failing step (a tool error always stops it) |
| `--language CODE` | With `--launch`, the UI language of the scratch profile (`klanguageoverridesrc`, as Settings > Switch Application Language writes it; default `en_US`); `system` writes nothing. The runner warns when `session_info` reports a UI language that is not English |
| `--report FILE` | JSON report (format `solstice-test-control-report`, version 1): Solstice and platform, UI languages, platform key, per scenario and step the status (`pass`, `unrecorded`, `fail`, `error`), problems and durations, totals |

Every scenario starts and ends with `document_close` (all). Exit status: 0
when every scenario passed (`unrecorded` counts as passed unless `--strict`),
1 when one failed, 2 for a usage, scenario-file or connection error. The
runner's tests (`dev-tools/test-control/test_run_scenarios.py`, ctest
`plugins-extensions-testcontrol-RunScenariosTest`) use a fake endpoint.

`--launch` cannot dismiss dialogs: on a machine without a usable GPU, Vision
ML's "no suitable device" box blocks the start until someone closes it.
Close it with a mouse click, not a synthesized key: on Linux, `xdotool key
--window` (`XSendEvent`) left Return reported as held, and Solstice then saw
auto-repeated Return presses that ended every polygonal selection after its
first click ([pitfall](wiki/pitfalls/synthetic-canvas-input.md)).

On Windows, on a machine that has a Krita profile, every `--launch` asks
"Krita settings and resources were found. Do you want to use them in
Solstice?": the scratch profile is new, and the first-start question is a
native message box before Qt starts
([Settings location](settings-location.md#first-start-and-import-state-machine)).
Someone has to press No each time (found 2026-11-13, when the user was asked
again and again by an agent's runs). Point the legacy lookup at empty
folders before starting the runner, which passes its environment on:
`SOLSTICE_LEGACY_CONFIG_DIR` and `SOLSTICE_LEGACY_RESOURCE_DIR`. The
development build also needs `env.bat` and the Python environment, and
`solstice.com` rather than `solstice.exe` for its output
(`build-tools/paint-trace/run.cmd`).

The `LANGUAGE` environment variable does not choose Solstice's UI language;
the language override file does, otherwise the system locale.

## Paint trace series

`dev-tools/test-control/paint_trace_series.py` (phase 4 of the
[plan](ui-automation-plan.md); Python standard library) replays the stroke set
of the paint trace [controlled capture protocol](paint-trace-baseline-runs.md)
with synthetic input and summarizes the traces:

```bat
python dev-tools\test-control\paint_trace_series.py --launch <krita-dev-root>\_install\bin\solstice.exe --out <new folder>
python dev-tools\test-control\paint_trace_series.py --launch ... --out <new folder> --modes cpu projection brush
python dev-tools\test-control\paint_trace_series.py --launch ... --out <new folder> --overhead
```

- Each run is a fresh process started like `run_scenarios.py --launch`
  (scratch profile, English UI) with `KRITA_PAINT_TRACE=<run folder>/trace`,
  `KRITA_GPU_VALIDATION=0` and the mode's switches: `cpu` 0/0, `projection`
  1/0, `brush` 1/1 (`KRITA_GPU_PROJECTION`/`KRITA_GPU_BRUSH`), as
  `build-tools/paint-trace/run.cmd`. Without `--modes`, three rounds in the
  baseline's rotation (cpu, projection, brush; projection, brush, cpu; brush,
  cpu, projection); `--modes` runs the given modes once (a feasibility pass).
- Per run: an RGBA F32 2480x3508 document (`document_new`: one transparent
  paint layer, white canvas color), `view_reset` 1920x1080, `b) Basic-4 Flow
  Opacity` at opacity 1, black. Then 64 px Build-up, 64 px Wash, 256 px
  Build-up and 256 px Wash, each one warm-up and three measured strokes:
  tablet, pressure 1, 25 points 12 ms apart (288 ms), 180 px long (shorter if
  the visible area is narrow), one row per condition and strokes 256 px apart
  inside the visible image area, `wait_idle` and 0.5 s after each. Painting
  mode and size are set with `brush_set` before each stroke. It checks 16
  undo steps, quits normally (the trace is written at exit) and keeps the
  trace, `solstice.log`, `strokes.json` and `summary.json` per run.
- Checks per run: no dropped events, 16 traced strokes whose recorded
  conditions (size, `incremental`, preset) match the played order. Warm-ups
  are the first stroke of each condition, by order. A run with a problem is
  kept but left out of the aggregate.
- Aggregate (`series.json`, and a table on stdout), as the baseline: per
  process and condition, the median of the three measured stroke medians
  (`command_presentation_timing`, Qt input receipt to the last required
  command swap) and of their p95 values; per mode and condition, the median
  and range of the process values, and the timed inputs. `series.json` also
  holds the source revision, SHA-256 of the installed binaries (the series
  stops if they change), each run's GPU device (`gpuEngine`) and its summed
  execution path records.
- Every run also times the strokes without the trace, from `canvas_frames`
  (started after `document_new`) and the input results' `pressedAtMs` and
  `releasedAtMs`: per stroke the time from the release to the last frame
  presented after it (`releaseToLastFrameMs`, the stroke's final pixels on
  screen), the frames while the pen was down and their median interval, and
  the held time (release minus press; above the scheduled 338 ms when the
  GUI thread delays the injector). Per run, the CPU time (`session_info`
  `process`, user plus system, all threads) and wall time from before the
  first stroke to after the last. A stroke whose frames had not been quiet
  for 200 ms when read, or with no frame after the release, is a problem.
- `--overhead`: each mode runs once with and once without
  `KRITA_PAINT_TRACE` per round, in the order off/on, on/off, off/on (18
  processes for three rounds; run folders without the trace end in
  `-notrace`). `series.json` `overhead` and the second table: per condition,
  mode and trace state the median and range of the process medians of
  `releaseToLastFrameMs`, and the CPU time per mode and state, with the
  difference of the medians. Runs with the trace also get the normal trace
  aggregate.
- The output folder must be new or empty: a series is never appended to, as
  the baseline sheet requires.

The synthetic series differs from the hand-drawn series by design: identical
strokes in every process, constant pressure, no tablet driver, and a test
display. Never pool the two. On a machine where Vision ML shows its startup
warning, close it in every process (the runner cannot).

## Known limitations and pending work

- Windows (2026-10-28, [details](#windows-phases-1-4-2026-10-28)), pending:
  `view_reset` does not guarantee a canvas large enough for the scenarios
  and the paint trace series in a fresh profile; `--launch` should keep the
  GPU conversion prompt and safe-assert dialogs from blocking the call queue
  (profile setting, `KRITA_NO_ASSERT_MSG`), ignore `.claude/worktrees/`, and
  document the `env.bat` and legacy-folder requirements; two-point strokes
  paint only their last dab; `testSymbolicLinkOutOfRoot` should skip when
  `QFile::link()` made no symbolic link; no `windows-*` values are recorded.
- Releases and compressed moves (2026-10-27): `KisInputManager` compresses
  moves for tools that do not ask for high-resolution input
  (`KisTool::primaryActionSupportsHiResEvents()` is false by default; the
  freehand tools say true) and delivers the latest one from a 10 ms
  compressor. A mouse or tablet release went to the shortcut matcher without
  delivering a held move, so a release right after fast movement ended the
  action short. Fixed in `KisInputManager` (`Private::flushCompressedMove()`
  before `buttonReleased()`, Krita behavior until then). On Linux, back-to-back
  free transform drags (50 moves, a 640x480 window, release at once) ended
  4-46 px short of 100 px in at least 29 of 30 runs per device without the
  fix, and exactly on target in 30 of 30 with it, mouse and pen alike;
  `transform-quick-release` keeps it covered. Touch end has the same pattern
  and is unchanged: test control cannot send touch events.
- The Transform Tool applied a stale drag position (found and fixed
  2026-10-27, Krita behavior): in Warp, Cage, Puppet and Mesh mode the
  strategy's `recalculateSignalCompressor` (40 ms) sends the new arguments to
  the transform stroke, and `KisToolTransform::endStroke()` added the current
  arguments only for the overlay preview style, so Apply within 40 ms of the
  last move applied the position before it. This, not the release, made
  `puppet-show-mesh` fail at random (2 of 8 runs, the pin 5 or 10 px short):
  a gdb trace showed all 20 moves and the release reaching the strategy at
  the final position. `endStroke()` now calls the strategy's
  `flushPendingRecalculation()` first (Warp, which also serves Cage and
  Puppet, and Mesh run a recalculation their compressor still owes). Puppet
  drags released at once: before, 5 of 60 (realtime) and 4 of 30 per device
  (back to back) applied an older position; after, 60 of 60 and 30 of 30
  for mouse and pen, all with identical pixels. `puppet-quick-apply` covers
  it (9 of 10 runs failed without the fix, 10 of 10 pass with it).
- Two crashes found while checking that, both fixed 2026-10-27.
  Puppet pins placed with the mouse and then dragged with the pen: the pen's
  first event switches the canvas to other tool instances
  (`KoToolManager::switchInputDevice`), the mouse strategy kept `OVER_POINT`
  and pin index 2 from placing the third pin, the next transform started
  with no pins, and its first mouse press came without a hover move (the
  move that switched back to the mouse does not reach the strategy), so
  `KisWarpTransformStrategy::beginPrimaryAction()` indexed an empty
  `transfPoints()`. A gdb trace showed exactly that; the strategy now
  decides the mode again for the press position when the mode names a pin
  the points do not have. Before: a crash on the second mixed pass, every
  time; after: 6 of 6 diagnostic passes and `puppet-mixed-devices` (5 of 5;
  a build without the guard crashed in it). Layer Comps:
  `CompositionDockerDock::updateModel()`, run from the state's 100 ms
  refresh, passed a null document to `CompositionDocumentState::get()` (a
  null `findChild()` receiver) while the docker still had a canvas whose
  view manager had no document. Not reproduced again (130 rounds of a layer
  change followed by a close, at once or 70-110 ms later, and six runs of
  the original sequence), so the fix follows the backtrace: `updateModel()` returns
  without a document, `setCanvas()` binds a state only with one, and
  `get()` returns null for a null document (checked in
  `CompositionWorkflowTest`).
- Lazy Tools and Quick Access scenarios change the profile they run in: the
  Quick Access profile gains a brush item, `name_color_list.txt` a `tc-ink`
  preset, `kritarc` the export and rename dialog settings, the test root the
  exported files. Run them only with `--launch` or another scratch profile.
  The brush preset keeps edits between scenarios (size, opacity), so
  scenarios set or reload what they compare.
- Not covered by scenarios (see the [Lazy Tools](lazy-tools.md#manual-checks)
  and [Quick Access](quick-access.md) checks): hold keys and temporary
  brushes (no keys are configured in a fresh profile, and holds need
  separate key press and release), gestures (they read the real cursor
  position), Ctrl-drag of palette items and Grid Edit (input on the item
  widgets, not the canvas), popups, Settings pages, the screen color picker
  and its global hotkey, menu mnemonics, registered folders and the native
  folder chooser, and restarts.
- `KisNodeModel` crash (found 2026-10-27 by `lazy-rename-layer`, Krita bug,
  also in the Krita 6.0 snapshot): a layer change queues an update that a
  100 ms compressor delivers; when the document closed within that time
  (here, a rename that changed name and label, then `document_close`), the
  timer reached `processUpdateQueue()` with no index converter and crashed.
  It crashed on the first runner run, with and without gdb, and in a
  reproduction that renames and closes at once; with 300 ms before the
  close, 10 rounds passed.
  `setDummiesFacade()` now drops the queue when the facade changes, as
  `slotBeginRemoveDummy()` does. After the fix, 30 immediate closes and six
  runs of the scenario passed. A document switch within 100 ms probably hit
  the same queue with the other document's dummies; not reproduced.

- `query_pixels` with `source: layer` fails on a vector layer ("The active
  node has no pixels"), and the projection of a new document has an opaque
  background, so its alpha is 255 everywhere: judge how light ink on a
  vector layer is by `meanColor` over the background (2026-11-18).
- A read can fail with "The image is busy" right after `wait_idle` near a
  scenario's start (2026-11-18): running the four vector scenarios in one
  instance five times, two runs lost one scenario at its first read after
  `document_new`, `view_reset`, `add_new_shape_layer`, `wait_idle`
  (`query_state` at step 5 of `vector-brush-stroke`, `query_pixels` at step
  7 of `vector-eraser-intersection`); the first scenario of a run never
  failed, and `vector-brush-stroke` alone passed 3 of 3. Not explained.
  Suspected and not checked: an idle task (layer thumbnails, Overview;
  they start 50 to 200 ms after the image falls idle) beginning after the
  40 ms `wait_idle` took. Run a failed scenario again before reading
  anything into such a failure.
- Transform Tool: the transform runs as a stroke that keeps the image busy
  until Apply, Return or a tool switch, so `query_state`, `query_pixels` and
  `query_layers` fail with "busy" between the tool's activation and Apply,
  each after waiting one second (since 2026-11-18). Read what is needed
  before activating it, and judge previews only by `canvas_capture`.
  Preview against applied output therefore stays manual.
- Transform Tool: a press at the exact center of the content grabs the pivot
  instead of moving the content; scenarios start drags off-center.
- Transform Tool: the mode and Puppet Warp's lock state carry over to the
  next transform. Scenarios that need unlocked Draw mode switch to Free and
  back to Puppet (which resets it) and check the lock button's text.
- Not covered by scenarios yet (see the Puppet Warp
  [checklist](puppet-warp.md#manual-regression-checklist)): undo and redo of
  a pin deletion inside the running transform, order buttons, rubber band
  selection of pins, mesh fill and expansion, multi-layer and group
  processing, transform masks, saved state.

- An idle image does not stay idle. `KisIdleTasksManager` starts strokes of
  its own (layer thumbnails, Overview, Histogram, Channels) 50 to about
  300 ms after the image fell idle, which is after `wait_idle` returned
  ([details](#busy-reads-after-wait_idle-2026-11-18)). The three reads wait
  for them; any new tool that needs the image lock must use
  `lockImageForRead()` too, not a bare `tryBarrierLock()`. Do not make
  `wait_idle` wait for them instead: they restart after every change, the
  manager has no "pending" query, and every call would take 300 ms or more
  instead of 40 ms.
- An active selection limits where strokes paint. A scenario that selects
  and then paints elsewhere must `deselect` first; otherwise the stroke adds
  an undo step and changes no pixels.
- `wait_idle` waits 600 ms of idle polls whenever the current selection is
  a vector selection, also for strokes that do not touch it.
- Every open document with a selection repaints its canvas every 150 ms
  (marching ants), also in background tabs, which slows the GUI thread as
  documents accumulate, and with software OpenGL a lot. `wait_idle` now
  measures its settle time with a clock (about 1.2 s with 40 such documents
  instead of over 10 s), but every call still slows down. Close documents a
  scenario no longer needs (`document_close`). The core cause is in
  `KisSelectionDecoration`; a fix is on branch
  `claude/selection-ants-covered-views`.
- `pressAccepted`/`releaseAccepted` report Qt's accepted flag. On Linux
  without Krita's Qt enter/leave patch, the input manager clears it for every
  tablet press, move and release so that Qt synthesizes mouse events, so
  tablet strokes report `false` even when they paint. Judge strokes by the
  undo stack, bounds and hashes.
- On Linux, autosaves of untitled documents go to `$HOME`
  (`krita-<pid>-document_<n>-autosave.kra`), not to `SOLSTICE_PROFILE_ROOT`.
  A test instance stopped with unsaved documents leaves them there, and the
  next start reopens them, so the active view is not the one `document_new`
  made. Quit test instances through the save prompt, or remove those files.

Findings from reading the input code (2026-10-26), to confirm in phase 0:

- Modifiers: `KisInputManager::eventFilterImpl()` resyncs the shortcut
  matcher from the real keyboard whenever the canvas widget lacks focus or an
  event's modifiers disagree with the matcher. Phase 1 therefore sends key
  events and takes canvas focus, which activates the Solstice window (on
  Windows the system may refuse to bring it to the front; the call then
  fails). See the [pitfall](wiki/pitfalls/synthetic-canvas-input.md).
- Events are sent to the current view's canvas widget. The input manager
  only processes events for its current `eventsReceiver` (set when a canvas
  is added or focused); with several views open, the target may differ.
- The real user's keyboard state, a pen in proximity, or popups over the
  canvas can interfere with a running test.
- Real tablet drivers, pressure curves as felt, latency and visual judgement
  remain manual (plan, [What stays manual](ui-automation-plan.md#what-stays-manual)).
- Not implemented: `log_drain`.
- The platform key cannot tell GPU settings made in Solstice's preferences
  from the CPU path; it only sees the `KRITA_GPU_*` environment variables.
