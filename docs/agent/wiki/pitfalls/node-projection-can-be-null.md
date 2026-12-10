---
type: pitfall
updated: 2026-12-10
sources:
  - libs/ui/kis_mimedata.cpp (KisMimeData::insertMimeLayers, clipFromKritaLayersImpl, loadNonNativeNodes)
  - libs/image/kis_mask.cc (KisMask::projection)
  - libs/ui/tests/kis_clipboard_test.cpp (testInsertMimeLayersWithNullProjection)
related:
  - build-format-test.md
---

# `KisNode::projection()` can return null

Not every `KisNode` owns a projection paint device. For example,
`KisTransformMask::paintDevice()` is null, so `KisMask::projection()` returns
`nullptr`.

`KisMimeData::insertMimeLayers()` previously dereferenced
`node->projection()->nonDefaultPixelArea()` unconditionally, crashing with a
null-pointer read (`0x20`) when pasting a copied `KisTransformMask` (Ctrl+V).
In addition, `image->bounds().intersects(QRect())` is `false`, so an empty
`clipVisualBounds` fell into the recentering branch and shifted the pasted node
by `image->bounds().center()`.

Always null-check `node->projection()` before dereferencing it (in
`insertMimeLayers()`, fall back to collecting child projections and skip
recentering when `clipVisualBounds` is empty; also guard `projection()` in
`clipFromKritaLayersImpl()` and `loadNonNativeNodes()`).
