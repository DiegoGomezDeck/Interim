# AltoAlan for iPad

A UIKit app in Objective-C++ (iPadOS 17, portrait) that lists the web's runs, boots the one chosen and shows its screen, 606 by 808 Alto
points, in one of two scales: antialiased, as large as the page allows (`AntialiasedScaling`), or pixel perfect, with
the same whole number of pixels for every Alto point (`PixelPerfectScaling`). Spreading two fingers shows the first,
pinching them the second.

## Build

1. `./fetch-resources.sh`: the app bundles the Alto II PROMs and the dispatch PROM from
   `resources/restricted/contralto2/`; the build fails when they are missing. Its "Bundle runs" phase runs
   `tools/bundle-runs.sh`, which bundles the run files of `Emscripten/AltoAlanAppEmscripten/html/runs/` and the packs and
   screenshots they name from `resources/restricted/`; it warns of each pack it lacks, and the list shows that run as
   unavailable (the app target turns user script sandboxing off for it, as the files it copies vary). None of them go
   into git, and an app that bundles them must not be distributed.
2. Open `AltoAlan.xcodeproj`, choose an iPad and Product > Run (⌘R) or Test (⌘U). To run on a real iPad, choose your
   Personal Team in Signing & Capabilities; its profile expires after 7 days, then run it from Xcode again.

## Runs

The app starts on the list of runs, sorted by file name as the web launcher sorts them: screenshot (or "No screenshot"),
name, description, Alto, control RAM and packs. Choosing one boots it with its packs in drives 0 and 1 and its control
RAM; to choose another, quit the app. A run that names the Alto I boots an Alto II XM until the host builds the Alto I.

## Keyboard

A Bluetooth or USB keyboard types on the Alto's, mapped by `HIDKeyCodes` (`cpp/AltoAlanHost`): the left arrow is ←, the
down arrow LF, F1-F3 the blank keys, F4 LOCK and F5-F9 the keyset. The keys the Alto lacks, as Command, go to iPadOS.

## Mouse

A USB or Bluetooth mouse (`HardwareMouse`, over GameController) moves the Alto's: its left button is RED, the middle one
YELLOW and the right one BLUE; Option and the left button is YELLOW too, for a mouse with no middle button. While
iPadOS shows its pointer, the Alto's mouse follows it by moves of its own (`PointerMouse`, over `HostPointer`), and
the pointer is hidden over the screen; if iPadOS locks the pointer, as the app asks, the mouse moves by its motion.

The fingers move it too: dragging one on the screen moves the cursor (`TouchMouse`), a tap clicks RED, and the buttons
under the screen (`MouseButtonsView`) hold RED, YELLOW or BLUE while another finger drags. They are for fingers only
(`FingerButton`): the mouse has buttons of its own. The Alto has one mouse: the USB one goes on from where a finger left
the cursor, and is under the pointer again once it reaches an edge.

## Layout

- `AltoAlan/`: the app. `SceneDelegate` shows `RunListViewController`, the runs of a `RunCatalogue`
  (`cpp/AltoAlanHost`), and, when one is chosen, starts it. `AltoAlan_iPad` is the `AltoAlanSessionHost` that runs an
  `AltoAlanSession` (`cpp/AltoAlanHost`) of a `Run` at each step of the `CADisplayLink` in `SceneDelegate`. `AltoScreenImage` paints an `AltoScreen` as a `UIImage`, `AltoScreenView` shows it,
  `AltoViewController` puts it over the mouse buttons, and hands
  the key presses to `InputDevices_iPad`, and `AltoAlanBundle` finds the PROMs, the runs and their restricted resources in the app.
- `AltoAlanTests/`: XCTest tests, run inside the app.
