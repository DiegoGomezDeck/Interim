# InterimShared

The runs every host and the Java SDK share: what a run file says and the lists of runs a host shows. Written in the
subset of C++ Babel converts, as `cpp/Interim` is, and converted with it by `./convert.sh` into
`com.consultar.interim.shared`; it includes nothing from the core, the platform code or the hosts.

- `RunCatalogue`: the runs of a `RunFolder` (Strategy; `RunFolderFiles` in `cpp/InterimPlatform` reads a folder on the
  device), sorted by file name as `tools/list-runs.sh` lists them for the web lobby, without `index.json`; a run it
  cannot read is left out and its reason is in `problems()`. `room(index)` is the run as a room of one Alto, with the snapshots its
  file names, for the lists that say which demos are ready to use.
- `SetupValues` are the settings of Setup, all or some: a word for each `SetupSetting`, its name in JSON, the words it
  takes and the one Interim starts with. They compare as a set, whatever their order. `SetupJSON` reads them from the
  `setup` of a room or a run, what its author proposes (`Room::setup()`), passing over the names and words it does not
  know, and writes them into the text of a room, which is how a snapshot carries them.
- `RunJSON` reads a run file (`FlatJSONObject`: an object of strings, booleans, null, such objects or lists of them, whose objects may have lists too)
  into a `Run` with the defaults of every host (`Alto II XM`, `1K`, host address 42B, no cable, not featured) and
  refuses, in the words both web pages and the iOS app show, one that is not JSON, has no `drive0`, names an unknown
  `system` or `controlRAM`, says a `hostAddress` that is not 1 to 3 octal digits from 1 to 375 (`HostAddress` reads and checks it, and words the
  complaint a host that asks for the address shows too), an `ethernet` other
  than `none` (the default) or `udp`, says a `featured` other than true or false, or `commands` that are not a list of
  objects, each with a `label` and a `text`, both strings and not empty, or a `trident0` to `trident7` that is not a
  string or null; a run that names any of them has a Trident board of 8 drives (`tridents()`), one that names none has
  none. It refuses `roms` that are not `roms/` and the name of a folder there, of letters, digits, - and _, or null, so none leaves `resources/roms/`. It refuses a `utilityPort` other than `"loudspeaker"` (`hasLoudspeaker()`), `"hytype"`, the HyType printer (`printsOnHyType()`), or null, the default: nothing plugged in
  (`prints()` is true of a run with a HyType or a Dover, and `hasSound()` of one with a loudspeaker or an audio DAC, and of a room with such an Alto), a
  `playsAudioDAC` other than true or false (the default), which plugs an audio DAC into its Alto for its programs to play through, and `topics`
  that are not a list of the names of `RunTopic::all()` (none by default; `TopicsJSON`; `QuotedNames` words the list in this message and the next), which a room says once, for all its Altos; a new topic is one more line there, with its name and its title, and a drawing by that name in each host.
  It refuses `bootKeys` that are not a list of the 32 `BootKeyNames`, the keys of the two words a boot reads (none by default; `BootKeysJSON`). A
  `RunCommand` is one of them: the text it types, its `typed()`, is the `text` and a carriage return, which `PastedText`
  turns into RETURN, so a host types it with its paste.
- `RoomJSON` reads a room file, several Altos at once, into a `Room`: its `name` (by default its file name without .json,
  `JSONFileName`), its `description`, its `help` (none by default), its `screenshot`, a path
  in the restricted resources as a run's (none by default), its `snapshots` (none by default), read by
  `NamedSnapshotsJSON`, and its `machines`, a list of objects, each a
  `RoomMachine`: the `label` it shows and its run, said there with the keys of a run file and read as one is
  (`RunJSON::runOf`), so a room needs no other file. A machine is known by its place in the list; its run's file is the
  room's with that place, `two-stations-1.json`. The `Background` of the room, read by `BackgroundJSON` as a run's is,
  takes the place of its machines'. Its `color()` is the `backgroundColor` said, or, when there is none, gray, which the Alto does not have, or black around a
  `backgroundImage`. It refuses, in the words of `RunJSON`, a room that is not JSON, has no machine, a
  machine without a label, a string and not empty, or whose run `RunJSON` refuses (`machine 2 of the room x.json has no
  drive0: ...`), and two machines that say one `hostAddress`, as each Alto on the room's cable has its own.
  A run file, which says a `drive0` and no `machines`, is read as `Room(run)` with the snapshots the file names
  (`withSnapshots`), and what `RunJSON` refuses in it is refused. `nameOfMachine` is what a message calls a machine: its place in the room, or the run when the file is a run.
- `BackportJSON` reads the `backport` of a run or a room, `"full"` or `"partial"`, into the label of its card (`Room::cardLabel()`), Backport or Partial backport,
  empty when it says none, and refuses any other value.
- `ModernJSON` reads the `modern` of a run or a room, the year in which its program was written in our time (`"2026"`), into the same label, Modern, 2026, and refuses what is not a
  year. `CardLabelJSON` gives the label that either of them reads, and refuses a file that says both.
