# InterimShared

The runs every host and the Java SDK share: what a run file says and the lists of runs a host shows. Written in the
subset of C++ Babel converts, as `cpp/Interim` is, and converted with it by `./convert.sh` into
`com.consultar.interim.shared`; it includes nothing from the core, the platform code or the hosts.

- `RunCatalogue`: the runs of a `RunFolder` (Strategy; `RunFolderFiles` in `cpp/InterimPlatform` reads a folder on the
  device), sorted by file name as `tools/list-runs.sh` lists them for the web launcher, without `index.json`; a run it
  cannot read is left out and its reason is in `problems()`. `hasFile` and `runOfFile` find a run by its file, as a room
  names the runs of its Altos.
- `RunJSON` reads a run file (`FlatJSONObject`: an object of strings, booleans, null or lists of such objects, whose objects may have lists too)
  into a `Run` with the defaults of every host (`Alto II XM`, `1K`, host address 42B, no cable, not featured) and
  refuses, in the words both web pages and the iOS app show, one that is not JSON, has no `drive0`, names an unknown
  `system` or `controlRAM`, says a `hostAddress` that is not 1 to 3 octal digits from 1 to 375 (`HostAddress` reads and checks it, and words the
  complaint a host that asks for the address shows too), an `ethernet` other
  than `none` (the default) or `udp`, says a `featured` other than true or false, or `commands` that are not a list of
  objects, each with a `label` and a `text`, both strings and not empty, or a `trident0` to `trident7` that is not a
  string or null; a run that names any of them has a Trident board of 8 drives (`tridents()`), one that names none has
  none. A
  `RunCommand` is one of them: the text it types, its `typed()`, is the `text` and a carriage return, which `PastedText`
  turns into RETURN, so a host types it with its paste.
- `RoomJSON` reads a room file, several Altos at once, into a `RoomPlan`: its `name` (by default its file name without
  .json, `JSONFileName`), its `description`, its `help` (none by default), its `screenshot`, a path in the restricted
  resources as a run's (none by default), its `Background`, read by `BackgroundJSON` as a run's is, and its `machines`, a list of objects, each a `PlannedMachine` with the
  `run` of its Alto, the run's file name without .json, and the `label` it shows; a machine is known by its place in
  the list, and, if it says one, the `hostAddress` that machine takes instead of its run's, read and checked by
  `HostAddress` as a run's is, and, if it gives them, the `help` and the `commands` of that machine in the room, read as
  a run's (`RunCommandsJSON`, which `RunJSON` reads a run's commands with too). It refuses, in the words of `RunJSON`, a
  room that is not JSON, has no machine, a machine without a run or a label, both strings and not empty, with a
  `hostAddress` that is not an address, a `help` that is not a string, or `commands` a run could not have.
- `Room` is a `RoomPlan` whose machines `Room::of` finds in a `RunCatalogue`: each a `RoomMachine`, its label and its
  `Run`, on the machine's host address if it says one, with the help and the commands the machine gives in the room
  instead of its run's (`PlannedMachine::runAsPlanned`), and on the room's background, not its own
  (`Run::onBackground`). Its `screenshot()` is the plan's, or, when the plan says none,
  the screenshot of its first machine's run; it finds it in the restricted resources as a run does
  (`hasScreenshotIn`, `screenshotIn`). It refuses a machine on a run
  the catalogue does not have, and two machines that say one `hostAddress`, as each Alto on the room's cable has its
  own (a machine is known by its place in the room; the address is only for the cable). A run is a room of one Alto: `Room(run)` has the run's name, description and screenshot and one
  machine, the run, labelled with its name. A machine that says a `hostAddress` is on the room's cable
  (`RoomMachine::isOnTheRoomCable`), one that says none, and a run's one machine, are off it. `lanes()` are the
  `RoomLane`s of the room, the machines that advance together: each machine off the cable a lane of its own, which a
  host may run on its own thread or Web Worker, with its own pacer, and the machines on the cable one lane, where the
  first of them is, that take turns on one thread, the lane that `RoomLane::isOnTheRoomCable`.
  The rooms are in `Emscripten/InterimAppEmscripten/html/rooms/`, beside the runs; no host shows them yet. The first,
  `music-xmsmall.json`, puts the Smalltalk-72 Music System on an Alto I beside Smalltalk-76 on an Alto II XM; the
  second, `smalltalks.json`, puts Smalltalk-72's Animation System on an Alto I, Smalltalk-76 on an Alto II XM and
  Smalltalk-80 on an Alto II XM with the 3K control RAM side by side; the third, `two-stations.json`, puts two Alto IIs
  on the diagnostics disk (the run `diag`) on the room's cable as stations 101 and 102, for FTP between them; the
  fourth, `time-server.json`, puts the Mesa Alto Gateway (the run `gateway`) and an Alto II on the diagnostics disk on
  the cable as hosts 1 and 101, for `SetTime` to learn the date and the net from the Gateway; the fifth,
  `network-names.json`, puts the Gateway and two Alto IIs on the diagnostics disk on the cable as hosts 1, 101 and 102,
  for `Ftp` to reach 102 by its name, Adele, which the Gateway looks up in its `Pup-Network.directory`.
- `RunSelection` is the rows a list of runs shows: the featured runs of a `RunCatalogue`, in its order, or all of them
  once toggled (`toggleTitle()`: `Show all runs (N)`, then `Show featured runs`), each with its catalogue index; with no
  featured run it shows them all and there is nothing to toggle. `RunSelection::withoutTheUDPCable` is the same rows
  without the runs on the UDP cable, neither shown nor counted: the web launcher asks for it, as a browser has no UDP,
  while the iOS app, which plugs such a run into its own cable, shows the whole catalogue.
- A `Run` finds its packs and screenshot in the restricted resources folder (`drive0In`, `tridentsIn`, `screenshotIn`;
  a blank Trident pack needs no file; `RestrictedPath` puts a path the run gives in that folder and tells whether it is there) and asks `ResourceFiles` (Strategy; `LocalResourceFiles` looks at the device)
  whether it is available. It keeps its `system`
  and `controlRAM` as the names the file gives; `SystemName` and `ControlRAMSize` in `cpp/InterimHost` turn them into
  the core's objects. `RunText` details a run as the web launcher's chips do.
- `BlankTridentPack`: the names a run gives the blank packs it puts in a Trident drive, `blank T-80` and `blank T-300`,
  as ContrAlto 2's New Trident makes them; `BlankTridentGeometry` in `cpp/InterimHost` turns them into the core's
  `PackGeometry`.
- `SharedConversions`: the only casts that lose bits, as `words/Conversions` is in the core, between the `int` indexes
  the classes count with and the `size_t` of the standard containers, and between a `char` and its code. Babel exempts
  it from its lossy cast rule.

Used by `cpp/InterimTests` (its tests are in `src/shared/`), by the Emscripten host and by the iOS app. The folder is
flat, and so is its include root (`-I cpp/InterimShared`): `#include "RunJSON.hpp"`.
