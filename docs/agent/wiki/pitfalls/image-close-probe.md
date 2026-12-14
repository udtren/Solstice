---
type: pitfall
updated: 2026-12-14
sources:
  - "libs/global/kis_shared_ptr.h (KisWeakSharedPtr copy constructor and load)"
  - "libs/global/kis_shared.cpp (KisShared destructor)"
  - "libs/ui/KisDocument.cpp (checkImageReleaseLater)"
related:
  - strong-image-ref-during-copy.md
  - weak-pointer-map-keys.md
---

# Observing an image after document close

Copying a `KisImageWSP` checks the weak counter and then calls
`load(o.d)`, which accesses the image to obtain its weak counter.
An image on another thread can start destruction between those steps.
Even a lambda capture by value can make this copy.

Create the weak pointer while a known strong owner exists. Share the
wrapper itself across callbacks so they only read `isValid()`. Taking a
strong image reference for a callback would change the very lifetime
being measured. See [document close diagnostics](../../document-close-diagnostics.md).
