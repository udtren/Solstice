# Upstream intake — agent reference

Solstice does not merge upstream Krita. Selected upstream commits are
cherry-picked one item at a time after the user approves them. This document
is the procedure for that work and the ledger of every decision.

## Roles

| Who | Does |
| --- | --- |
| Hermes Agent (DGX Spark) | Weekly research: collects new upstream commits, dry-runs them against `main`, writes a report with a recommendation per item. Never changes this repository. |
| User | Decides per item: adopt, reject or hold. |
| Claude | Adopts the approved items on `main` and records every decision in the ledger below. |

## Locations

The review lives outside this repository, on the DGX Spark share
`\\192.168.1.37\share\upstream-krita-check`:

- `reports/<YYYY-Www>.md` (Japanese, for the user) and
  `reports/<YYYY-Www>.json` (items, commits, dry-run results, notes for
  Claude);
- `krita.git`: shallow bare mirror of
  `https://invent.kde.org/graphics/krita.git` (`krita/6.0`, `master`);
- `scripts/collect.py`: the deterministic collector;
  `hermes/SKILL.md`: Hermes's instructions; `README.md`: layout.

Items are named `U-<YYYY>W<ww>-<nn>`, for example `U-2026W42-01`.

The upstream snapshot this repository was created from is `krita/6.0`
`e88c22892c80853dc1517fbe6ea2e292b1a3b30f` (2026-09-30). `main` has no
common commit with upstream (independent history), so upstream work can only
arrive as cherry-picks or patches.

## Timing

Upstream is still reviewed every week, but not every approved item is
adopted the week it is reported (user decision, 2026-10-26; reasons on
[the decision page](wiki/decisions/upstream-selective-intake.md)). Hermes
gives each item a `timing`:

| `timing` | Items | Adopt |
| --- | --- | --- |
| `now` | Small, self-contained fixes for crashes, data corruption, out-of-bounds access or security issues; every `krita/6.0` commit | The week it is reported. |
| `soak` | Other bug fixes that exist only on `master` | Held until `soak_until` (14 days after the report) passes with no revert or fix-up upstream, or earlier when backported to `krita/6.0`; at most 28 days, then adopt or reject. |
| `release` | Features, UI changes, large refactors on `master` | Held until an upstream release contains them, then evaluated together. |

Each report re-checks the `held` rows (backport, follow-ups, soak date) and
lists upstream follow-ups (reverts, fixes, backports, same bug number) of
held and recently adopted commits. A revert or fix of an adopted commit is
reported as its own item to adopt now. The user still decides every item;
`timing` is a recommendation. Hermes's instructions for this live in
`hermes/SKILL.md` on the share.

## Adopting an item

1. Read the item in `reports/<week>.json` and its section in the `.md`
   report, then read the agent documents of every Solstice feature the item
   touches (`solstice_files`, and the features in the report).
2. Do not `git fetch` from the share mirror: it is shallow, and fetching
   from a shallow repository makes this repository shallow too. Apply the
   commits as patches with the share helper, one upstream commit at a time,
   in the order the report gives (Git Bash, in the checkout):

   ```bash
   TMPDIR=<scratch-dir> bash //192.168.1.37/share/upstream-krita-check/scripts/intake.sh U-<YYYY>W<ww>-<nn> <full-sha>
   ```

   The helper copies the commit's preimage blobs into this repository (so
   `git am -3` can merge with local objects only), runs
   `git am -3 --keep-non-patch` (plain `git am` drops subject prefixes such
   as `[psd]`), and appends `(cherry picked from commit <sha>)`, the
   trailer `Upstream-Intake: <item>` and the attribution line. The share
   belongs to another user, so it passes `safe.directory` per command. A
   persistent `upstream` remote stays forbidden by `AGENTS.md`.

   The share moved from `192.168.1.37` to `192.168.1.22` (seen 2026-11-16), and back to `192.168.1.37` (spark-01, 2026-12-05).
   The helper on the share names `192.168.1.37` in `M=` and the current
   model in its attribution line (checked 2026-12-08, 2026-W50 intake); if
   either is out of date again, run a scratch copy with the line corrected
   (done for 2026-W47).

   On the Linux machine the share is mounted at
   `/media/solarsea/share/upstream-krita-check` (first used for 2026-W45).
   The helper's mirror path is the UNC path, so run the same steps with
   `M=/media/solarsea/share/upstream-krita-check/krita.git`: import the
   preimage blobs listed by `git diff-tree -r --diff-filter=MD`, write the
   patch with `git format-patch -1 --binary --stdout`, run
   `git am -3 --keep-non-patch`, then add the message lines and do step 4.
   The checkout has no `user.name`/`user.email` there; pass the identity
   per command (`GIT_CONFIG_COUNT` with `user.name` and `user.email`).

   Without the share (for example in a cloud session), do the same by hand
   (first used for 2026-W44): fetch the commits from the GitHub mirror
   `https://github.com/KDE/krita.git` into a separate bare repository in
   scratch space, never into this checkout
   (`git fetch --depth=2 --filter=blob:none <url> <sha>...`). Write each
   patch with `git format-patch -1 --full-index --stdout <sha>`, copy the
   preimage blobs named on its `index` lines into this repository
   (`git -C <scratch> cat-file blob <id> | git hash-object -w --stdin`),
   and run `git am -3 --keep-non-patch`. Then add the message lines the
   helper would add.
3. Keep one Solstice commit per upstream commit. When `git am` stops on a
   conflict, resolve it (step 5), `git am --continue`, and add the
   message lines by hand.
4. Re-author each Solstice commit with the local identity (the user or the
   agent) and keep the upstream author as a trailer (user decision,
   2026-10-19; rule in `AGENTS.md`, "Commit authorship and Contributors").
   `git am` keeps the upstream author, and GitHub lists every commit author
   on `main` under the repository's Contributors. Right after each helper run (or
   `git am --continue`), before applying the next upstream commit, run once:

   ```bash
   git commit --amend --no-edit --reset-author --trailer "Upstream-Author: $(git log -1 --format='%an <%ae>')"
   ```

   The command substitution reads the upstream author before the amend
   runs. Running it a second time would add a trailer with your own
   identity, so check the result with `git log -1 --format='%an <%ae>%n%B'`.
   Do not record the upstream author as `Co-authored-by`, because GitHub
   counts that trailer as co-authorship. Upstream backports to
   `krita/6.0` can already carry a `Co-authored-by:` line naming the
   original author; remove it from the message (the `Upstream-Author`
   trailer names the person). `--reset-author` takes the local
   `user.name` and `user.email`. The commits adopted in 2026-W42 were
   re-authored the same way by a one-time rewrite of `main` on 2026-10-19.
