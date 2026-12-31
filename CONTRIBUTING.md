# Contributing to Interim

Bugs, corrections of history and programs that do not run yet are all welcome as issues. For a large change, open an issue first, so we agree on
it before you write it.

## No Xerox material

Never commit a ROM, a disk image, a snapshot, a scanned document or any other file of the Alto's software, nor attach one to an issue or a pull request. Say
where it can be downloaded instead. The scripts keep theirs in `resources/restricted/`, which git ignores.

Code from GPL emulators, such as SALTO and MAME, is not copied or translated into Interim either.

## Set up

The [README](README.md#get-started) says what to install on macOS and on Linux. On Ubuntu the tests of the scripts also need `sudo apt install zip`. A clone without ROMs or disks is enough to build and run the
unit tests: `./test.sh`. Those that need them are skipped, with a message.

## Write the change

- **The test first.** Every change of behavior starts with a test that fails, in the C++, in the scripts and in the build alike. Pure data, such as a help text, needs none.
- **Small steps.** Each commit does one thing and leaves every test green. Tidying the code goes in commits apart from changing what it does.
- **Clean code instead of comments.** Prefer a name that says it, or a smaller method, to a comment that explains it.
- **The Alto's own names.** Use those of the Alto Hardware Manual (`aluf`, `bs`, `loadT`), and keep acronyms in uppercase in class names (`ALUOutput`).
- **English** in the code, the tests, the documents and the commit messages.
- **The hardware as it was.** When you change what is emulated, say which source shows it. The [reference](docs/reference.md#sources) ranks them:
  the original ROMs and disks, then the original documentation, then other emulators. `./fetch-documentation.sh` downloads the schematics and manuals, about 400 MB.
- **The core stays portable.** `cpp/Interim`, `cpp/InterimShared` and `cpp/InterimHost` are written in the subset of C++ that Babel converts to Java, with no platform code. You do not need Babel, nor to
  touch `java/InterimSDK`: the maintainer generates it again after the merge.
- **The documents too.** Update the README, the pages in `docs/` and the help of the demos that your change touches. The general texts of the apps
  too: [when something new lands](resources/help/README.md#when-something-new-lands).

## Check it

| If you changed | Run |
|---|---|
| Any C++ | `./test.sh` |
| A script, a Makefile, a run, a room or a document | `for test in tools/tests/*-test.sh; do "$test" \|\| echo "FAILED $test"; done` |
| A recipe in `recoveries/` | `./test-recoveries.sh`, which downloads files. GitHub does not run it, as the sites that keep them can be down |
| The Alto in 3D in `models/` | `./test-models.sh`. GitHub does not run it, as it downloads Blender's library for Python |
| The sounds in `sounds/` | `./test-sounds.sh`. GitHub does not run it |
| The web page | `./test-wasm.sh`, with Docker |
| The iPad and iPhone app | `./test-ios.sh`, or Product > Test, in Xcode |
| The Java desktop in `java/InterimJavaDesktop` | `./test-java-desktop.sh`, with a JDK 21 or later. GitHub does not run it |
| What the Alto does | `./test-acceptance.sh`, which needs the ROMs and disks |

## Send it

`main` takes changes only through pull requests. Fork the repository, make a branch, and open a pull request with one topic in it, that says what
changes and which of the checks above you ran. GitHub runs the C++ unit tests, those of the scripts and the browser tests on it, without ROMs or disks; the
maintainer runs the rest. Your contribution is published under Interim's [MIT license](LICENSE).
