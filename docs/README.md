# Solstice user guides

Guides to the features Solstice adds to Krita. For the basics of using the
application, and everything else Solstice shares with Krita, see the
[Krita User Manual](https://docs.krita.org/en/user_manual.html).
Technical notes and document roles are in the [agent guide](agent/README.md).
The Markdown sources in this repository are the maintained originals.

[1.2.5](https://github.com/udtren/Solstice/releases/tag/v1.2.5) fixes
groups left with only masks, mirrored brush dabs and selection border moves.
It builds on [1.2.4](https://github.com/udtren/Solstice/releases/tag/v1.2.4),
which made the Transform Tool start at once with the [GPU engine](gpu-engine.md) and evened
out the Recent Images cells, on
[1.2.3](https://github.com/udtren/Solstice/releases/tag/v1.2.3), which fixed
crashes in the Transform Tool, paste and vector layer saving, on
[1.2.2](https://github.com/udtren/Solstice/releases/tag/v1.2.2), which fixed
[Clipping Mask](clipping-mask.md): hidden layers no longer hide the clipped
layers above them, on
[1.2.1](https://github.com/udtren/Solstice/releases/tag/v1.2.1), which added the [Docker Tray](docker-tray.md): the dockers you
choose, at the cursor on right-click, on
[1.2.0](https://github.com/udtren/Solstice/releases/tag/v1.2.0), which added
[Vector Brush Strokes](vector-brush-strokes.md): brush strokes on vector
layers stay objects that can be erased, reshaped, restyled and scaled, and on
[1.1.1](https://github.com/udtren/Solstice/releases/tag/v1.1.1),
a performance and fix release for the CPU side, and on
[1.1.0](https://github.com/udtren/Solstice/releases/tag/v1.1.0), which gives
each [Layer Comp](layer-comps.md) its own [Fast Image Export](lazy-tools.md)
settings through saved exports.

## Getting started

- [Trial builds](test-builds.md): download, extract and start Solstice.
- [Document close diagnostics](document-close-diagnostics.md) explains how
  to collect a report if an image stays alive after closing its document.
- [Settings folder](settings-folder.md): where Solstice keeps its settings
  and resources, and importing a Krita profile.
- [Versions](versioning.md): Solstice's version number, and the News area
  of the welcome page.
- [Interface languages](languages.md): switching the language, and the
  Simplified Chinese translation. Added in **0.2.0-beta.7**.
- [Explorer thumbnails](windows-shell-thumbnails.md): previews of `.kra`
  and `.krz` files in Windows Explorer.
- [Test control](test-control.md): letting an MCP client such as Claude
  Code draw on the canvas and read back the result, for testing. Early test
  version.

## Painting and brushes

- [Reference Tool](reference-tool.md): editable filter stacks and reusable
  templates, added in 0.4.0. [Detailed filter guide](reference-image-filters.md).

- [GPU engine](gpu-engine.md): the Vulkan engine and the GPU brush, what
  runs on the GPU, and measured results.
- [Brush Presets](brush-stroke-preview.md): stroke previews, engine and
  bundle filters, and grouping.
- [Brush Editor](brush-editor.md): editing brush options, and showing them
  in Tool Options with the eye marks.
- [Brush Stroke Layer](brush-stroke-layer.md): a layer that redraws its
  strokes when scaled.
- [Vector Brush Strokes](vector-brush-strokes.md): brush strokes on vector
  layers that stay objects: erase, reshape, recolor and scale them.
- [Photoshop brushes](photoshop-brushes.md): importing `.abr` files.
- [At least 1 pixel](brush-minimum-one-pixel.md): thin, pressure-tapered
  brush lines keep at least 1 pixel instead of fading out.

## Editing

- [Clipping Mask](clipping-mask.md): clip a layer to the layer below it
  without a group. Added in 0.6.0.
- [Puppet Warp](puppet-warp.md): posing and reshaping artwork with pins in
  the Transform Tool.
- [Move Tool](move-tool.md): duplicating a selection on the same layer with
  Ctrl-drag. Added in 0.6.0.
- [Remove Dust](remove-dust.md): removing or selecting small specks and
  filling small holes, with a tool or a filter. Added in 0.5.0.
- [Through-Layer Eraser](through-layer-eraser.md): erasing through all visible
  layers, or the selected layers, with one brush stroke. Added in 0.7.0.
- [Vision ML](vision-ml.md): AI-assisted selection, Smart Fill and
  background removal, run on your computer.

## Effects and color

- [Effects & Color](effects-filters.md): illustration filters for color,
  lighting, texture and line-art extraction, including Color Reference and
  extended Lens Blur. Added in **0.2.0-beta.6**.
- [G'MIC-Qt](gmic.md): a separate CPU filter dialog, input/output modes
  and supported scope.

## Workflow and interface

- [Layer Comps](layer-comps.md): save, switch and export layer visibility
  variations. Added in **0.2.0-beta.6**.
- [Tools when switching documents](document-tool-state.md): tool restoration
  when moving between canvases with a mouse, pen, or eraser.
- [Quick Access Manager](quick-access.md): the Quick Access Palette of
  brushes, actions and dockers, keyboard-and-mouse gestures, Quick Brush
  Adjustments with temporary keys and brushes, and the HueSVC selector.
- [Asset Library](asset-library.md): browsing asset folders and inserting
  files as layers.
- [Rest Note](rest-note.md): a work timer with eye-break and full-break
  reminders.
- [Lazy Tools](lazy-tools.md): layer color labels, preset layer names,
  saved selections, Fast Image Export and color shortcuts. Extended in 0.5.1;
  saved exports added in 0.8.0.
- [Docker Tray](docker-tray.md): a right-click popup with the dockers you
  choose, hidden ones included, in columns with their own sizes.
- [Docker locks](docker-locks.md): locking the size of docked dockers.
- [Overview live update](overview-live-update.md): the Overview follows the
  canvas while you paint.
- [Solstice interface](ui-modernization.md): fonts, theme and widget style.
- [Visual branding](visual-branding.md): the application and document
  icons.

## PSD export with guides

Solstice keeps the embedded color profile when you export a PSD with an
odd number of guides. If a PSD from an earlier build opens with the wrong
colors, check the profile in the original document and export a fresh copy.
