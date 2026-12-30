---
type: concept
updated: 2026-12-30
sources:
  - libs/image/kis_base_node.cpp (KisBaseNode::visible)
  - libs/image/kis_image.cc (KisImage::nodeHasBeenAdded)
  - plugins/dockers/compositiondocker/tests/CompositionWorkflowTest.cpp (testDuplicateGroupAndOverwrite)
related:
  - updating-many-layers.md
---

# Local and inherited layer visibility

A group can hide a whole drawing while each layer inside it keeps its own
eye setting. Use `visible(false)` to capture that local state. Reading
`visible(true)` under a hidden ancestor gives false even for layers that
should reappear when the group is shown. A canvas comparison alone misses
this difference until the group is turned back on.

When testing a duplicate, keep the original group and child UUIDs before
the copy. Follow them across a move, rename and reload. Two identical
drawings can look right even if the wrong group is visible. Check both
group eyes and the local state of descendants, including a visible child
under a hidden subgroup. See [Layer Comps](../../layer-comps.md) for the
insertion policy and its regression checks.
