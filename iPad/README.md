# AltoAlan for iPad

A UIKit app in Objective-C++ (iPadOS 17, portrait) that boots the Alto from `xmsmall.dsk` and shows its screen, 606 by 808 Alto points, as
large as the iPad allows in its own proportions, magnified with the nearest pixel.

## Build

1. `./fetch-resources.sh`: the app bundles the Alto II PROMs, the dispatch PROM and `xmsmall.dsk` from
   `resources/restricted/contralto2/`. The build fails when they are missing. They never go into git, and an app that
   bundles them must not be distributed.
2. Open `AltoAlan.xcodeproj`, choose an iPad and Product > Run (⌘R) or Test (⌘U). To run on a real iPad, choose your
   Personal Team in Signing & Capabilities; its profile expires after 7 days, then run it from Xcode again.

## Keyboard

A Bluetooth or USB keyboard types on the Alto's, mapped by `HIDKeyCodes` (`cpp/AltoAlanHost`): the left arrow is ←, the
down arrow LF, F1-F3 the blank keys, F4 LOCK and F5-F9 the keyset. The keys the Alto lacks, as Command, go to iPadOS.

## Layout

- `AltoAlan/`: the app. `AltoAlan_iPad` is the `AltoAlanSessionHost` that runs an `AltoAlanSession`
  (`cpp/AltoAlanHost`) at each step of the `CADisplayLink` in `SceneDelegate`. `AltoScreenImage` paints an `AltoScreen` as a `UIImage`, `AltoScreenView` shows it,
  `AltoViewController` fits it to the page, and hands
  the key presses to `InputDevices_iPad`, and `AltoAlanBundle` finds the PROMs and the disk in the app.
- `AltoAlanTests/`: XCTest tests, run inside the app.
