# Maintaining Interim

What whoever merges and publishes changes needs, apart from the [README](../README.md) and [CONTRIBUTING.md](../CONTRIBUTING.md).

- [Land a batch of patches](#land-a-batch-of-patches)
- [Publish the web page](#publish-the-web-page)
- [A site with one demo](#a-site-with-one-demo)
- [Check everything](#check-everything)
- [Check the iPad and iPhone app](#check-the-ipad-and-iphone-app)
- [The Java SDK](#the-java-sdk)
- [Environment variables](#environment-variables)
- [Pictures](#pictures)

## Land a batch of patches

`./apply-patches.sh tmp/<name>.mbox` applies an mbox, runs the tools tests and only the other checks that what it is about to push needs, and
pushes. When a check fails, the branch goes back to where it was. The Java SDK follows apart, with `./update-java-sdk.sh`.

It fetches from GitHub first. When `main` is only behind, as after merging a pull request there, it brings `main` up to date and then applies the
mbox; the checks cover the commits it brought too, as GitHub has no ROMs or disks. When both have moved, or the fetch fails, it stops before touching anything and says why.

When the resulting tree is one that already passed every check on this computer, it only builds the wasm and pushes. Those trees are
recorded in `~/.cache/interim/verified-trees`, unless something missing on the computer skipped a test, the checkout has changes that are not
committed, the branch moved while the checks ran, or the changes did not need every check and the tree before them is not recorded.

## Publish the web page

`./publish-web.sh` downloads and makes the disks that are missing, builds the page from scratch and sends it with rsync, with only the disks,
backgrounds and snapshots that a run or a room names. If it would delete files from the site, it shows them and asks first. The first time it asks
where to publish, and remembers it in `~/.config/interim/publish-destination`.

The pages it sends are marked as public, so each visitor sees the notice about whose the programs are, once, before anything else. Its text is
`Emscripten/InterimAppEmscripten/html/entrance.html`.

The site has the list of its files with their SHA-256, `files.sha256`, so that another host can copy it and check the copy.

## A site with one demo

`./build-demo-site.sh prime-sieve` makes `build/sites/prime-sieve/`, a site with that demo alone, for any web server that has HTTPS: its `index.html`
opens the demo, with no Lobby. It takes only a run whose ROMs are ours (`roms`) and that has no disk, so that the site has no file of Xerox.

## Check everything

`./verify.sh` runs all the tests of the scripts (`tools/tests/*-test.sh`, naming the failing ones at the end), then every C++ test, unit and acceptance, in debug and release, then converts, format-checks and compiles the Java SDK and fails if the committed SDK is stale. It needs Babel for that last part. It does not run the tests of the Java desktop: `./test-java-desktop.sh` does.

## Check the iPad and iPhone app

`./test-ios.sh` builds the app and its tests once, optimised, as without it a test that boots an Alto takes six times longer. It runs
the whole suite on the simulator of an iPad and then, on that of an iPhone, only the tests that depend on the device: `IPHONE_TESTS`, in
`tools/tasks.sh`. A test that gives another result on an iPhone goes in that list. `./test-ios.sh whole` runs the whole suite on both: do it when
you close a batch. It stops at the first abort of the app.

## The Java SDK

`java/InterimSDK/src` is generated, never edited by hand. `java/InterimSDK/src-by-hand` has the Java of the few classes of `cpp/InterimPlatform` that use
files or zlib (`WRITTEN_IN_JAVA` in `InterimBabel.java`): same package, names and methods as Babel would give them. These scripts need Babel, and the formatter's libraries, BrownieLibs, by default next to the checkout:

| Script | What |
|---|---|
| `./update-java-sdk.sh` | When the core has no uncommitted changes, converts it to Java with Babel, compiles it, commits the Java SDK if it changed and pushes |
| `./convert.sh` | Converts the core to Java with Babel and formats it |
| `./java-compile.sh` | Compiles the Java SDK with `-Xlint:all -Werror` |
| `./format-java.sh [--check]` | Formats the handwritten Java with the project's Eclipse formatter |

## Environment variables

- `CONTAINER_RUNTIME=docker` (or `podman`): the wasm build runs in the emscripten/emsdk image and the browser tests in
  the image of `Emscripten/test/runner/Dockerfile`. Without it they use Docker, unless `em++` is on the PATH: then they
  need clang++ with libc++, Chrome and chromedriver locally. With it, the test that reads a printed PDF back with poppler's `pdfimages` runs it in an image of
  its own (`tools/pdfimages-in-container/`) when this computer has none. `apply-patches.sh` uses docker by default.
- `INTERIM_RESOURCES`: where the tests, `serve-wasm.sh`, `run-java-desktop.sh`, `alto-run.sh`, `publish-web.sh` and the scripts that make packs on an emulated Alto
  find `resources/` (by default the checkout's).
- `INTERIM_LONG_TESTS=1`: also runs the long acceptance tests (MADTEST, BFSTest, OrbitTest, the Mesa Gateway,
  printing, some of the rooms...).
- `INTERIM_WARNINGS_STOP_THE_BUILD=yes`: a warning of the C++ compiler stops the build. `apply-patches.sh` sets it for its
  checks; what is already compiled is not compiled again for it.
- `INTERIM_IPAD` and `INTERIM_IPHONE`: the names of the simulators that `test-ios.sh` runs on (by default `iPad Pro 13-inch (M5)`
  and `iPhone 17`).
- `INTERIM_CONCURRENT_CHECKS`: how many browser checks run at once (one a core by default).
- `BABEL_HOME` and `BROWNIELIBS_HOME`: Babel and the Java formatter, by default next to the checkout.

## Pictures

The screenshots on the cards ([resources/screenshots/](../resources/screenshots/README.md)) and the background images
([resources/backgrounds/](../resources/backgrounds/README.md)) are in git, and the web page and the iPad and iPhone app take them in as they are built. A run
with no screenshot yet says No screenshot on its card. To add one, press the Screenshot button in the card of its Alto, save the PNG
as `resources/screenshots/<name>.png`, as the `screenshot` of the run or room file says, and build again. Every run and every room has
a screenshot, and `tools/tests/pictures-test.sh` fails when one lacks it.
