---
type: benchmark
updated: 2026-12-11
sources:
  - plugins/tools/tool_transform2/tests/KisTransformStartBenchmark.cpp (opt-in)
  - plugins/tools/tool_transform2/strokes/inplace_transform_stroke_strategy.cpp (calculatePreferredLevelOfDetail, initStrokeCallback)
  - libs/image/kis_sync_lod_cache_stroke_strategy.cpp (KisSyncLodCacheStrokeStrategy::createJobsData)
  - libs/ui/canvas/kis_canvas2.cpp (KisCanvas2::notifyLevelOfDetailChange)
related:
  - transform-and-filter-costs.md
  - exact-bounds-scan.md
  - ../pitfalls/gpu-tiles-read-back-after-strokes.md
---

# Transform Tool stroke start

What the start of a Transform Tool stroke costs with the in-place preview,
and why it took seconds with the GPU engine.

**Setup:**

- Machine: AMD Ryzen 9 9950X, NVIDIA RTX PRO 6000 Blackwell. Local
  development build (RelWithDebInfo), 2026-12-11.
- A scratch copy of the user's `banner.kra`: 3465x1890 RGBA F16, 110 nodes
  (59 visible paint layers), node "Paint Layer 110", whose content is
  3568x2561.
- `KisTransformStartBenchmark` starts `InplaceTransformStrokeStrategy` as
  `KisToolTransform` does: Free transform, the preview mode "Accurate with
  Instant Preview" (`forceLodMode=true`, the default), Instant Preview off
  (`KisLodPreferences::LodSupported` only, as `notifyLevelOfDetailChange()`
  sets it). "Init done" is a barrier job added after the start, so it
  includes every init job and the updates they caused; "preview update"
  is the median of three forced updates (scale 0.9-0.8, rotation) until the
  projection is updated. Three strokes per process after one load.

## Before (2026-12-11)

| Engine | Canvas LoD | Init done | GPU tile downloads | Preview update |
| --- | --- | ---: | ---: | ---: |
| CPU | 0 or 1 | 145-204 ms | - | 191-212 ms |
| CPU | 2 | 95-100 ms | - | 56-58 ms |
| GPU | 0, first stroke after loading | 2,330-2,438 ms | 38,853 | 167 ms |
| GPU | 0, later strokes | 241-327 ms | 1,650 | 164-194 ms |
| GPU | 2, first stroke | 2,394 ms | 38,853 | 46 ms |
| GPU | 2, later strokes | 200-213 ms | 1,650 | 46-51 ms |
| GPU, `forceLodMode=false` | 0 | 6-36 ms | 0 | 142-160 ms |

One earlier GPU process took 39.7 s and 44.6 s for its first strokes and
3.9 s for later ones; it was not reproduced in four more processes.

**Readings:**

- The content (3568 px) is wider than `calculatePreferredLevelOfDetail()`'s
  2000 px, so level 1 is used at every zoom; a zoom below 50 % does the same.
  `forceLodMode` applies it although Instant Preview is off.
- The last init job then runs `KisSyncLodCacheStrokeStrategy::createJobsData()`
  over the image root: the LoD planes of every layer, hidden ones included,
  rebuilt from scratch (5,227 jobs in the paint trace, all 32 threads busy
  for 2.4 s). The projection merge in that window took 0.27 s.
- With the GPU engine the source tiles live on the GPU, so the rebuild reads
  them back. The later strokes still read back 1,650 tiles each.
- Level 1 previews were no faster than full-resolution ones with the GPU
  engine; level 2 previews were about three times faster (46 against
  155 ms).

## After (2026-12-11)

`calculatePreferredLevelOfDetail()` returns -1 when Instant Preview is off
and `KisGpuMergeBatch::mayCompositeOnGpu()` holds for the image root (the
GPU engine is on and the image is RGBA F16/F32), whatever `forceLodMode`
says. CPU images and Instant Preview on are unchanged.

| Engine | Canvas LoD | Init done | GPU tile downloads | Preview update |
| --- | --- | ---: | ---: | ---: |
| CPU | 0, 1, 2 | as before | - | as before |
| GPU | 0, 1 | 6-9 ms | 0 | 147-166 ms |
| GPU | 2 | 6-8 ms | 0 | 151-172 ms |

The cost of the change: at a zoom below 25 % (level 2) a preview update with
the GPU engine takes about 155 ms instead of about 47 ms. Turning Instant
Preview on keeps the reduced previews (and their LoD upkeep while painting).

## Running it

```bat
set KRITA_TRANSFORM_BENCHMARK_FILE=<scratch copy>.kra
set KRITA_TRANSFORM_BENCHMARK_NODE=<node name>
rem optional: KRITA_TRANSFORM_BENCHMARK_ONLY=gpu0 (or gpu1, gpu2),
rem           KRITA_TRANSFORM_BENCHMARK_NO_FORCE_LOD=1
<krita-dev-root>\_build\bin\KisTransformStartBenchmark.exe -o <scratch>\out.txt,txt
```

Run it inside `env.bat`. The `RESULT` lines are `qInfo` output and land in
the `-o` file.

## Staleness

Re-measure after changes to `calculatePreferredLevelOfDetail()`, the LoD
sync, GPU tile residency or the in-place transform preview. Add a row with
a new date rather than overwriting old ones.
