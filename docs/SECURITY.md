# Security

## Threat model

SAGE reads untrusted GGUF files from the local filesystem
and executes pure math on their bytes. Nothing else.

## Attack surface

1. **Malformed GGUF** — header claims more tensors or
   longer strings than the file contains. Mitigation:
   every read is checked; short read aborts cleanly.

2. **Oversized dims** — a tensor declares 10^18 elements.
   Mitigation: 700 MB budget refuses before malloc.

3. **Deeply nested metadata arrays** — a KV value claims
   to be an array of arrays of arrays. Mitigation:
   skip_value is recursive but capped by depth limit
   in print code; skip path is iterative per element.

4. **Path traversal** — none. SAGE reads exactly the path
   given on the command line. No glob. No search.

## What SAGE does NOT do

- No network access. Ever. Not in code, not in build.
- No writing to disk. Read-only on the model.
- No privilege escalation. Runs as the calling user.
- No shelling out. No system(). No popen().
- No dynamic loading. No dlopen().
- No memory locking beyond cap_ipc_lock (setcap).
- No telemetry.
- No crash reporting.

## Verified

grep -n "system(" sage11.c      → no results
grep -n "popen(" sage11.c      → no results
grep -n "socket(" sage11.c     → no results
grep -n "dlopen(" sage11.c     → no results
grep -n "fork(" sage11.c       → no results

## Reporting

Security issues: mayuujay@gmail.com
Response: as fast as a solo developer can.

## Licence note

MayuuniX Open Licence v1.0 forbids:
- Military use
- Big Tech (>$10B revenue) use
- Closed forks
- Telemetry in forks

Not OSI-approved. Read the full licence before use.
