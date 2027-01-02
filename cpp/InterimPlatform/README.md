# InterimPlatform

Native C++ shared by the hosts and the tests: the code a platform needs and the core only sees through its interfaces.
Babel converts `cpp/Interim`, `cpp/InterimShared` and `cpp/InterimHost`, never this folder, and the code here may use the whole standard
library (files, exceptions).

- `files/`: `PROMImageFiles` reads the PROM images that `PROMImages` gives to the core; `DiskPackFile` reads a `.dsk`
  into the `DiskPack` the drives read and write (in memory only, nothing is written back; `bytes()` gives that copy,
  as a `.dsk`), refusing an image that is not one or more whole cylinders. `TridentPackFile` is the `DiskPack` of a
  `.dsk80` (T-80) or `.dsk300` (T-300) image, as ContrAlto 2 lays it out (2074 bytes a sector), refusing an image of any
  other size, or a blank pack of a `PackGeometry`. Both are also made from an image in memory, a Trident's compressed, as
  a room snapshot holds them.
  `Deflater` and `Inflater` compress and decompress bytes with zlib part by part, so a Trident pack is never whole in
  memory; `Inflater` is a `ByteSource`.
  `RunFolderFiles` is the `RunFolder` of a folder of run files and `LocalResourceFiles` the
  `ResourceFiles` that look at the device's files (`cpp/InterimShared`'s `RunCatalogue`, `Run`).
  `Bytes` turns a text into its UTF-8 bytes and back, and copies a part of a list of bytes.
  `PackFileWords` gives the data words of a file of an Alto pack, by its name.
- `listing/`: `AltoFileListing` writes the files of an `AltoFileSystem` (`cpp/Interim/filesystem/`) one per line,
  `name,bytes,created,written`, the times as ISO 8601 in UTC or empty when never set, in SysDir's order. `DskLs` is
  the `dsk-ls` command: it lists the `.dsk` it is given, or tells on its error stream how to use it or why it cannot.
