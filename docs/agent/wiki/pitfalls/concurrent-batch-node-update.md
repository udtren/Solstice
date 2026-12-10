---
type: pitfall
updated: 2026-12-10
sources:
  - plugins/tools/tool_transform2/strokes/transform_stroke_strategy.h (TransformStrokeStrategy::TransformData, m_updateDataMutex)
  - plugins/tools/tool_transform2/strokes/transform_stroke_strategy.cpp (TransformStrokeStrategy::addUpdate, doStrokeCallback, finishStrokeImpl)
  - libs/image/commands_new/KisUpdateCommandEx.cpp (KisUpdateCommandEx::partB)
  - libs/image/KisBatchNodeUpdate.h (KisBatchNodeUpdate)
  - plugins/tools/tool_transform2/tests/test_animated_transform_parameters.cpp (testOverlayTransformManyLayersUndo)
related:
  - transform-tool-input.md
  - build-format-test.md
---

# Concurrent writes to `KisBatchNodeUpdate` corrupt later undo

`KisBatchNodeUpdate` inherits from `std::vector<std::pair<KisNodeSP, QRect>>`
and is not thread-safe.

In the Transform Tool's overlay preview path (`useOverlayPreviewStyle=true`),
`TransformStrokeStrategy::finishStrokeImpl()` enqueues one
`TransformStrokeStrategy::TransformData` job per node in `m_processedNodes`
with `KisStrokeJobData::CONCURRENT`. Those worker threads previously called
`m_updateData->addUpdate()` without a lock (unlike
`InplaceTransformStrokeStrategy::addDirtyRect()`, which locks
`dirtyRectsMutex`).

Under `libc++`'s `std::vector::__emplace_back_slow_path`, a reallocation racing
with another thread's `push_back` computes the new `__begin_` as
`(new_buf + old_size_before_alloc) - old_size_after_alloc`, shifting `__begin_`
24 bytes (`sizeof(std::pair<KisNodeSP, QRect>)`) before `new_buf` into the
preceding heap chunk (recognizable in a crash dump as a `__begin_` ending in
`8`, since Win64 `operator new` is 16-byte aligned). `m_updateData->compress()`
then reuses the existing capacity without reallocating, so the transform
finishes normally while the saved `KisUpdateCommandEx` keeps the underflowed
buffer. When the preceding chunk is later overwritten and the user undoes the
transform, `KisUpdateCommandEx::partB()` dereferences garbage on iteration 0
and crashes in `KisSharedPtr<KisNode>::ref()`.

Guard every concurrent `KisBatchNodeUpdate::addUpdate()` with a mutex
(`TransformStrokeStrategy::addUpdate()` locks `m_updateDataMutex`).
