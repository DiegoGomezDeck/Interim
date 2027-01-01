# The Scavenger, and a disk that lost its directory (1982)

[More recipes: other software of Xerox PARC, running again](../../README.md)

The Scavenger is the program of PARC that repairs the disks of the Alto. It reads every page of a disk, one by one, finds which ones belong together, and writes the directory again.
Its source names its authors: James H. Morris designed and built it in 1974, Richard K. Johnsson maintained it from 1976 to 1981, and David R. Boggs renovated it in 1982.

Here it works on real damage. `mazeWar.dsk`, a disk that [bitsavers](http://www.bitsavers.org/) publishes, has lost its first cylinder: the page that starts the Alto and the
beginning of the directory are garbage, and an Alto does not start from it. The Scavenger gives back its 79 files.

<img src="images/files-return.png" width="48%" alt="The Scavenger puts the lost files in the directory and asks for a new name"> <img src="images/maze-war.png" width="48%" alt="Maze War, started from the repaired disk">

At the left, the Scavenger puts the files back in the directory, and asks for the name of one whose name is damaged. At the right, Maze War, started from the repaired disk.

**There is no Xerox software here**, only a script and these notes. The script downloads the files from the sites that publish them. The Computer
History Museum offers its files for non-commercial use only: read its terms before you run the script.

**This recipe builds on two others: [Boot files](../boot-files/README.md)**, whose disk has the Scavenger of September 29, 1982, **and [The disk of Stanford](../stanford-disk/README.md)**, whose tool writes words in a page of a disk.

## Build the packs

You need `bash`, `curl`, `tar`, `python3`, `shasum` and a C compiler.

```sh
./build-scavenger-packs.sh
```

It writes two packs, and checks that they have the sha256 they had for us:

- `alto-boots.dsk44`, a Diablo 44 pack with the Scavenger.
- `damaged.dsk`, a Diablo 31 pack: `mazeWar.dsk` with [one small repair of ours](#what-the-scavenger-cannot-see).

Keep a copy of `damaged.dsk`: the Scavenger writes on it.

## Check a disk that works

The simplest use. Most disks of the Alto have a Scavenger of their own. In [Interim](https://github.com/DiegoGomezDeck/Interim), our own emulator, open the demo `bcpl`:

1. Type `Scavenger` and Return.
2. `Do you want to change disks?` Press `n`.
3. `May I alter your disk to correct errors?` Press `y`. With `n` it only tells what it would do.
4. In one or two minutes the Executive comes back and says `You have a beautiful disk!`

## Repair the damaged disk

A disk that does not start cannot repair itself. You start the Scavenger from a good disk, and then change the disks, while it waits.

1. Load `alto-boots.dsk44` in drive 0 and type `BootFrom Scavenger.boot` and Return.
2. `Do you want to change disks?` Press `y`.
3. `Change them now.` Load `damaged.dsk` in drive 0, **without starting the Alto again**, and press any key. In Interim, press `Change…` beside `Drive 0`, in the card of the Alto.
4. `Ready to scavenge a single model-31 file system`. Press `y`, and `y` again to let it alter the disk.
5. `Hard error at VDA 1b`, the first damaged page. `May I rewrite the page?` Press `y`.
6. `This looks like part of a two disk file system`. It is not: the garbage looks like that. The Scavenger wants to be sure. Type `BANZAI!`, in capitals, and Return.
7. It asks for 22 pages more. Press `y` for each one, the last at `VDA 27b`, in octal. If it asks for `VDA 30b`, **stop**: see [the emulators](#which-emulator).
8. Wait about a minute, while it reads the disk. Then the files come back: `Inserted`, a name, `in directory SysDir`.
9. `Filename "HELVETICA12.AL...` `has bad syntax.` Type `Helvetica12.al` and Return.
10. The Alto starts from the repaired disk, and the Executive says `See Scavenger.Log$`.

<img src="images/banzai.png" width="48%" alt="The Scavenger asks for the word BANZAI!"> <img src="images/started.png" width="48%" alt="The Executive, started from the repaired disk">

Step 6, and step 10.

Then `?` lists the files, `Type Scavenger.Log$` shows all that the Scavenger did, and `MazeWar` starts the game: `n` to the help, and Return to your name and to the host.

## What came back

- The 79 files, in a new directory. One of them, a typeface, lost the end of its name.
- The page that starts the Alto. The Scavenger writes it again from the file `Sys.Boot`.
- `Scavenger.Garbage$`, with the 38 pages that it could not give to any file.

We compared the files before and after. Only `DiskDescriptor` changed: it is where the system keeps which pages are free.

Maze War was not lost: the same program is on other disks.

## What the Scavenger cannot see

After the Scavenger, the disk as we found it has all its files and still shows a blank screen. In one page of `Executive.Run`, the program that reads your commands, the first 19 words are wrong, most of them moved by one bit.
It is probably an error of when somebody copied the disk, but that is **a deduction**.

A real disk keeps a checksum with each page, and that could have told it. The image has none, so to the Scavenger the page is good.

The archive of PARC has that same version of the program, `executive.run!12`, and our script takes the 19 words from there. That repair is ours. All the rest is the work of the Scavenger.

## Which emulator

You need one that changes the disk of an Alto while it runs.

- **Interim**, on the web. Open the demo `alto-boots`, which has the first pack in its drive. `Change…` puts in the other one and the Alto goes on. At the end, `Download` gives you the repaired disk.
- **[ContrAlto 2](https://github.com/jdersch/Contralto2)** changes the disk, but then, with this one, it does not leave the first cylinder: it asks also for page `30b`, which is good, and for those that follow. Do not say yes: it would write over good pages.
  The cause is in `InitSeek` of `DiskController.cs`: when the arm is already where it has to go, `_restore` stays on. With `_restore = false;` in its last branch, it repairs the disk as Interim does. We tried it on version `35aff04`, with a small program of ours in place of its windows.

## What we did not see

- We ran it on an Alto II with 1K of control RAM, never on an Alto I nor on a real Alto.
- The Scavenger of January 7, 1980, which most disks have, gives back the same 79 files, but it does not write the page that starts the Alto. This disk needs the one of 1982.
- It does not always win. On `os12.5.empty.dsk`, another damaged disk, with only two free pages, the one of 1982 fell into the debugger. The lack of room is the likely cause.

## Thanks

To James H. Morris, Richard K. Johnsson and David R. Boggs, for the Scavenger; to Al Kossow, for bitsavers; to hsnaves, for [palo](https://github.com/hsnaves/palo) and [alto_files](https://github.com/hsnaves/alto_files); to Josh Dersch, for ContrAlto; to PARC and the Computer History Museum, for the archive.

The script and these notes are under the [MIT license](../../LICENSE). It does not cover the files that the script downloads.
