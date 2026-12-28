---
type: decision
updated: 2026-12-28
sources:
  - AGENTS.md ("Branch policy")
  - docs/agent/upstream-intake.md
  - libs/psd/psd_resource_block.h (GRID_GUIDE_1032)
  - plugins/impex/psd/tests/kis_psd_test.cpp (testRoundTripGuides)
  - AGENTS.md ("Commit authorship and Contributors")
  - \\192.168.1.37\share\upstream-krita-check (README.md, hermes/SKILL.md, reports/2026-W42.md)
related:
  - versioning.md
---

# Upstream Krita: weekly review, selective cherry-picks

**Decision (user, 2026-10-14).** Upstream merges stay discontinued, but
upstream Krita is reviewed every week. Hermes Agent on the DGX Spark writes a
report with a recommendation per item; the user decides; Claude cherry-picks
the approved items and records each decision in the ledger of
`docs/agent/upstream-intake.md`.

**Why.** `main` has an independent history (no common commit with
upstream) and diverges heavily (GPU engine, brush option model, Android and
Popup Palette removal, branding), so merges are no longer practical. Upstream
still fixes crashes and file-format issues that Solstice shares.

**How to apply.**
- Never add a persistent `upstream` remote. Do not fetch from the share
  mirror either: it is shallow, and a fetch from a shallow repository makes
  the receiver shallow. Apply patches with the share's `scripts/intake.sh`
  (`git am -3 --keep-non-patch` after importing the preimage blobs; plain
  `git am` drops subject prefixes such as `[psd]`). First used for
  2026-W42.
- Dry runs must test a commit both alone and after the earlier candidates of
  its branch: in the first run (2026-W42) ten commits conflicted alone but
  applied cleanly in series.
- A dry-run 3-way apply writes merged blobs into the object store even with
  `--cached`; `collect.py` redirects writes with `GIT_OBJECT_DIRECTORY` and
  reads both repositories through alternates.
- The share is owned by uid 1000, so Git on Windows needs
  `safe.directory`; pass it per command, not in the global configuration.
- Adopted commits are authored by the person running the intake, with the
  upstream author in an `Upstream-Author:` trailer (user decision,
  2026-10-19). `git am` keeps the upstream author, and GitHub lists every
  author of a commit on the default branch as a repository contributor: the
  nine W42 commits added four Krita developers to Solstice's Contributors.
  The general rule (only `udtren` as a human contributor; LLM agents
  allowed) is in `AGENTS.md`, "Commit authorship and Contributors".
  The helper on the share does not do this step; the amend command is in
  [upstream-intake.md](../../upstream-intake.md), step 4.
- Solstice was created from `krita/6.0`, but most candidates come from
  `master`. A conflict in a file Solstice never changed means a
  master-only prerequisite, and it can be a commit the user already
  rejected: in 2026-W44, `630b6a20d4` (KisClipboard rewrite) conflicted in
  `kis_custom_brush_widget.cpp` because it builds on U-2026W42-10
  `6d451f2e9d`. Compare the file at the Solstice snapshot, at the upstream
  parent and in Solstice before calling a conflict mechanical
  (`raw.githubusercontent.com/KDE/krita/<sha>/<path>` serves any version,
  `<sha>~1` the parent).
- A clean or clean-3way dry run says nothing about compiling against
  Solstice; see step 5 of [upstream-intake.md](../../upstream-intake.md).
