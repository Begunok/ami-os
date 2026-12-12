# Ami Carry · prototype

**Before you power off, check what to take with you.** Live sessions are temporary. 
Open Ami Carry from KDE or run `ami-carry --report`. The tool counts existing regular 
file entries in common English and Russian home folders. It does not inspect file 
contents, upload data, modify files, or print filenames. It does inspect names 
locally to walk the folders. It does not automatically intercept shutdown.

The Live warning requires an overlay root with upperdir=/run/ami-live/upper
and a tmpfs /run. Otherwise, storage is unconfirmed. Paths behind additional 
mounts or symbolic links are skipped. The counts may include pre-existing files 
and hard links. Custom XDG locations, open unsaved buffers, other folders, and 
files being edited concurrently are not fully covered. This is not a backup, 
integrity check, or guarantee that shutdown is safe. Copy important files to a 
different persistent device and verify them before shutting down.

## Optional integration

For Basic and Business add Alpine's `kdialog` package (v3.25 community), install 
`ami-carry` at /usr/local/bin/ami-carry with mode 0755, and put 
`ami-carry.desktop` in /usr/share/applications with mode 0644. The CLI works 
with BusyBox ash or Bash (not dash), find, tr, wc, and awk. On a development 
machine, run `./test` with Bash installed. For BusyBox ash set CARRY_SHELL to 
the path of ash. The test substitutes mountinfo in a temporary copy only.

The UI and complete shutdown workflow still require tests on a real Ami OS 
desktop. A future release could offer a manual destination picker and verify 
a user-initiated copy without logging filenames.
