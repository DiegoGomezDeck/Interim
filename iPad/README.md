# AltoAlan for iPad

A UIKit app in Objective-C++ (iPadOS 17, portrait) that boots the Alto from `xmsmall.dsk` and shows its screen, 606 by 808 Alto points, in one
of two scales: antialiased, as large as the page allows (`AntialiasedScaling`), or pixel perfect, with the same whole
number of pixels for every Alto point (`PixelPerfectScaling`). Spreading two fingers shows the first, pinching them the
second.

## Build

1. `./fetch-resources.sh`: the app bundles the Alto II PROMs, the dispatch PROM and `xmsmall.dsk` from
   `resources/restricted/contralto2/`. The build fails when they are missing. They never go into git, and an app that
   bundles them must not be distributed.
2. Open `AltoAlan.xcodeproj`, choose an iPad and Product > Run (⌘R) or Test (⌘U). To run on a real iPad, choose your
   Personal Team in Signing & Capabilities; its profile expires after 7 days, then run it from Xcode again.

## Keyboard

A Bluetooth or USB keyboard types on the Alto's, mapped by `HIDKeyCodes` (`cpp/AltoAlanHost`): the left arrow is ←, the
down arrow LF, F1-F3 the blank keys, F4 LOCK and F5-F9 the keyset. The keys the Alto lacks, as Command, go to iPadOS.

## Mouse

A USB or Bluetooth mouse (`HardwareMouse`, over GameController) moves the Alto's: its left button is RED, the middle one
YELLOW and the right one BLUE; Option and the left button is YELLOW too, for a mouse with no middle button. The app asks
iPadOS to lock the pointer, which it grants only to a full-screen app.

With no mouse, the fingers move it: dragging one on the screen moves the cursor (`TouchMouse`), a tap clicks RED, and the
buttons under the screen (`MouseButtonsView`) hold RED, YELLOW or BLUE while another finger drags.

## Layout

- `AltoAlan/`: the app. `AltoAlan_iPad` is the `AltoAlanSessionHost` that runs an `AltoAlanSession`
  (`cpp/AltoAlanHost`) at each step of the `CADisplayLink` in `SceneDelegate`. `AltoScreenImage` paints an `AltoScreen` as a `UIImage`, `AltoScreenView` shows it,
  `AltoViewController` puts it over the mouse buttons, and hands
  the key presses to `InputDevices_iPad`, and `AltoAlanBundle` finds the PROMs and the disk in the app.
- `AltoAlanTests/`: XCTest tests, run inside the app.