5. Resolve conflicts in favor of Solstice behavior: removed Android
   branches stay removed, application strings keep "Solstice", and the
   touch points in `feature-inventory.md` keep working. When the conflict
   is more than mechanical, stop and ask the user. A clean 3-way apply is
   not proof either: when `git am` falls back to 3-way, the upstream
   preimage contains later upstream changes, so read the merged result
   against the Solstice code it now runs in (in 2026-W44, `e09952bcad`
   merged cleanly but called `clear()` on storage that only an unadopted
   upstream refactor provides). Record any such adaptation in the commit
   message and the ledger note.
6. Format, build, test and install as the touched area requires
   (`development-workflow.md`, the feature documents), then run the item's
   `claude_notes` checks and list the manual checks for the user.
7. Record the decision in the ledger below in the same change, with the
   Solstice commit SHA after the amend of step 4. Update
   `feature-inventory.md` only when the adoption changes a Solstice touch
   point.

## Rejecting or holding an item

When the user rejects or holds an item, add its commits to the ledger with
`rejected` or `held` and the user's reason in the note. Nothing else
changes. A held item that is later adopted or rejected gets its row updated.

## Ledger

One row per upstream commit, full 40-character SHA. `collect.py` reads this
table from `main`: commits marked `adopted` or `rejected` (and upstream
backports whose `cherry picked from` line names them) are not reported
again. `held` rows stay candidates, so the next report re-checks them.

Decision values: `adopted`, `rejected`, `held`. The Solstice commit column is
the adopting commit (`-` otherwise). The 2026-W42 rows give the commits on
`main` after the 2026-10-19 author rewrite; the pre-rewrite SHAs are in
[the decision page](wiki/decisions/upstream-selective-intake.md).

