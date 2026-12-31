# slopsetup status

Only verified facts, current state only: replace outdated text, do not add a log
(AGENTS.md §2). Older evidence: [STATUS-ARCHIVE.md](https://github.com/Slopinux/slopinux/blob/main/docs/STATUS-ARCHIVE.md).

## In progress

| Agent / model | Since | Task |
|---|---|---|

## State

### slopsetup

- **State:** SYSTEM-TESTED
- **Implemented:** `/init` of a fresh disk: makes the user account, sets both passwords, puts `slopinit` in its place (D-228). A refused name or password is asked for again. The setup ends only if a program or step fails or there is no more input; it says which, powers off, and the next start continues
- **Missing:** nothing known
- **Builds:** `make slopsetup`; package `slopsetup` with `libexec/slopsetup`
- **Tests:** `slopsetup-test` 104 checks PASS 2026-12-30; whole disk: [stage10](https://github.com/Slopinux/slopinux/blob/main/docs/stage10/STATUS.md)
- **Known problems:** `slopuser` and `passwd` have one status for a wrong answer and for an error such as a full disk, so
  the question comes again after both; the message of the program says what happened, and Ctrl-D ends the setup

## Known issues

None recorded besides *Known problems* above.

## Next tasks

1. The release 0.1.1 with the changes since 0.1.0. Its recipe takes the C library from the package `sloplibc`, and it is made with
   SDK 5 ([D-288](https://github.com/Slopinux/slopinux/blob/main/docs/DECISIONS.md)). An owner sets the tag, signs the package and
   publishes it in `dev` and `core`, which have 0.1.0.