- `NamedSnapshot` is a snapshot of a room, its Altos as they were at one moment: the `label` a host offers it with, its
  `name`, a short one that the titles of its Altos show (its label by default), its `file`, a path in the restricted resources as a pack's, and its `help`, what to do once it is open (none by default).
  `NamedSnapshotsJSON` refuses, in the words `RunCommandsJSON` has for commands, `snapshots` that are not a list and one
  without a `label` or a `file` (`the room x.json has snapshot 2 without a label or a file: ...`). `Room::snapshots()`
  are those the file names, in its order, and `Room::snapshotsIn` those that are there, the ones a host offers. One that
  is not there is no problem: no clone of the repository has any. A room is available by its packs alone
  (`isAvailableIn`), though a snapshot has them inside. What is in the file is `RoomSnapshot`'s, in `cpp/InterimPlatform`.
- `Room` is a room's name, description, help, screenshot and machines. Its `screenshot()` is the room's, or, when it says
  none, its first machine's; it finds it in the restricted resources as a run does (`hasScreenshotIn`, `screenshotIn`). A
  run is a room of one Alto: `Room(run)` has the run's name, description and screenshot and one
  machine, the run, labelled with its name. A machine that says a `hostAddress` is on the room's cable
  (`RoomMachine::isOnTheRoomCable`), one that says none, and a run's one machine, are off it. `lanes()` are the
  `RoomLane`s of the room, the machines that advance together: each machine off the cable a lane of its own, which a
  host may run on its own thread or Web Worker, with its own pacer, and the machines on the cable one lane, where the
  first of them is, that take their turns together, the lane that `RoomLane::isOnTheRoomCable`.
  The rooms are in `resources/rooms/`, beside the runs. The first,
  `smalltalks.json`, the only one with no cable, puts Smalltalk-72's Animation System on an Alto I, Smalltalk-74 and Smalltalk-76 on an
  Alto II XM each and Smalltalk-80 on an Alto II XM with the 3K control RAM side by side; the second, `two-stations.json`, puts two Alto IIs
  on the diagnostics disk (the run `diag`) on the room's cable as stations 101 and 102, for FTP between them; the
  third, `time-server.json`, puts the Mesa Alto Gateway (the run `gateway`) and an Alto II on the diagnostics disk on
  the cable as hosts 1 and 101, for `SetTime` to learn the date and the net from the Gateway; the fourth,
  `network-names.json`, puts the Gateway and two Alto IIs on the diagnostics disk on the cable as hosts 1, 101 and 102,
  for `Ftp` to reach 102 by its name, Adele, which the Gateway looks up in its `Pup-Network.directory`;
  `network-netexec.json` puts the Gateway and an Alto II on the diagnostics disk on the cable as hosts 1 and 101, for
  `NetExec` to load the boot files that the Gateway serves; `network-etherwatch.json` puts two Alto IIs on the games disk
  and one on the diagnostics disk on the cable as hosts 101, 102 and 103, for `EtherWatch` on 103 to watch the packets of
  the Maze War of the other two; `network-control.json` puts the Gateway and two Alto IIs on `network-watch.dsk` on the cable
  as hosts 1, 101 and 102, for `GateControl` to ask the Gateway and `PupWatch` to show the packets;
  `network-new-alto.json` puts the Gateway, the file server Indigo and an Alto II with an empty disk on the cable as hosts 1, 3
  and 101, for `NewOs` to install the last one over the cable.
- `Run::romFolderIn` is the folder of the ROM images of its Alto: its own (`hasOwnROMs()`), which its `roms` name in `resources/roms/`, or the one of Xerox's images that the host gives.
- A `Run` finds its packs and screenshot in the restricted resources folder (`drive0In`, `tridentsIn`, `screenshotIn`;
  a blank Trident pack needs no file; `RestrictedPath` puts a path the run gives in that folder and tells whether it is there) and asks `ResourceFiles` (Strategy; `LocalResourceFiles` looks at the device)
  whether it is available. It keeps its `system`
  and `controlRAM` as the names the file gives; `SystemName` and `ControlRAMSize` in `cpp/InterimHost` turn them into
  the core's objects. `RunText` says which script
  makes the packs an app or a server lacks.
- `BlankTridentPack`: the names a run gives the blank packs it puts in a Trident drive, `blank T-80` and `blank T-300`,
  as ContrAlto 2's New Trident makes them; `BlankTridentGeometry` in `cpp/InterimHost` turns them into the core's
  `PackGeometry`.
- `SharedConversions`: the only casts that lose bits, as `words/Conversions` is in the core, between the `int` indexes
  the classes count with and the `size_t` of the standard containers, between a `char` and its code, and from a `double`
  to an `int` without its decimals (`truncated`). Babel exempts it from its lossy cast rule.
- `SharedMath`: the mathematics that C++ and Java do differently, written once for every port. `round` takes a half away
  from zero, as C's `round`; Java's `Math.round` takes it up.

Used by `cpp/InterimTests` (its tests are in `src/shared/`), by the Emscripten host and by the iOS app. The folder is
flat, and so is its include root (`-I cpp/InterimShared`): `#include "RunJSON.hpp"`.