- `microassembler/`: `MicroAssembler` turns the text of [microcode of our own](../../docs/reference.md#microcode-of-our-own) into an `AssembledMicrocode`, or throws a `MicrocodeError`
  with the number of the line. `Microprogram` parses it (`MicroText`, `RepeatedLines`, `MicroSymbols`, `MicroInstructionParser`), `ConstantLayout` gives each constant its place in the constant
  memory, `MicroFlowRules` refuses what the hardware cannot do with tasks and branches, and `MicroAddresses` places the microinstructions. `AssembledPROMs` is the `PROMImages` of the result,
  and `AssembleMicrocode` the `assemble-microcode` command, which writes them.
  `mu/`: `MuAssembler` makes the same `AssembledMicrocode` of a source in [Mu's language](../../docs/reference.md#microcode-in-mus-language). `MuSource` puts the included files in their place and `MuText` splits
  a file into `MuStatement`s; `MuSymbols` has the definitions, each a `MuSymbol` with the types of the manual's appendix (`MuSymbolType`), and `MuConstants` their place in the constant memory; `MuAddresses`
  places the microinstructions, and `MuMicroInstruction` reads the clauses of one. `MuFlowRules` warns of what the hardware cannot do. `MicroBinary` is the `.MB` file of Mu, and `MuNames` the order of the names in it.
- `hashing/`: `FNV1a`, the hash that compares a run with ContrAlto 2's (memory, frames); `CRC32` (ISO 3309) and
  `Adler32` (RFC 1950), the checksums of PNG chunks and zlib streams.
- `images/`: `PNGEncoder` writes a 1-bit grayscale PNG with stored deflate blocks, no compression library needed.
  `FrameBufferPNGFile` writes the Alto's screen with it. It writes RGB and RGBA pictures too, compressed with `Deflater`, and
  `PNGPicture` reads all three kinds, with no filtered rows. `ICOEncoder` puts several PNGs in a `.ico`.
- `splash/`: `SplashDrawing` is the splash of the web and iOS: the whole Alto that `AltoDrawing` (`cpp/InterimHost/room/`)
  draws in the rooms, with Smalltalk's windows on its screen, over Interim and its motto. `SplashPainter` paints its boxes and
  shadows at any scale and `SplashFile` is the `splash-picture` command. `./build-splash.sh` makes the pictures of the
  repository again after a change of the drawing, which a unit test asks for. The motto is a picture,
  `tools/splash/motto.png`, 12 times as large as in the splash, so nothing needs its font. A new launch screen for iOS needs
  new names, of the image and the storyboard.
- `icon/`: `IconDrawing` is the icon of the web and iOS: the Alto with its keyboard and mouse that `AltoDrawing` draws in the
  rooms, and at 16 and 32 pixels its monitor alone, dot by dot. `IconFiles` lists every picture and is the `icon-pictures`
  command. `./build-icons.sh` makes them again after a change of the drawing, which a unit test asks for.
- `screen/`: `ScreenText` finds a text on the Alto's screen by drawing it with an `ALFont`, a font in the .AL format of the
  Hardware Manual's CONVERT instruction, as a `TextImage`. `SwatTitle`
  tells whether the title of Swat, the debugger, is on it.
- `printing/`: `PrintedPageRows` are the bytes of the `SheetPixels` of a Dover sheet (`cpp/InterimHost`), and `PrintedPagePNG` writes them as a PNG, with the
  sheet's bits per inch in `pHYs`. `PrintedPagesPDF` gives the PDF that `SheetsPDF` (`cpp/InterimHost`) writes as a list of bytes, a `ByteList`.
- `network/`: `UDPSocket` is a non-blocking IPv4 UDP socket bound to a port, that sends a datagram to an endpoint and
  receives the next one waiting with its source; `PacketDatagram` is the `UDPEncapsulationFrame` datagram of a packet
  and the packet a datagram delivers to a receiver. `PacketSocket` is a `UDPSocket` that sends a packet to each of its
  destinations, by name, telling a `CableObserver` the ones it could not send to, and delivers to its receiver the
  packets waiting on it, but for the ones of a source it ignores. The two cables have one.
  `UDPEncapsulation` is the `PacketEncapsulation` Adapter over a POSIX UDP socket: it sends the
  `UDPEncapsulationFrame` datagrams ContrAlto 2 exchanges (port 42424, broadcast) and, when the host calls
  `receivePending()` between cycles, delivers the packets waiting on the socket, without threads, dropping its own.
  When its socket does not send a datagram it loses it, as a packet is lost on a cable, and tells its `CableObserver`
  the broadcast address it could not send to (`NoCableObserver`, Null Object, until one registers); a socket it cannot
  open, bind or make broadcast it still refuses.
  It makes its socket calls through `SocketCalls` (the POSIX ones), so a test can give it calls that fail. It is the
  `EthernetCable` of `cpp/InterimHost` a session plugs into. The controller reaches the cable through a
  `PacketTransceiver` (`cpp/Interim`), which sends a packet once the encoder has sent its last word and plays a
  received one word by word at the cable's rate: across devices the packets stay whole, store-and-forward, so Altos on
  different devices never collide, as on ContrAlto. `BroadcastInterface` is the interface of this machine whose
  IPv4 address and subnet broadcast the cable uses, as ContrAlto 2 broadcasts on one interface's subnet: the one named,
  or the first that is up and broadcasts, never the loopback. `PacketTrace` (Decorator of an `EthernetCable`) writes and
  flushes a line of each packet sent and received: `sent to 0 from 101, type 1000, 13 words`, hosts and type in octal.
  It is also the `CableObserver` of the `UDPEncapsulation` it traces: after the line of a packet the cable lost it writes
  `lost: could not send it to 192.168.1.255`.
  `PeerCable` is the `EthernetCable` of a host that cannot broadcast, as an iPhone or an iPad without the multicast
  entitlement: it sends each packet as the same datagram by unicast to each peer it joined, by name, address and port,
  never to the peer of its own name, and delivers every datagram that comes in. When it cannot send to a peer it
  loses that datagram, as a packet is lost on a cable, still sends it to the other peers and tells its
  `CableObserver` the peer's name, so a host can log it (`NoCableObserver`, Null Object, until one
  registers), and it tells its `PeerObserver` each peer that joins or leaves (`NoPeerObserver`, Null Object). `PeerCableLog`
  is both observers: it writes them to a `LogSink`, and a peer that no packet reaches only once, until it joins or leaves.
  The iOS app joins and leaves its peers as Bonjour finds and loses them (`iOS/README.md`, Ethernet).
- `running/`: `AltoRun` is the `alto-run` command: it runs a run file's Alto with no screen, at real time, for the
  seconds it is given, on the host address it is given in octal (checked as `HostAddress` checks a run's) or the run's, its PROMs from ContrAlto 2's ROM folder of the restricted resources (`ROMFolderPROMs` in
  `files/`: a system's PROMs from its folder, the dispatch PROMs from the ROM folder), or from the folder of its own that the run names in the resources (`InstalledPROMs`, which every
  host asks for the PROMs of a run), and its packs from the restricted ones too,
  through a `RunSession`. `RunPacks`: the packs of a run, read from the restricted resources, that it loads into an `InterimSession`,
  the Diablo packs into drives 0 and 1 and its Trident packs (`TridentPackFiles`) into their drives.
  When the run says `"ethernet": "udp"` it plugs the Alto into the UDP cable on the interface named, or the first that
  broadcasts, through a `PacketTrace`. `ConsoleRun` is the `RunSession` it runs, plugged into that cable, which says how
  many cycles it ran and, with no power button to press, powers on the Alto of a run that waits for it. `ConsoleSessionHost` is its
  `InterimSessionHost`: no screen, a line where and why the Alto halted. `SheetLines`
  is the `PageSink` of its Dover: a line for each sheet, none kept.
  `RoomOperator` is the `room-operator` command: it runs the Altos of a room with no screen, as fast as this machine
  can, those with a host address in the room on its cable and each of the others apart, a `HeadlessLane` each, while an
  `OperatorScript` works at them: each line is a step (Command) performed on the `OperatedRoom`, `run 60000000` cycles,
  `type 0 IFS\r` at the first Alto, `save 0 file`, its Trident pack, `picture 0 file.png`, its screen, `await 0 900000000 Alto Executive/`,
  which runs the room until the text comes onto that Alto's screen and fails if it has not in those cycles or it is in Swat, the debugger, or `snapshot file`, the whole room
  once its cable is silent, unless an Alto of it halted, all files in the restricted resources. Given such a file after the script, it starts from it, in the room the file carries:
  `room-operator <resources> <restricted> <room.json> <script> [<snapshot>]`.
  `HeadlessRoom` is that room running, and `ProgressRoom`, its Decorator, says each 5% of the script's cycles that it has
  run. `./build-ivy-pack.sh` builds the IFS pack with it.
  `RunSessions` are the `RunSession`s of a room, or of one lane of it, in its order: the `InterimSession` of each, for the `RoomSessions` of `cpp/InterimHost`, and
  the snapshot of them all. The three hosts take it through them. `RoomSnapshots` (`snapshots/`) takes the one of a `RunningRoom`, with the room locked and its cable
  silent, and refuses it while an Alto has halted.
  `RunSession` is a `Run` running: its `InterimSession`, of the run's system, control RAM, host address and Trident
  board, with the run's `RunPacks` in its drives, which outlive it, and the Dover of a run that prints. The host gives the PROMs, where the restricted
  resources are and the `InterimSessionHost`, and may ask for the pack in a Diablo drive, as the web's downloads do; the cable, the displays and the clock stay with it.
  The Alto of a run whose `power` is `"button"` starts off, until its host calls `powerOn()` of the session.
  `snapshot()` gives its Alto and its packs as they are, and a `RunSession` made from that snapshot is a new Alto that
  runs on from there. `RoomStart` makes the `RunSession` of each Alto of a room, `StartFromScratch` with the packs of its run
  or `StartFromSnapshot` with the Alto of a `RoomSnapshot` (Strategy).

- `snapshots/`: `NamedBlocks` are bytes that name each of their blocks, so a later version finds what it knows and leaves
  the rest; `CompressedSnapshot` keeps a core `Snapshot` as compressed bytes. `MachineHardware` is what a snapshot
  needs an Alto to have, and says in words how another differs. `MachineSnapshot` is one Alto: its hardware, its state, the sheets it has printed (`printed sheet 1` and on, each compressed, in the order they came out; none in one saved before it had them),
  its packs whole, as they are at that moment, and its PROMs (`KeptPROMs`), so opening it needs no file; one saved before it had them, or without them, opens with the PROMs that the host has installed for the machine of the room (`InstalledPROMs`). `OriginalPacks` takes out of a room snapshot what its packs have as those installed do, leaving of each its `PackChanges` (the checksum of the original
  and the sectors that changed), and puts it back from the same packs of the room it opens in; a pack not installed stays whole, and one missing or changed is refused by name. `RoomSnapshot` is the file: every
  Alto of a room, from bytes (`from`) or a path, to bytes or a path (`SnapshotBytes` reads and writes the file). It refuses bytes that are not a snapshot or are damaged;
  `refusalFor(room)` says why a room cannot open it, empty when it can, and `machinesFor(room)` gives its Altos only to
  a room that can. `restoreScreen` puts in a `FrameBuffer` the screen of an Alto as it was saved, with no Alto built, for a host to show. `withNotes` puts in it the `SnapshotNotes` of whoever saves it, a description and an author, each written only if there is one. Names, texts and pack files are not hardware and never keep a snapshot from opening. `withRoomFile` puts in it the `RoomFile` it was saved in, its demo (`rooms/x.json` or `runs/x.json`) and its JSON, and
  `roomFileOr(today)` and `roomOr(today)` give that file and its `Room`, a run on the UDP cable at the host address it was saved with. They give today's
  for a snapshot that carries none, or one this version cannot read. A step that
  changes the shape of a field the core saves goes on reading its old name (`SnapshotNamesTest` lists the names).
  `OfferedSnapshots` are the snapshots a room names whose file is there, for a host to offer: it opens one, or keeps why it was refused.
  `ChosenDemo` is the room or run a user chose, its file and its name: opened with a snapshot it is the room the snapshot carries, with the name and the story of the
  demo of today, and `carriedBy` is the demo of a snapshot opened by itself.
  `SnapshotContents` are what a user chooses that a snapshot carries, its disks, its PROMs and the notes, and leave the rest out of it.
  `UserSnapshots` are those a user saves of a demo, each a file named by its label in the demo's own folder: it lists, saves and
  removes them, and never writes one over another. `SnapshotProposal` is the name that both hosts propose for a new one: its demo, the local day and the time.

Used by `cpp/InterimTests` (its tests are in `src/platform/`), by the Emscripten host and by `cpp/InterimTools`. Include root: this folder
(`-I cpp/InterimPlatform`), as `cpp/Interim` for the core: `#include "files/DiskPackFile.hpp"`. The run files include the
interfaces they implement from `cpp/InterimShared` (`-I cpp/InterimShared`), as every host already builds with it.
