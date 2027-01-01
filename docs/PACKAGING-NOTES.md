# SAGE — Packaging Notes

This repo captures the state of sage 1.0.3-1 as installed.

## What ships in the deb

  /usr/local/bin/sage1         binary
  /usr/local/bin/sage11        binary
  /usr/local/bin/repack        binary
  /usr/share/applications/sage.desktop
  /usr/share/icons/hicolor/48x48/apps/sage.xpm
  /usr/share/doc/sage/*.md     (15 doc files)
  /usr/share/doc/sage/PURPOSE
  /usr/share/doc/sage/sage1.c  (source for sage1 — 152 lines)
  /usr/share/doc/sage/repack.c (source for repack — 248 lines)

## What is missing

  sage11.c     — the source of the main engine is NOT in the deb.
                 README says: gcc -O2 -Wall -o sage11 sage11.c -lm
                 But sage11.c is not shipped. Only sage1.c is.

## Broken launcher

  /usr/share/applications/sage.desktop has:

    Exec=x-terminal-emulator -e /home/mayuuej/SAGE/sage-launcher.sh

  Two problems:
    1. Path is /home/mayuuej/ (misspelled). The current user's home
       is /home/mayuu/, so the launcher cannot find its script.
    2. No /home/mayuuej/SAGE/sage-launcher.sh has ever been created
       on this machine.

  The launcher as-shipped is dead. The real binaries (sage1,
  sage11, repack) work fine from the terminal.

## Suggested fix (not applied here)

  Either:
    - Write a working sage-launcher.sh at a correct path, or
    - Change Exec= to: x-terminal-emulator -e /usr/local/bin/sage11

  Not patched in this repo because the target script does not exist.
  This note documents the state, it does not change the package.
