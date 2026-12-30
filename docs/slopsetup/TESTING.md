# slopsetup tests

Shared rules, deadlines and quality gates: [TESTING.md](https://github.com/Slopinux/slopinux/blob/main/docs/TESTING.md).

- `make slopsetup-test` (part of `make check`) — the program may never run on the build host,
  so this runs its source with every function that would change the system replaced by one that
  prints its name (`tests/slopsetup/steps.c`). `fork`, `waitpid` and the reading of standard
  input are the real ones. Before it starts, its object file must not use any other function of the
  C library than a short list of harmless ones, nor have a `syscall`, `sysenter` or `int $0x80` of its
  own, so a new system call in the program cannot reach the host unless it is hidden from `objdump` on
  purpose. Small programs that must be refused are compiled for this, and never linked or run.
  The cases: names of every kind reach `slopuser add` unchanged, because the rule for names is only there; an
  empty name, one that is too long and one with a zero byte; a name that `slopuser` refuses, and a password that
  `passwd` refuses, which are asked for again; an account of an earlier try, one that is there although `slopuser`
  failed, an account database that cannot be read, no more input at each question, each step failing, a
  command that is killed by a signal, is missing, cannot be started or is lost, a message that
  cannot be written, and a process ID other than 1. In every failure the reason must be shown, the machine must
  be powered off and `/init` must stay.
  What the user types for `passwd` must not be read by this program.
- `make run-tests` boots the program twice in QEMU:
  `boot-test-slopsetup` has only the program, as `/init`, which gives up without `/etc/passwd` and powers off, and
  `boot-test-slopsetup-refused` runs `tests/slopsetup/boot.sl`: root starts the
  program in a running Slopinux and it does nothing.
  In Slopinux/slopinux `make run-test-sdk` runs both too.

## Suites that stay in Slopinux/slopinux

They boot whole images with programs of many components, and need SlopBoot and the media tools
([stage10](https://github.com/Slopinux/slopinux/blob/main/docs/stage10/TESTING.md)):

- `run-test-stage10` installs a system and boots the disk three times: the setup after mismatched
  passwords, both logins, the next boot. It expects a power-off after the mismatch and must be changed when it
  takes the next release. It is the only test of this program with the real `slopuser`, `passwd` and `slopinit`.
- `run-test-locked-media` boots the disk built from its lock to the first question.
- `stage10-test` and `base-commands-test` check that the disk has the program as `/init`.
