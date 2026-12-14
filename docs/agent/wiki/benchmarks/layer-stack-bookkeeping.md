---
type: benchmark
updated: 2026-12-14
sources:
  - libs/image/KisBatchNodeUpdate.cpp (compressed and operator|=)
  - libs/image/tests/kis_node_test.cpp (testBatchUpdates)
  - libs/ui/kis_model_index_converter.cpp (indexFromDummy)
  - libs/ui/flake/kis_node_dummies_graph.cpp (visibleChildren)
related:
  - transform-start.md
  - exact-bounds-scan.md
---

# Layer stack bookkeeping

Two independent operations made flat documents slow even with empty paint
layers. A local C++ harness compared revision `67aa29076e` with the changes
on 2026-12-14 on the Windows development machine (Ryzen 9 9950X, RTX PRO
6000 Blackwell, RelWithDebInfo). Times in ms exclude construction of the
layer stack, rendering and display. Each case ran three times.

| Operation | Layers | Before, median | After, first run | After, median |
| --- | ---: | ---: | ---: | ---: |
| Combine preview and undo areas | 512 | 70.93 | 0.239 | 0.219 |
| Combine preview and undo areas | 1,024 | 282.34 | 0.481 | 0.469 |
| Look up every top-level row | 1,024 | 107.54 | 0.229 | 0.009 |
| Look up every top-level row | 2,048 | 713.29 | 1.150 | 0.020 |

For the first two rows, put one 32 × 32 rectangle per node in each of
three identical update lists. Time both `(previous | updates).compressed()`
and `(initial | updates).compressed()` together. Check that each result has
one entry per layer. The old implementation repeatedly searched for siblings
and ancestors. Indexed traversal now collects rectangles in one tree walk
after merging the sorted lists.

For the other rows, build a dummy graph with one root and visible paint
layers. Time one pass of `indexFromDummy(root.at(i))` for every child in
ascending order and check each row equals `count - 1 - i`. The first pass
builds the filtered row cache. A structural edit makes the next pass pay
that cost again. Measurements of repeated reads alone cannot predict the
time to insert a long series of layers.

See [editing and update boundaries](../../gpu-engine.md#editing-and-update-boundaries)
for the corresponding invariants and tests.
