# InterimPlatform

Native C++ shared by the hosts and the tests: the code a platform needs and the core only sees through its interfaces.
Babel converts only `cpp/Interim`, so it never sees this folder, and the code here may use the whole standard library
(files, exceptions).

- `files/`: `PROMImageFiles` reads the PROM images that `PROMImages` gives to the core; `DiskPackFile` reads a `.dsk`
  into the `DiskPack` the drives read and write (in memory only, nothing is written back; `bytes()` gives that copy,
  as a `.dsk`). `TridentPackFile` is the `TridentPack` of a `.dsk80` (T-80) or `.dsk300` (T-300) image, as ContrAlto 2
  lays it out (2074 bytes a sector), refusing an image of any other size, or a blank pack of a `TridentGeometry`.
  `RunFolderFiles` is the `RunFolder` of a folder of run files and `LocalResourceFiles` the
  `ResourceFiles` that look at the device's files (`cpp/InterimHost`'s `RunCatalogue`, `Run`).
- `listing/`: `AltoFileListing` writes the files of an `AltoFileSystem` (`cpp/Interim/filesystem/`) one per line,
  `name,bytes,created,written`, the times as ISO 8601 in UTC or empty when never set, in SysDir's order. `DskLs` is
  the `dsk-ls` command: it lists the `.dsk` it is given, or tells on its error stream how to use it or why it cannot.
- `hashing/`: `FNV1a`, the hash that compares a run with ContrAlto 2's (memory, frames).
- `network/`: `UDPEncapsulation`, the `PacketEncapsulation` Adapter over a POSIX UDP socket: it sends the
  `UDPEncapsulationFrame` datagrams ContrAlto 2 exchanges (port 42424, broadcast) and, when the host calls
  `receivePending()` between cycles, delivers the packets waiting on the socket, without threads, dropping its own.
  It makes its socket calls through `SocketCalls` (the POSIX ones), so a test can give it calls that fail.

Used by `cpp/InterimTests` (its tests are in `src/platform/`) and by the Emscripten host. Include root: this folder
(`-I cpp/InterimPlatform`), as `cpp/Interim` for the core: `#include "files/DiskPackFile.hpp"`. The run files include the
interfaces they implement from `cpp/InterimHost` (`-I cpp/InterimHost`), as every host already builds with it.