- For file format fixes, check the bytes against existing fixtures as well
  as reopening the export. Both versions of U-2026W53-01 aligned the next
  resource, but only the [Solstice adjustment](../../upstream-intake.md#ledger)
  matched the 21-byte length and separate pad in the one-guide PSDs.
  A non-default ICC profile lets the test detect silent fallback on import.
- A soak with no follow-ups is not proof that a commit works. Upstream
  `ec6a328c80` (U-2026W44-11) reached its soak date with no revert or fix,
  yet it uses `QString::compare()` as a boolean without `== 0`, so every
  font-family lookup returns the first font in the database. The tests that
  cover it (`TestSvgText`) are registered as broken upstream, so upstream
  CI never ran them. Build and run the tests of the touched file even when
  they are "broken", and compare each case with a run on `main`: on Linux
  `TestSvgText` already fails 69 render comparisons on `main` (2026-11-09).
- Hermes can miss a master-only prerequisite in the same file: for
  U-2026W44-11 it named `a62eacc82f`, but `e4059e83` (2026-08-25) sits
  between the snapshot and that commit. `git diff <snapshot> <first>^ --
  <file>` shows any remaining gap.

## Weekly review, staged adoption (2026-10-26)

**Decision (user).** Keep the weekly review, but adopt by type: urgent,
self-contained fixes and `krita/6.0` commits the same week; other
`master`-only fixes after a 14-28 day soak (or once backported to
`krita/6.0`); features and refactors when an upstream release contains
them. Procedure: [upstream-intake.md](../../upstream-intake.md), "Timing".

**Why, rather than one batch per upstream release.** Solstice is based on
`krita/6.0`, while most candidates come from `master`, which is released
only with the next major version. Waiting for that release would pile up
months of commits whose prerequisites drift further from the snapshot (in
2026-W44 the KisClipboard rewrite already depended on a rejected W42
commit), and it would delay crash fixes. A release is also no guarantee:
the shape-layer resolution regression adopted in 2026-W44 was still on
upstream `master`.

**Why, rather than adopting everything weekly.** Mid-series commits can
depend on later upstream work or receive fix-ups: `e09952bcad` was written
on top of an unadopted refactor and needed an adaptation. A short soak plus
automatic follow-up detection (reverts, fixes, backports, same bug number)
catches those cases without waiting for a release, and fewer intake rounds
mean fewer Windows builds and manual checks for the user.

## Rewrite of `main` (2026-10-19)

The user asked to remove the four Krita developers from Contributors, which
needed a rewrite of `main` and a force-push (`4e849ed12c` to `6dec99bbce`).
`git filter-branch` rewrote the 95 commits from `c822f0df82` onward: the
nine W42 commits took their committer (`toma_omito`) as author and gained an
`Upstream-Author:` trailer; every other commit kept author, committer, dates
and message. Each rewritten commit has the same tree as its original.

- GitHub's signatures on the PR merge commits were dropped, so those merges
  no longer show "Verified".
- Release tags `v0.2.0-beta.3` to `v0.4.0` first stayed on the commits
  their published binaries were built from (the binaries embed that SHA).
  On 2026-10-30 the user had them moved to the rewritten commits with the
  same tree (rows below), because the repository page's Contributors
  sidebar still showed the four developers. The Releases and their assets
  are unchanged; GitHub's "Source code" archives are regenerated from the
  new commits, and the binaries still report the old SHAs.
- SHAs in documents written before the rewrite name the old commits. No
  branch or tag on `origin` reaches them any more, but the read-only pull
  request refs `refs/pull/3/head` to `refs/pull/27/head` do, and owners
  cannot delete those. The local backup ref is
  `backup/main-before-author-rewrite`.
- On 2026-10-30, before the tag move, the contributors REST API and the
  Insights graph already listed only `claude` and `udtren`; only the
  sidebar was stale. GitHub Support (free plan) closed the request to
  refresh it without acting.
- Another checkout whose `main` still has the old history must reset it
  (`git fetch origin` and `git reset --keep origin/main` on `main`), and a
  branch based on the old `main` must be rebased with
  `git rebase --onto origin/main 4e849ed12c`.

| Commit | Before | After |
| --- | --- | --- |
| U-2026W42-01 | `c822f0df82` | `fa988b9f36` |
| U-2026W42-02 | `0c9a2cb628` | `00bdbc4e36` |
| U-2026W42-03 | `1bf931f228` | `e2b788f4cc` |
| U-2026W42-04 (4-point) | `bd85d92d6c` | `e536c7ebfa` |
| U-2026W42-04 (Qt5 build) | `b6a32e1e33` | `f5f9a771ad` |
| U-2026W42-05 | `8639d50eac` | `01c5c30ec0` |
| U-2026W42-06 (collapse state) | `d831de684b` | `6a385a0f23` |
| U-2026W42-06 (layer locking) | `50efcbd662` | `6cebbc0dc3` |
| U-2026W42-06 (unit test) | `d9e6bbff69` | `51e4754500` |
| `v0.2.0-beta.3` | `c89bc02475` | `02b851215d` |
| `v0.2.0-beta.4` | `3575bbb59c` | `852b077d9f` |
| `v0.2.0-beta.5` | `dd9e48c152` | `f87a86adf8` |
| `v0.2.0-beta.6` | `b7ee343e81` | `11f610aba8` |
| `v0.2.0-beta.7` | `53685b8aae` | `758179124c` |
| `v0.2.0-beta.8` | `4e92a41ee7` | `cc2d751c9f` |
| `v0.3.0` | `f947bc3142` | `7227f9d565` |
| `v0.4.0` | `88386550c1` | `ef983be72f` |
| PR #27 merge (old tip) | `4e849ed12c` | `6dec99bbce` |
