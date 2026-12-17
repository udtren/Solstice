# Document close diagnostics

If an internal error mentions `!sanityCheckPointer.isValid()` when closing
a document, Solstice still saw the image after dropping the document's
reference. Another component may release it a moment later.

When you close a document, Solstice now releases the original layers and
image held by unfinished or retained Layers docker drags. Layers copied
to the clipboard remain available for pasting into another document.

## Collect a report

1. Keep **Enable Logging for bug reports** enabled. Restart Solstice if
   you changed this setting.
2. Work on a copy of the document. If the warning appears, note what you
   did just before closing. Allow at least five seconds for follow-up
   checks with the application still open.
3. On Windows, open `%APPDATA%\Solstice\logs\krita.log` in the usual
   profile. Search for `[ImageClose]`. Copy the lines with the same
   `id` from that session and include the exact build version.
   Other log entries can contain file paths. Review the excerpt before
   sharing it.

`refsBeforeRelease=2` means the document and one other reference were
present when sampled. `alive=0` means the image was released by that
check. `alive=1` at the last check means it still existed then. This
alone cannot establish a permanent leak. Closing the application can
prevent the follow-up checks from running.

## Trace where references came from

For a reproducible warning, quit Solstice and start it with
`SOLSTICE_TRACE_IMAGE_REFS=1` in its environment. On Windows with the
development installation, double-click
[`build-tools\document-close\run.cmd`](../build-tools/document-close/run.cmd).
The launcher enables tracing for that session. Launch normally next time
to return to the default.

Tracing can slow down painting and change the timing of the problem.
Look for `trace=1` and include the `holder` lines in your report. These
add memory addresses, thread IDs and call stacks. The diagnostics add no
document names or pixel data. Nothing is uploaded automatically.
