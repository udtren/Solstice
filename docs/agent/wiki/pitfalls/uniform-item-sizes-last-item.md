---
type: pitfall
updated: 2026-12-11
sources:
  - libs/ui/KisWelcomePageWidget.cpp (RecentItemDelegate)
  - libs/ui/forms/KisWelcomePage.ui (recentDocumentsListView)
  - "Qt: QListViewPrivate::itemSize() (qlistview.cpp)"
related:
  - ../concepts/qt-numeric-and-geometry.md
---

# `uniformItemSizes` sizes every item like the last one

**What happened.** The welcome page's Recent Images list showed three wide
columns with large gaps (reported 2026-12-11). Each cell was about as wide
as one file name:
`101_girl_child_commoner_nohood_bob_green_dress_map_symbol_4dir_sprite_sheet.png`,
the oldest entry and the last item of the list.

**Why.**

- `recentDocumentsListView` is a `QListView` in `IconMode` with
  `uniformItemSizes=true` and no grid size. With uniform sizes Qt asks the
  delegate for the size of the last row only (`QListViewPrivate::itemSize()`)
  and uses it for every item.
- In icon mode an item's width is the larger of its icon and its text.
  `wordWrap` breaks only at word boundaries, and a name joined by `_` has
  none, so the text keeps its full width. `textElideMode` does not help
  either: elision applies when the item is narrower than its text, and here
  the item was sized to the text.
- So the layout depended on which file was opened longest ago.

**Fix.** `RecentItemDelegate::sizeHint()` returns the thumbnail width plus
one line height, and the view no longer wraps text, so longer names are
elided in the middle within the cell.

**How to avoid it.** With `uniformItemSizes`, give the delegate a size that
does not depend on the item's text, or set a grid size; check a long name
without spaces as the last item.
