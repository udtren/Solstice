---
type: pitfall
updated: 2026-12-12
sources:
  - "libs/image/kis_group_layer.cc (KisGroupLayer::originalImpl(), hasLayerChildren())"
  - "libs/image/kis_async_merger.cpp (KisAsyncMerger::setupProjection(), N_EXTRA branch of startMerge())"
  - "libs/image/kis_layer.cc (KisLayer::updateProjection())"
  - "libs/ui/kis_node_juggler_compressed.cpp (RemoveLayers, MoveNodeStruct::doRedoUpdates())"
  - "libs/image/tests/kis_group_layer_test.cpp (testRemoveLastLayerKeepingMask)"
related:
  - group-projection-outside-canvas.md
  - nodes-outside-the-image.md
---

# A group left with only masks kept its old pixels

Deleting every layer of a group that also holds a mask (a Transparency Mask
in the user's report, 2026-12-12) left the canvas unchanged: the group's
thumbnail and the image still showed the deleted layers.

A group composes its child layers into its own device, its original. Only
two places clear that device:

- `KisAsyncMerger::setupProjection()`, which runs for the first child
  layer the walker visits. With no child layer it never runs.
- `KisGroupLayer::originalImpl()`, which cleared the device when
  `childCount()` was 0. `childCount()` counts masks too, so a group with a
  mask never got there.

The group itself is still updated (the N_EXTRA branch of
`KisAsyncMerger::startMerge()`), but `KisLayer::updateProjection()` only
applies the masks to `original()`. The old pixels went through the mask
into the image. Removal updates were correct, from the Layers docker
(`RemoveLayers` refreshes the old parent) and from `KisImageLayerRemoveCommand`
alike.

`originalImpl()` now asks `hasLayerChildren()`: a child that is a
`KisLayer` and not a fake node, the same filter as `onlyMeaningfulChild()`.
`testRemoveLastLayerKeepingMask` covers both removal paths, with and
without a mask; the two mask rows failed before the fix with 40x40 stale
pixels left in the group and the image.

The code was present in the initial Solstice snapshot, so this is not a
regression of a Solstice release. Whether upstream Krita has the same
behavior was not checked.
