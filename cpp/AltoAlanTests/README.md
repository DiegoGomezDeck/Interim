# AltoAlanTests

C++ unit tests of AltoAlan (`cpp/AltoAlan`), with [doctest](third-party/doctest/VERSION.txt).
This folder is a sibling of `cpp/AltoAlan`, so Babel never sees it.

## Run

- Xcode: open `xcode/AltoAlanTests.xcodeproj`, Product > Test (⌘U). The test scheme has Address and Undefined
  Behavior sanitizers on. Failures appear at their line; the full report is in the console.
  `cpp/AltoAlan`, `src/` and `xcode/adapter/` are synchronized folders: new files appear and build with no project change.
- Command line (macOS, Linux): `make` (debug, AddressSanitizer and UndefinedBehaviorSanitizer on),
  `make MODE=release`, `make test ARGS='-tc="Word16*"'` for a subset (`ARGS=--help` lists doctest's options).
  `make PLATFORM=wasm` builds with em++ and runs in node.
  Linux needs clang with libc++ (Ubuntu: `clang libc++-dev libc++abi-dev libclang-rt-dev`).
- Outputs go to `build/AltoAlanTests/<platform>-<mode>/` at the repository root.

## Layout

- `src/<folder>/<Class>Test.cpp`: the tests, mirroring the folders of `cpp/AltoAlan`.
- `main.cpp`: command line runner. `xcode/adapter/`: the XCTest runner (`AltoAlanTestsAdapter.mm`) and
  `XCTestListener`, which reports doctest failures to Xcode.

## Writing a test

Copy an existing file in `src/`. Name constants (no bare literals), say where expected values come from,
and check invariants rather than values copied from the code's own output.
