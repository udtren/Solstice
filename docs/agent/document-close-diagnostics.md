# Document close diagnostics

See [collecting a report](../document-close-diagnostics.md) for the user
workflow. The existing safe assertion in `KisDocument::~KisDocument()`
remains the signal that the weak image pointer survived the final clear.

## Ownership and logging

- Sample the strong count before notifying listeners, before clearing undo
  after stroke cancellation and the first wait, and after the second wait.
  Each sample includes the document. `savingImage` records identity with
  the saving slot. Counts and owner lists can change between samples.
- On a surviving image, write `[ImageClose]` to `KisUsageLogger` and Qt
  warnings before the assertion. IDs are local to the process. A probe
  created when the final sample exceeds one checks the weak token at
  nominal delays of 250 and 5000 ms. Event loop load and shutdown can
  delay or prevent these callbacks. See the
  [weak pointer lifetime pitfall](wiki/pitfalls/image-close-probe.md).
- `libs/image/kis_image.h` specializes the two ownership hooks for
  `KisSharedPtr<KisImage>`. Keep reference counting and existing leak
  tracker behavior aligned with `libs/global/kis_shared_ptr.h`. With
  tracing off the hooks skip the registry and stack walk.
- `KisImageReferenceTracker` reads `SOLSTICE_TRACE_IMAGE_REFS` at startup.
  With value `1` it keeps up to 256 active smart pointer addresses per
  image, with thread IDs and up to 16 acquisition frames. Assignment
  acquires the new image before releasing the old one. Key by both image
  and holder. Exclude the document's slot and print at most 12 holders
  with an omitted count for further recorded entries.
- Raw ref calls, other pointer types, old binaries and overflow can leave
  gaps. Stack collection depends on platform support. Windows uses module
  names and offsets from loaded module bases. Symbolize with the exact
  matching unstripped build, including the plugin that acquired the
  reference. Rebuilding it can invalidate the offsets.

## Layer drags that outlive the document

The 2026-12-17 Windows trace showed two live holders at the final clear,
both acquired in `KisMimeData::KisMimeData` through `mimeForLayers` and
`KisNodeModel::mimeData`. The weak token still reported a live image at
five seconds. The acquisition stacks cannot tell why the drag objects
were retained.

In `libs/ui/kis_mimedata.cpp`, connect the live drag payload to the
source image's `sigAboutToBeDeleted`. Clear the nodes and the image
together. Late format requests must return empty data. Leave the detached
clipboard copy from `mimeForLayersDeepCopy` usable after source close.
Do not delete a drag object owned by Qt.

## Build and verification

Follow the [development workflow](development-workflow.md) to rebuild
and install the image and UI libraries and all consumers of the inline
hooks. In the development shell run `KisDocumentReplaceTest` with tracing
both off and on. Its tracking test checks weak promotion, exclusion,
reassignment and release. Also run `kis_shared_ptr_test`.

`testCloseWithRetainedLayerDrags` holds two model drag payloads across
document destruction. It checks move and copy semantics, immediate weak
token invalidation, late data requests and an independent clipboard copy.
For an interactive check, reorder two layers in the Layers docker, close
the document, and check both the usage log and stderr for close warnings.

On Windows, validate the launcher with
`build-tools\document-close\run.cmd <krita-dev-root> --check`. To resolve
a frame such as `libkritaui.dll+0x12345`, run from the development root
with the LLVM tools on PATH.

```powershell
llvm-symbolizer.exe --relative-address --obj=_build\bin\libkritaui.dll 0x12345
```

Close new documents and documents edited with a brush or transform.
Clean closes should produce no diagnostic. For an isolated fault injection
in a disposable test build, hold a local `KisImageSP` across document
deletion and process events. Expect the existing safe assertion and a
count of at least two. Release the local between the two timer checks.
Verify the same ID changes from `alive=1` to `alive=0` and trace the
first project frame back to the acquisition. Keep fault injection out
of normal tests.