| Item | Upstream commit | Branch | Decision | Solstice commit | Date | Note |
| --- | --- | --- | --- | --- | --- | --- |
| U-2026W42-01 | `653c3b6bb7f7bbb43821a886fb9d71de241e0d90` | krita/6.0 | adopted | `fa988b9f36` | 2026-10-14 | Relax an assert to a safe assert in KisResourceThumbnailCache |
| U-2026W42-02 | `efabcb3781ee37b7d9e83276a9b280f1c6700e00` | krita/6.0 | adopted | `00bdbc4e36` | 2026-10-14 | Disable left-click scrolling on animation curves |
| U-2026W42-03 | `65ad64022b39bede8697e13b7be354d5b7adac66` | krita/6.0 | adopted | `e2b788f4cc` | 2026-10-14 | Fix invalid widget class name |
| U-2026W42-04 | `c21eee1b878b2c24c86e1685960ee94412141e08` | master | adopted | `e536c7ebfa` | 2026-10-14 | Fix conditions for 4-point transformation |
| U-2026W42-04 | `3ee2270d8ead36966a055ab72265b8d767d162b8` | master | adopted | `f5f9a771ad` | 2026-10-14 | Make perspective transform build under Qt5 again |
| U-2026W42-05 | `4bdaa2f4ac08e0cba011f2c6e561e005d1639f23` | master | adopted | `01c5c30ec0` | 2026-10-14 | Fix horizontal scrolling with the second mouse wheel |
| U-2026W42-06 | `fa7e98c931d646e7d7f52188c5b414cf6b5ddff2` | master | adopted | `6a385a0f23` | 2026-10-14 | Save and load the collapse state of layer groups to PSD files |
| U-2026W42-06 | `496f786bdb7cbbe6db0657f757c46e023c9f47e3` | master | adopted | `6cebbc0dc3` | 2026-10-14 | Implement layer locking read/write in the PSD format |
| U-2026W42-06 | `4216dd347f843d59ca51c1e097a0dc8af7c753aa` | master | adopted | `51e4754500` | 2026-10-14 | [psd] Add a unittest for user-lock and collapsed PSD fields |
| U-2026W42-07 | `8972b631af37631af33c480741d18deb7b6b1565` | krita/6.0 | rejected | - | 2026-10-14 | Add miscellaneous frame icons; user: not adopted (recommendation consider) |
| U-2026W42-07 | `b4960514a46f9dec6004e87ea8294debb50149cb` | krita/6.0 | rejected | - | 2026-10-14 | Add isolate group / layer icons; user: not adopted (recommendation consider) |
| U-2026W42-07 | `fa1e3484ff8f1b06e654e64747c1594bc0fd62c6` | krita/6.0 | rejected | - | 2026-10-14 | Add brush option slider 1-5 icons; user: not adopted (recommendation consider) |
| U-2026W42-07 | `6ef66b905a44bc7a63911488ffd099eed91bf882` | krita/6.0 | rejected | - | 2026-10-14 | Add and revamp increase/decrease property icons; user: not adopted (recommendation consider) |
| U-2026W42-07 | `eb9f1bcabb882e0e1e8ef5ed1427843607eb0187` | krita/6.0 | rejected | - | 2026-10-14 | Remove trailing spaces from svg-icons.qrc; user: not adopted (recommendation consider) |
| U-2026W42-07 | `89e8c5d17a169d456cc6d16dadad44f5e6348aab` | krita/6.0 | rejected | - | 2026-10-14 | Add 16px frame icons for frame icons; user: not adopted (recommendation consider) |
| U-2026W42-07 | `a7809adb610ab565fd05b2d0fe2fbf2d71129699` | krita/6.0 | rejected | - | 2026-10-14 | Add pin to timeline icon; user: not adopted (recommendation consider) |
| U-2026W42-07 | `7c5fe72b750beda115ab2e5c0cdee4e9f2d87c85` | krita/6.0 | rejected | - | 2026-10-14 | Add wrap direction icons; user: not adopted (recommendation consider) |
| U-2026W42-08 | `303407ff4f8b79a5893328c9daeed047e0aec283` | master | rejected | - | 2026-10-14 | Use an image job for capturing recorder frames; user: not adopted (recommendation consider) |
| U-2026W42-08 | `9f92f4cde35b226fcc9a8ceb2d7cab7fba6b33d3` | master | rejected | - | 2026-10-14 | Allow more tool during recording; user: not adopted (recommendation consider) |
| U-2026W42-08 | `0ece3d797416a4e5ae96ee3c8c6903b6c7789703` | master | rejected | - | 2026-10-14 | Prevent writers from quiting while a job is pending; user: not adopted (recommendation consider) |
| U-2026W42-09 | `c9c44bee771357b8339c6a12d3022bb136d9e3b7` | master | rejected | - | 2026-10-14 | Added Bayer dithering option to Gradient Tool; user: not adopted (recommendation consider) |
| U-2026W42-10 | `6d451f2e9d5a48541bb7e2484fd74522779d2bb2` | master | rejected | - | 2026-10-14 | Consolidate brushtip export widgets; user: not adopted (recommendation consider) |
| U-2026W42-10 | `4c2d9a51dcb044a34877d061f8c84a5c5adc146c` | master | rejected | - | 2026-10-14 | Remove unused parameter; user: not adopted (recommendation consider) |
| U-2026W42-11 | `c42f07284f23f96d2fcbb0400133acef2d69c4cf` | master | rejected | - | 2026-10-14 | ENHANCEMENT: Expose the live brush position to Python scripts; user: not adopted (recommendation consider) |
| U-2026W42-11 | `5d79890f9e340138bd6e8532db0b35f85dd15d34` | master | rejected | - | 2026-10-14 | Fix formatting.; user: not adopted (recommendation consider) |
| U-2026W42-11 | `961b654161ded8f6321e4bb3955321d35c0d3578` | master | rejected | - | 2026-10-14 | Add Python API for input-aware brush strokes; user: not adopted (recommendation consider) |
| U-2026W42-11 | `c7b05604b38f4cc038a89d4569ddbc5b5564397a` | master | rejected | - | 2026-10-14 | Python: Rename paintStroke to paintPolylineStroke.; user: not adopted (recommendation consider) |
| U-2026W42-12 | `a89867be92a62d36272ceca066bce84a629edfcc` | master | rejected | - | 2026-10-14 | Remove all uncertain plural forms from translatable strings; user: not adopted (recommendation consider) |
| U-2026W42-13 | `b16bd1a171a66d534df5c7cd8f8cb08d62ab1132` | master | rejected | - | 2026-10-14 | Use popup flag for color picker popups on all platforms; user: not adopted (recommendation reject) |
| U-2026W42-13 | `fea0d876f7a943a3f27404f693e53b525bd50040` | master | rejected | - | 2026-10-14 | Fix positioning of the color preview popup on Wayland; user: not adopted (recommendation reject) |
| U-2026W42-14 | `8d9ed135b4a066f3aed2416aa49c4ccca71048ed` | krita/6.0 | rejected | - | 2026-10-14 | Update AppData to point to 5.3.4.1; user: not adopted (recommendation reject) |
| U-2026W42-15 | `1cb2aa1a7cbc6471c7da7977b0ad956b8ea19aab` | master | rejected | - | 2026-10-14 | Drop obsolete FOUND_VAR args to find_package_handle_standard_args; user: not adopted (recommendation reject) |
| U-2026W42-16 | `c523e544bcbb3b69fcce12abf9257faeac952a95` | master | rejected | - | 2026-10-14 | tmp commit; user: not adopted (recommendation reject) |
| U-2026W42-16 | `b116b2e79327e9dee30b0baa1ac99ebc40ab134c` | master | rejected | - | 2026-10-14 | Add brush option slider 1-5 icons; user: not adopted (recommendation reject) |
| U-2026W42-16 | `7de61db1d64bc2b2faa0a087417df1bde5f0cf4b` | master | rejected | - | 2026-10-14 | clean up svg-icons.qrc; user: not adopted (recommendation reject) |
| U-2026W44-01 | `630b6a20d476d697453fc24e1c952148e3007abb` | master | adopted | `012e8625a1` | 2026-10-26 | Rewrite KisClipboard to handle non-transparent pixels; manual port (builds on rejected U-2026W42-10 `6d451f2e9d`); the Solstice empty-clipboard guard and its test are kept |
| U-2026W44-01 | `74fa6fec164e8c925f5f95e230eb9b02582c0a17` | master | adopted | `0f188ca7ad` | 2026-10-26 | Add unittest for Clones and Masks copying |
| U-2026W44-01 | `bf1cb53b03946138c6649b7b1a0d2c433d4cb874` | master | adopted | `09e1e30abc` | 2026-10-26 | Fix "Paste at cursor" action |
| U-2026W44-01 | `28bbeb6483dfdb64d7800187a57ec45662b6f733` | master | adopted | `5b48af5e48` | 2026-10-26 | Fix copying of data from animated layers |
| U-2026W44-01 | `435dd4989f6110a0ff76722206b58deb1ef2f1be` | master | adopted | `b2814855db` | 2026-10-26 | Fix pasting clips which are out-of-bounds of the image |
| U-2026W44-01 | `879f1d35d492801243f0d8b57b65a2814227a74b` | master | adopted | `df66b1f053` | 2026-10-26 | Fix build on Qt5 |
| U-2026W44-01 | `4fbea101d5002f15d8c5765e851376ce0636a5e0` | master | adopted | `a207d555f6` | 2026-10-26 | Detach Custom and Clipboard Image dialog defaults |
| U-2026W44-01 | `178da930544f69f0a12438d08a1f230382ddd8fd` | master | adopted | `94bc3c9bdd` | 2026-10-26 | Add handling of "application/x-qt-image-has-alpha" |
| U-2026W44-01 | `0a84c23fe55be3928cb5b0bfeffbecfb05031e23` | master | adopted | `bdbec24818` | 2026-10-26 | Don't create undo command for Clipboard Copy actions; needs `READ_ONLY_ACTION`, adopted from `a46d36546f` (row below) |
| U-2026W44-01 | `903a17397f5fbe8a26c41562659febfa2f7fb5a5` | master | adopted | `d9725fbbae` | 2026-10-26 | Unbreak KisClipboardTest |
| U-2026W44-01 | `a46d36546f878fd80dc9073e827e06cb3deb44b9` | master | adopted | `5042096ec8` | 2026-10-26 | Fix compression of CLL calculation action; adapted: prerequisite of `0a84c23fe5`, only the KisProcessingApplicator `READ_ONLY_ACTION` flag is adopted (no CLL calculation changes, no command id in `runSingleCommandStroke()`) |
| U-2026W44-02 | `80f91a53ffacfa8eda3d4f3bef74753b31891379` | master | adopted | `b773268ed8` | 2026-10-26 | Don't try to use mime data with pointers it is comes from clipboard |
| U-2026W44-02 | `820fee34f43f2d95f30fd5ccbda7907040c698a2` | master | adopted | `c7e6d78e39` | 2026-10-26 | Don't try to read image pointer until PID is verified |
| U-2026W44-03 | `9735e24058edbfc90e774d4679f4fcf25196f58d` | master | adopted | `96a401669f` | 2026-10-26 | Fix crash in color palette when the palette is not initialized |
| U-2026W44-03 | `a21f7f930fa501716ab6c15dbd34b8fd9b9d5fb2` | master | adopted | `14fd8a4904` | 2026-10-26 | Fix (partially) enabled state of the buttons in Palette docker |
| U-2026W44-03 | `23d555e5912e01661580da9200fcb08c73e29fa2` | master | adopted | `f8f47f6d8e` | 2026-10-26 | Fix crash when trying to export non-existing palette |
| U-2026W44-04 | `58df841d9da730956b35558a459834f7d18eb6eb` | master | adopted | `d2fc389852` | 2026-10-26 | Fix possible out-of-bounds read when loading a Paint Shop Pro palette |
| U-2026W44-05 | `46f8ef51c5f55bef469682f4c824b33136084213` | master | adopted | `2daacf0a20` | 2026-10-26 | Avoid allocations bottle-neck on Widnows |
| U-2026W44-05 | `e09952bcadfcb7bc709448fc00f41c344c44004a` | master | adopted | `87ce85fb1d` | 2026-10-26 | Fix reference counting in KoCachedColorConversionTransformation; adapted: destructor resets the std::optional fast-path storage (upstream clear() needs the KisRotatingCache refactor) |
| U-2026W44-06 | `6f43b89f81387a49136222bdc247bf0671e00e75` | master | adopted | `813d933611` | 2026-10-26 | Fix updates on copy-paste of shape layers with resolution change |
| U-2026W44-06 | `5d08fd57d0f85e6167ba00b03291d716d0ce5181` | master | adopted | `4f6742c67a` | 2026-10-26 | Fix copy-pasting of shapes between vector layers and selections |
| U-2026W44-07 | `fb9e0cd8933f4e23fb61061de0053a7bd261396c` | master | adopted | `b2e5e2ee6e` | 2026-10-26 | Fix being impossibility to clone-paste frames multiple times |
| U-2026W44-08 | `7b12d5ce4e57da136c32c2f4cc63156238c6ec6e` | krita/6.0 | adopted | `91498a6a3e` | 2026-10-26 | Remove some extraneous padding from text properties docker.; backport of master 517524af30 |
| U-2026W44-09 | `cc294cad7493cb9c610a2336c3b1e0aa5b6efd4c` | master | adopted | `03c5106211` | 2026-10-26 | Fix autocomplete to be less aggressive in the font dropdown. |
| U-2026W44-10 | `06cec84485828e6a557bd0db433dca95fdd72b96` | master | rejected | - | 2026-10-26 | Add basic gamut mapping filter to Krita; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `375b7f34dadc6c7dab5e12efa938582306decd47` | master | rejected | - | 2026-10-26 | Implement basic Reinhard tonemapping.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `d1870b48993f34f177e9279b4547940d110ccd73` | master | rejected | - | 2026-10-26 | Add config widget to tone gamut map filter.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `90134ee75ba329d771e8dc67dab8a630b60e01aa` | master | rejected | - | 2026-10-26 | Implement extended reinhard, so we can control the white-brightness.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `d627c35dd41b060257e79a9dcf271113a1d1718c` | master | rejected | - | 2026-10-26 | Cleanup gamut mapping adjustments, implement ICtCp and OkLab gamut mapping.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `9f395628eb1fb0e963f52ca76d8552af07406708` | master | rejected | - | 2026-10-26 | Simplify the tonemapping adjustment; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `972152a26bc2301a5c1f136327d1ca9fe016615d` | master | rejected | - | 2026-10-26 | Implement piecewise filmic tone mapping.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `dd2d2236ab43b9f288c2bf39391b8b9f9f921700` | master | rejected | - | 2026-10-26 | Fix qt5 build.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `467c4b0f0af3bf11b5d44746b8c8b73cccbde286` | master | rejected | - | 2026-10-26 | Fix build on windows; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `49fa7615f71ad44d4b5b351fccf0cff805b22f12` | master | rejected | - | 2026-10-26 | Fix some bugs in piecewise filmic, improve ui with tool tips.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `b08e49cbada9d9d844745ce57eb5f1d7a9041557` | master | rejected | - | 2026-10-26 | Fix memory leaks in the gamut and tone map adjustments.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `a5d41cdf5a206f3989a55eda1908295a6d52a356` | master | rejected | - | 2026-10-26 | Add a cusp based gamut mapping method.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `59d97c3cc219c57332461797a97a24c4bac4cd3e` | master | rejected | - | 2026-10-26 | Ensure that generated cusp will use the full range of a channel.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `ac44c1630e784030ad159bd729b549d1ae2e2ff0` | master | rejected | - | 2026-10-26 | Remove delta E2000 implementation, as it is buggy and unused.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `f987fb4e735794b208fb17bc109de3c030f48b2a` | master | rejected | - | 2026-10-26 | Fix cusp mapping mode to work properly with magentas.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `c4efc7dcf44a72d0ffee3f5b43948eb14827366c` | master | rejected | - | 2026-10-26 | Move the cusp gamut map code so it works better with gradients.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `f0745da86eab4baf21101b4cd7ad811d830e5e17` | master | rejected | - | 2026-10-26 | Use relative colorimetric for cusp map creation.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `76b6e32208136cd6eb0681cd271223319b116bb4` | master | rejected | - | 2026-10-26 | Make the axis values on the tone curve widget configurable.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `7e5cdfd39e425e0bd583421a9d6e6d67de96e229` | master | rejected | - | 2026-10-26 | Fix qt5 build by using qmin correctly.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `eea041949d59bba6128df4ca73cad7d8c961046e` | master | rejected | - | 2026-10-26 | Try to fix magentas in LAB a little better.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `99c4c2226d4dfc18555ce1afeb057f827361ef40` | master | rejected | - | 2026-10-26 | Remove excessive copying in KoGamutMappingUtils::cuspForHue; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `5dfe4f8c6f9b66589d463f53e162f21a2734ca22` | master | rejected | - | 2026-10-26 | Fix allocations in tonemapping filter; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `c9fb938f24aaf23e24ba5235c14687af70bb9670` | master | rejected | - | 2026-10-26 | Remove usage of QVector<float> in the helper functions.; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `eb8d74773adba86fd2f77a4075b5381a2b9449d2` | master | rejected | - | 2026-10-26 | Fix slowdown in delta-e tonemapping method; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-10 | `2ca1afd42d4a8a5a5e937931bb8f9ce229a23048` | master | rejected | - | 2026-10-26 | Move KisRotatingCache to a separate file and add a unittest; user: not adopted; new CPU-only tone/gamut mapping filters, master only (recommendation consider) |
| U-2026W44-11 | `e4059e83fedcc0372b45c685a79f93a52ea21afd` | master | held | - | 2026-11-09 | Don't use str.toLower() in KoFFWWSConverter::searchNodes(); user: hold until 2026-11-23 (28-day limit), then reject unless upstream fixes it. The chain `e4059e83` → `a62eacc82f` → `ec6a328c80` applies cleanly on main b7455e411a, but TestSvgText on Linux: master-only prerequisite (2026-08-25) that the W46 report missed; main 158 passed / 69 failed, chain 140 / 87 (every family lookup returns the first font in the database; "Ahem" not found), chain with `compare(...) == 0` in `presentInLocalizedNames` 148 / 79 (width and oblique selection still worse; `a62eacc82f` also changes the matching rules). Upstream master still has the inverted compare on 2026-11-09 |
| U-2026W44-11 | `a62eacc82f4a4b3e6e0ee639f9199e51f77d0146` | master | held | - | 2026-11-09 | Avoid copies in KoFFWWSConverter::searchNodes(); user: hold until 2026-11-23 (28-day limit), then reject unless upstream fixes it. The chain `e4059e83` → `a62eacc82f` → `ec6a328c80` applies cleanly on main b7455e411a, but TestSvgText on Linux: main 158 passed / 69 failed, chain 140 / 87 (every family lookup returns the first font in the database; "Ahem" not found), chain with `compare(...) == 0` in `presentInLocalizedNames` 148 / 79 (width and oblique selection still worse; `a62eacc82f` also changes the matching rules). Upstream master still has the inverted compare on 2026-11-09 |
| U-2026W44-11 | `ec6a328c805b397dddbacd48d5e1a950540c0792` | master | held | - | 2026-11-09 | Prefer full matches over partial matches when searching fonts.; user: hold until 2026-11-23 (28-day limit), then reject unless upstream fixes it. The chain `e4059e83` → `a62eacc82f` → `ec6a328c80` applies cleanly on main b7455e411a, but TestSvgText on Linux: main 158 passed / 69 failed, chain 140 / 87 (every family lookup returns the first font in the database; "Ahem" not found), chain with `compare(...) == 0` in `presentInLocalizedNames` 148 / 79 (width and oblique selection still worse; `a62eacc82f` also changes the matching rules). Upstream master still has the inverted compare on 2026-11-09 |
| U-2026W44-12 | `2687e5d4b4c7854439b6d327b2aac133a987c734` | master | rejected | - | 2026-10-26 | News notification Feature; user: not adopted; conflicts with the Solstice two-part News area (recommendation consider) |
| U-2026W44-13 | `ebc6d1074dd1a32997a9553a95116705e0a4d669` | master | rejected | - | 2026-10-26 | Expanding Recent Document; user: not adopted; conflicts with the Solstice welcome page (recommendation consider) |
| U-2026W44-14 | `256654ff31e91e38644599498570e86c01768dad` | master | rejected | - | 2026-10-26 | Use native color picking api for screen color sampling; user: not adopted; Qt's Windows QPA has no ColorPicking capability (recommendation reject) |
| U-2026W44-14 | `6dd0044ee17c12d23bd70af011a45ccecbcb6b17` | master | rejected | - | 2026-10-26 | Don't skip native color sampling if "real canvas sampling" is on; user: not adopted; Qt's Windows QPA has no ColorPicking capability (recommendation reject) |
| U-2026W44-14 | `da7c64398edcb3c2fb9cf1815f8ee06987df5301` | master | rejected | - | 2026-10-26 | Fix color space of the natively picked color; user: not adopted; Qt's Windows QPA has no ColorPicking capability (recommendation reject) |
| U-2026W44-15 | `1e79bbd698a76f72119dfe4ea27abece20f85f33` | master | rejected | - | 2026-10-26 | Refactor KoToolManager to belong to KisViewManager; user: not adopted; large refactor, conflicts with Document tool state (recommendation reject) |
| U-2026W44-16 | `c8028b3e2e0d985ae181a0d66aeafed698663445` | master | rejected | - | 2026-10-26 | Fix DBus (and global menu) initialization broken by probing; user: not adopted; Linux DBus initialization only (recommendation reject) |
| U-2026W44-16 | `be4c3b951ee5230d413e2a67698203946e19733f` | master | rejected | - | 2026-10-26 | Fix compilation on Qt5; user: not adopted; Linux DBus initialization only (recommendation reject) |
| U-2026W44-17 | `b5dc03a078f88bc7cd7db33f865b7ef38bcd9dcc` | krita/6.0 | rejected | - | 2026-10-26 | Add icons for timeline column actions; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-17 | `2fb4d3298af33f018ee6ab456fd72061ae23ede6` | krita/6.0 | rejected | - | 2026-10-26 | Add icons for set start/end time and clear cache; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-17 | `9fb9e652d64b146b2dfb2e36afa966ec9ae4959e` | krita/6.0 | rejected | - | 2026-10-26 | Restore SPDX header in svg-icons.qrc; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-17 | `b735f55abeeccfb1a703abfef0e5cc5470286ea3` | krita/6.0 | rejected | - | 2026-10-26 | Add 16 px copy/paste icons; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-17 | `3fe9854445b63059bbe5be183b5499e277f2cc39` | krita/6.0 | rejected | - | 2026-10-26 | Revamp open-recent icon; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-17 | `ce744c58a57ccac9ddf1e79d0151e8c673a428c7` | krita/6.0 | rejected | - | 2026-10-26 | Fix typo in icon file name; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-18 | `e3a173fdd9e77ac3edcd1ee071bcd494d9753a04` | master | rejected | - | 2026-10-26 | Add icon for script action group; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-18 | `c2142d5e1738f95857a506b4bd3fbde161cf2c82` | master | rejected | - | 2026-10-26 | Fix typo in svg-icons.qrc; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-18 | `ed72aaa35422ef2f89e31bc34eca976c150385f4` | master | rejected | - | 2026-10-26 | Fix typo in icon file name; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W44-19 | `cab187c0245bbd640de5221214046311012af63e` | krita/6.0 | rejected | - | 2026-10-26 | Fix horizontal scrolling with the second mouse wheel; user: not adopted; backport of adopted U-2026W42-05 (already in Solstice) (recommendation reject) |
| U-2026W45-01 | `e685addc17238cf64e5d222692e256890d7b1de7` | krita/6.0 | adopted | `4bb25c42d3` | 2026-11-02 | More closely follow GIMP's standard when loading GIMP palettes; backport of master 88f48399e5; fixes the crash on a `Name`/`Columns` line without `:` and loads version 1 palettes. Behavior change: only `Name: ` and `Columns: ` (GIMP's spelling) are read; a nonstandard name line now leaves the name to the file name |
| U-2026W45-01 | `331d257605692e2323979d6e00f2210c5fd9df1d` | krita/6.0 | adopted | `9fdcdb9757` | 2026-11-02 | Expand unittest for loading GIMP GPL palettes; backport of master fb15b19d0d |
| U-2026W45-01 | `41370eaf4a755f0d960f3b628318595930e8b4d7` | krita/6.0 | adopted | `368bae4aae` | 2026-11-02 | Use QFileInfo::baseName() instead of manual path parsing; backport of master 17470387bc |
| U-2026W45-01 | `38d3ce6c43f412bc98e1fb360ee59a51847c3c15` | krita/6.0 | adopted | `f88428d800` | 2026-11-02 | Delete now unused "gimp.gpl" test data; backport of master 6e8ff9b996 |
| U-2026W45-02 | `751b541da8ae116048a890f6231dd2450881d886` | krita/6.0 | adopted | `742f94d555` | 2026-11-02 | Don't crash reading invalid CFA patterns; checked on Linux with a JPEG whose CFAPattern is ASCII (logged and ignored, import continues) |
| U-2026W45-03 | `8fe1eae037024a8fdca8e22af9076d36ed76c23f` | krita/6.0 | adopted | `433539efe5` | 2026-11-02 | Properly reset color selector self set flag; external color changes now reach the advanced color selector right after a pick instead of after the pointer leaves it |
| U-2026W45-03 | `3ec9c5b8fb6fcac9601717e93159c2db54a211d2` | master | adopted | `433539efe5` | 2026-11-02 | Same change on master; not applied: its preimage contains the rejected U-2026W42-13 commits, the krita/6.0 commit (row above) was applied instead |
| U-2026W45-04 | `a4fc11b936d666c307385522eca5cdc845b8e6f2` | krita/6.0 | adopted | `441e5dccf3` | 2026-11-02 | fix improper color triangle rendering at document creation; adapted: trailing whitespace removed |
| U-2026W45-05 | `6e88a87d03bc4171f2475e7da603cb138d80d2b4` | krita/6.0 | adopted | `f25abe818a` | 2026-11-02 | Add missing action XML data; the 23 new `action`-context strings translated in `9dd0e6ec09` (zh_CN, ja). Behavior changes: five Python plugin actions need an open image; the action ID `assing_profile_to_image` became `assign_profile_to_image` (a shortcut on the old ID is lost) |
| U-2026W45-06 | `fbd5e1f712bacc941736353a1a665012973858c8` | master | held | - | 2026-11-16 | Replace toLower() with compare() (seven files; the `HACKING` hunk conflicts and would be dropped); user: hold until 2026-11-23 and decide together with U-2026W44-11: same `KoFFWWSConverter.cpp`, and the same kind of rewrite introduced the inverted compare there; measure `TestSvgText` first (recommendation consider, soak_until 2026-11-16) |
| U-2026W46-01 | `bfb15bb92279c7f45615cb2914998005d54f6a7b` | master | held | - | 2026-11-09 | Use theme for Log Viewer log text colors; user: hold until soak_until 2026-11-23 (master-only fix; recommendation adopt) |
| U-2026W46-01 | `08aca5ef2d5c65f25775ec47ccc9d9762086c3d6` | master | held | - | 2026-11-09 | Use theme for Recorder thread indicator colors; user: hold until soak_until 2026-11-23 (master-only fix; recommendation adopt) |
| U-2026W46-01 | `1cb90830faec685da6aef4557d5db6d49c934447` | master | held | - | 2026-11-09 | Don't use KColorScheme on Qt5; user: hold until soak_until 2026-11-23 (master-only fix; recommendation adopt) |
| U-2026W46-02 | `3414f54dd640bf6885eaecb4f3ae7ae148950947` | master | held | - | 2026-11-09 | Don't hardcode link text colors; user: hold until soak_until 2026-11-23 (master-only fix; recommendation adopt) |
| U-2026W46-09 | `ba75bb91bec0df44251c96cebec98fc0479f42a6` | krita/6.0 | rejected | - | 2026-11-09 | Add selection mode icons to their actions; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W46-09 | `cc32f3dbeaf7d844fe2926bd5bf4c6cfaff3a18a` | krita/6.0 | rejected | - | 2026-11-09 | Add export/import variations converting to 16px; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W46-09 | `15a27ab5e5ad16e90010ebe5048c0a5f74086c10` | krita/6.0 | rejected | - | 2026-11-09 | Add icons for cut, copy and paste variations; user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W46-09 | `f5d41b2af57ceb71dc55010173fc4911602a65ff` | master | rejected | - | 2026-11-09 | Add icons for cut, copy and paste variations (master version of `15a27ab5e5`); user: not adopted; icons, same as U-2026W42-07 (recommendation reject) |
| U-2026W47-01 | `95a027de92e5eb0852b11b1fb2844d925aab56de` | master | adopted | `f9c6e93a02` | 2026-11-16 | Fix an assert when the system requests "application/zip" mime type; `serializeToNativeByteArray()` now restores `savingImage` (BUG 528540, 528539) |
| U-2026W47-02 | `1d5f8db3473f58b7377e3ce2883a46d5b64dbbe6` | krita/6.0 | adopted | `73c3ccfef3` | 2026-11-16 | Don't mark the eraser presets as dirty on activation; master version d723b77604 |
| U-2026W47-03 | `d3c4139da3dd68b057812492a8e4dda098f9ae1f` | krita/6.0 | adopted | `ab01e68985` | 2026-11-16 | Fix MyPaint brushes not to be set dirty on activation; master version 101db0a1b3 |
| U-2026W47-04 | `0ad7895407b7de242b5b9438ea2c3c979507e6d2` | master | held | - | 2026-11-16 | Fix font family selection by using compare correctly.; user: hold; fix for the inverted compare that held U-2026W44-11 `ec6a328c80` introduced, applies only on that chain; decide with it on 2026-11-23 by re-measuring `TestSvgText` (recommendation consider, soak_until 2026-11-30) |
| U-2026W47-05 | `6cfee81a099d3131366644026f74b3c825f562c3` | master | held | - | 2026-11-16 | Fix remainder non-color-managed lines in the assistants.; user: hold until an upstream release; follow-up of unadopted U-2026W46-08 `493473492e` (recommendation consider) |
| U-2026W47-06 | `3f2dcd8dc2e20a3ce0624df4cc8e412eda155e54` | master | held | - | 2026-11-16 | Fix new 3-point ellipse creation dots to be HDR-color managed.; user: hold until an upstream release; follow-up of unadopted U-2026W45-10 3-point ellipse mode (recommendation consider) |
| U-2026W47-07 | `cdb06f48e47a25f8aa25c42b6a92501c074b1c7a` | master | held | - | 2026-11-16 | Reconnect disconnected unit tests; user: hold until an upstream release; test infrastructure only, the brushhud hunk conflicts (docker removed) (recommendation consider) |
| U-2026W47-07 | `70b9b38db4031a1fa9558867be056396f7022c97` | master | held | - | 2026-11-16 | Fix Qt6 build; user: hold until an upstream release; test infrastructure only, the brushhud hunk conflicts (docker removed) (recommendation consider) |
| U-2026W47-08 | `f00afb2d204f23427a44f6c50d1925fa3389ca09` | master | rejected | - | 2026-11-16 | Initial brush Stroke Preview implementation; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `bd5ef7b8485ac23c85ae8e71359d8f4e3d72cfd6` | master | rejected | - | 2026-11-16 | Fix stroke preview thumbnails when using Ctrl+Scroll; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `caad8d3f14707d66d83adfb5a9d987c27446983c` | master | rejected | - | 2026-11-16 | Remove slotCanvasResourceChanged from brush preveiw cache; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `4133b31e3b936993b4dca39b76cbfd16b3f9159d` | master | rejected | - | 2026-11-16 | Update the entire viewport when recreating strokes; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `2fba3233dfc723fe5088e2d8d208224bd19483d6` | master | rejected | - | 2026-11-16 | Generate previes on demand instead of loading them all at once; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `1c898feffd03d256630e91bbeda104a932f1c17c` | master | rejected | - | 2026-11-16 | Add thumnail and preview, brush display option; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `57d86c59e178edd1d9258cfba8e0cd69ca438a6b` | master | rejected | - | 2026-11-16 | Default to thumbnail and preview brush display; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `30e84075405ea0209c9f29ecf4ff8f954bc477b3` | master | rejected | - | 2026-11-16 | Get rid of some QImage&; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `6a79146f459cf44f59a04b124bfe9fe927bf053d` | master | rejected | - | 2026-11-16 | Fix brush icon display on high dpi; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `0b8e02f5eea7208ad2bf5d602942cb4bcfa473ea` | master | rejected | - | 2026-11-16 | Fix brush previews sometimes generating blank; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `f0cc1e6340a94719f94ff08ca2681858699ac3c8` | master | rejected | - | 2026-11-16 | Add a queue system for preview generation; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `73b82028e167a31a27c60b9da3061226aed3881e` | master | rejected | - | 2026-11-16 | Fix fractional HiDPI for stroke preview placeholders; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-08 | `216446ec9a2c22488cd971581c7abcf45119588a` | master | rejected | - | 2026-11-16 | Fix Qt5; user: not adopted; upstream Brush Stroke Preview would replace the Solstice implementation (recommendation reject) |
| U-2026W47-09 | `4691bddc64a573b7cbd80d94a44bbc25207b0dea` | krita/6.0 | rejected | - | 2026-11-16 | Auto-generate version variables for build.gradle; user: not adopted; Android packaging only (recommendation reject) |
| U-2026W47-09 | `842857d4f13a18e35d23c154bd3d83e30128a65f` | krita/6.0 | rejected | - | 2026-11-16 | Don't generate version.properties in the source tree; user: not adopted; Android packaging only (recommendation reject) |
| U-2026W47-09 | `2079dbca3582ab7d1dea7a19f65ab5d043921aa8` | master | rejected | - | 2026-11-16 | Auto-generate version variables for build.gradle; user: not adopted; Android packaging only (recommendation reject) |
| U-2026W47-10 | `ce9e21c192fbe7a2944fa831e3a215321721a68b` | krita/6.0 | rejected | - | 2026-11-16 | Add icons to color-shift actions; user: not adopted; icons, same as U-2026W42-07; master version f260d45238 (recommendation reject) |
| U-2026W47-11 | `9e592b28b2a6b17294ecc76a02e2cd1129b94525` | master | rejected | - | 2026-11-16 | Remove reference to non-existent directory; user: not adopted; cleanup only (recommendation reject) |
| U-2026W47-12 | `20d2a5dee3ed6e195269070b01c88a2676c95e94` | master | rejected | - | 2026-11-16 | Remove unused leftover .cpp/.h files; user: not adopted; cleanup only (recommendation reject) |
| U-2026W48-01 | `4ba38e812807806b53307afc580228469398aab3` | krita/6.0 | adopted | `61f451e964` | 2026-11-27 | Queue received remote messages during startup (BUG 523713); `krita/main.cc` conflicted on the reformatted connect line only, the connect moved after `app.start()` and `setSingleApplicationReady()` added as upstream does |
| U-2026W48-02 | `bcaeadd74e1897d5f674f65ae01ffe488ae904ce` | krita/6.0 | adopted | `3591fae6e8` | 2026-11-27 | Don't clamp colors to unitValue in the 32bit float copy blending mode (BUG 528879); backport of master a301f4ff4e. Solstice follow-up `cd141a5afe`: upstream also changed the NaN substitute to the channel maximum, which writes FLT_MAX into the colour of fully transparent pixels (0/0 in the vectorised path); it writes zero instead, as the scalar path does |
| U-2026W48-03 | `c8efd8e52653cd0388d790ec6469aaa3c52913b5` | krita/6.0 | adopted | `b2c6c70d0c` | 2026-11-27 | Fix Chinese and Japanese if no specific language is selected |
| U-2026W48-03 | `419677ba0622e168c028f2ce4fd4f477abe18cb3` | master | adopted | `42ce7cce0c` | 2026-11-27 | Use the correct language code for mainland chinese (BUG 528901); applied by hand to the reformatted language array |
| U-2026W48-03 | `d90f7faf3f5de68ba90de274d3aaa62a7ea6ff9a` | master | adopted | `a835a4f3fa` | 2026-11-27 | Fix fetching japanese news; applied by hand to the reformatted language array. Solstice follow-up `5b1492d66a`: a `FetchNewsLanguages` list saved with the old codes `jp` / `zh` is rewritten to `ja` / `zh-cn` when read |
| U-2026W50-01 | `e03dfdcbfddd4a563bab7e77ba051cc5bc85516f` | krita/6.0 | adopted | `debdcffe9e` | 2026-12-08 | Fix a refcycle in KisOverlayPaintDeviceWrapper (color smudge with a lightness map tip leaked); master version 5eafdfc772. Applied cleanly; the trailing space upstream left after `this->source();` in `writeRects()` is removed. Every wrapper's device is owned elsewhere (interstroke data is not copied with a device) |
| U-2026W50-18 | `c123ed6556ab82f0c1c181df4bb3ad9a1bcaf418` | master | adopted | `9fefe12459` | 2026-12-08 | Fix crash when saving an image with a vector layer (BUG 527561): no cache reset while a vector layer is initialized. Conflict only in the placement of `slotImageResolutionChanged()` beside Solstice functions; the Solstice fix of 2026-11-18 for the same path (`copyResolutionFrom()`, the empty-update filter, the deferred repaint in `KisShapeLayerCanvas::setImage()`) stays |
| U-2026W50-04 | `6020cb01c8c23db7e15616a8ae3decbc22f9cca5` | master | adopted | `2e804894f4` | 2026-12-14 | Clear interaction strategy before creating command (BUG 528799); adopted as its krita/6.0 backport U-2026W51-02 (same patch-id; the backport has no `cherry picked from` line, so this row keeps the master commit from being reported again) |
| U-2026W51-01 | `5d3d71ce6c819630720797884202fe88121d88af` | krita/6.0 | adopted | `99c0ce3c93` | 2026-12-14 | Fix crash when activatedToolProxy is null (BUG 528462): `KisToolInvocationAction::activate()` checks the proxy as `deactivate()` already did; master version fc45c4de26. Applied cleanly; `if(` spaced as clang-format does |
| U-2026W51-02 | `731780bee2b4cd545c118d9b5389dc2d53b5f313` | krita/6.0 | adopted | `2e804894f4` | 2026-12-14 | Clear interaction strategy before creating command (BUG 528799): `KoInteractionTool::mouseReleaseEvent()` clears `currentStrategy` before finishing it; master version 6020cb01c8 (U-2026W50-04). Applied cleanly |
| U-2026W53-01 | `5464275c6fa09f798867815c3d601e41be6ea593` | krita/6.0 | adopted | `21ac4ee08c` | 2026-12-28 | Align the next PSD resource after an odd number of guides (BUG 528266). Master equivalent `c4dabeea8a`. The local adjustment in `de4b7c7c0b` keeps the declared size at 16 + 5 bytes per guide, excluding padding. |
| U-2026W53-01 | `c6ab617a419158dd52c20b132851c8836876f0e5` | krita/6.0 | adopted | `ac3a108bab` | 2026-12-28 | Use `psdpad` for the trailing byte. Master equivalent `a6fd3f33c9`. In `de4b7c7c0b`, the guide reader also accepts the padded buffer. `KisPSDTest::testRoundTripGuides` checks the resource layout, guide coordinates and ICC data for zero to three guides. |
