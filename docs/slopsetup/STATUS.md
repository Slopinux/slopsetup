# slopsetup status

Only verified facts, current state only: replace outdated text, do not add a log
(AGENTS.md §2). Older evidence: [STATUS-ARCHIVE.md](https://github.com/Slopinux/slopinux/blob/main/docs/STATUS-ARCHIVE.md).

## In progress

| Agent / model | Since | Task |
|---|---|---|

## State

### slopsetup

- **State:** SYSTEM-TESTED
- **Implemented:** `/init` of a fresh disk: makes the user account, sets both passwords, puts `slopinit` in its place (D-228)
- **Missing:** nothing known
- **Builds:** `make slopsetup`; package `slopsetup` with `libexec/slopsetup`
- **Tests:** `slopsetup-test` 66 checks PASS 2026-12-24; whole disk: [stage10](https://github.com/Slopinux/slopinux/blob/main/docs/stage10/STATUS.md)
- **Known problems:** a wrong user name powers the machine off instead of asking again; the question is repeated at the next boot

## Known issues

None recorded besides *Known problems* above.

## Next tasks

1. The first release from this repository, 0.1.0. An owner sets the tag, signs the package and publishes it in
   `dev` and then in `core`, which has the same program under its old name, `stage10-firstboot` (D-279). The
   first image locks need the new name there.
2. In Slopinux/slopinux, take the program from its package, and then remove the copy there
   ([the steps](https://github.com/Slopinux/slopinux/blob/main/docs/DECENTRALIZATION.md#moving-a-component)).
