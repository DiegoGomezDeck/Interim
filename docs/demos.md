# Demos

Everything that Interim runs, in two kinds:

- A **run** is one Alto with its disks. Each is a file in [`resources/runs`](../resources/runs), named here without `.json`.
- A **room** is several Altos at once, most of them on one Ethernet cable. Each is a file in [`resources/rooms`](../resources/rooms).

The help of each one says step by step what to do, what to see after each step and which disks to get or make first
(the texts are in [resources/help](../resources/help/README.md)). In `room.html` it stays open at the right of the room, or
the tab at the right edge opens it; on the iPad it opens by itself. Its buttons type each command on the Alto. In a room of several Altos the help
is a script of turns: a button for each, with what that Alto does then, opens its card with the steps, and Next goes on to the following Alto.

Interim is also a small museum of the Alto's software. The Lobby tells what the Alto was and who made it, and each help ends with the history
of what it shows, folded, with links to its sources: Wikipedia, those who made it, videos of the time and manuals. The programs that
changed the computers that came after, or whose story should not be lost, have an entry with pictures in its Encyclopedia.

- [Find your way around](#find-your-way-around)
- [Smalltalk](#smalltalk)
- [Writing and fonts](#writing-and-fonts)
- [Drawing and design](#drawing-and-design)
- [Files, printing and the keyboard](#files-printing-and-the-keyboard)
- [Games](#games)
- [Demos to look at](#demos-to-look-at)
- [Tests of Xerox](#tests-of-xerox)
- [The other runs](#the-other-runs)
- [Rooms](#rooms)
- [Snapshots](#snapshots)

## Find your way around

- **The Lobby** draws on each demo what it has: Ready to use (a prepared snapshot), its topics (Smalltalk, Games, Demos, Office,
  Network, Programming, Chips, Tests, System and Modern), Sound and Printer. Modern has the programs written in our time, each
  with its year on its card; every other topic has only what is of the time of the Alto.
- **Focus:** in a room a click or a tap on an Alto focuses it: it takes the keyboard and the mouse, sounds a little louder than the others, and nothing moves. The arrows of its title make it larger and smaller. Pinching on a trackpad or a
  touch screen goes, a stop at a time, from the overview to whole pixels, to all the free space and to one Alto alone, and back.
- **The title of each Alto** shows its speed, a bar for each second, up to the last 40, light blue at real time and red below it, with dots at their
  average. Its arrows make that Alto larger, then alone in the window, and bring the room back.
- **The card of each Alto**, which its title opens, has its name, its speed, Screenshot and Power off, which leaves it black with a Power on
  button in its middle, to start again one that hangs. Under them, in a room of several Altos, are the steps of its turn, whose buttons type each command on it, and
  then, in parts that fold, what its hardware does (tasks, disks, network), the sheets it prints, and its model and its drives, where the web can download a pack with what
  the Alto wrote or change it for a `.dsk` of your computer.
- **The panel at the right**, which the × at its top left closes, as in every panel and card, has Lobby, Overview, Pause, Snapshot, Setup and Its story at its top, and under them Description, Help and Using Interim, which fold. Setup, which opens also before a demo runs, turns off the sound of the hardware, hides the title
  bars of all the Altos, for a clean screenshot, and chooses the background, Original, Black, Gray, White, Beige or Dither, and the border.
- **Using Interim** is the help of the page and the app themselves: which key of today is each key of the Alto, in a drawing, and how the mouse,
  the fingers and the keyset work. Using Interim, in the Lobby, shows it, and so does a part of the panel of a room, folded, on the web and on the
  iPad and iPhone.

## Smalltalk

- What Steve Jobs saw of Smalltalk at PARC in 1979, as Dan Ingalls tells it in The Evolution of Smalltalk (2020), in
  Smalltalk-76: the run `xmsmall` inverts a rectangle, outlines the text selections and scrolls by the pixel, the
  last two by changing the running system; the run `st76` has the scrolling too.
- Smalltalk-72: the run `music` plays the Music System; the run `twang` plays a fugue of Bach with FM synthesis, and you change its sound by drawing the curves of a
  cello; in `score-editor` you write music with the mouse, hear it and keep it on the disk; `sampling-music` plays the same fugue from waves kept in memory. The runs `chrisrock`, `feasting` and `fbrand3` play three more pieces of the disk, silent until
  two orders do without the organ keyboard; in `feasting` a third order corrects one word of its fourth voice, saved wrong on the disk, which stopped the Alto. The six have a snapshot, as they take about two minutes to start. The run `animation` draws with turtles, one of them following the
  mouse, and turns and grows boxes, objects of a class typed there. It also changes the turtle's pen, writes a word at the mouse, opens a second window, lists the files of the disk
  and turns a square into a triangle by changing its program with the mouse, in the editor of 1975.
- Smalltalk-74: the run `smalltalk-74` opens the windows that Alan Kay's group left on October 6, 1977, with the article for Scientific American. Its help repairs
  its menu, as Dan Ingalls did, and then adds, draws with the turtle, shows the screen of the article, changes a letter of the font and opens the programs of the
  system in windows. Its pack is that of the run `st76boot`, very probably the only one with Smalltalk-74 that was saved. It has a snapshot with the menu repaired.
- Icons: the run `pygmalion` is Pygmalion, of 1975, by David Canfield Smith, where icons took their name: you show it with the mouse how to double a 5,
  and it doubles a 21 by itself; it also works out a factorial, step by step. Its disk was lost: the program is the listing of the thesis, typed in, with changes of ours to
  run. It has two snapshots, as it takes twelve minutes to start. `./fetch-resources.sh` builds its pack with the recipe [pygmalion](../recoveries/alto/pygmalion/README.md).
- Simulation: the run `simpulafns` has polygons that jump about, each when its turn comes: a list of events in order of time, as in Simula, the example of simulation of the Smalltalk-72
  manual of 1976. No disk with it is known: it is typed in from two pages printed at PARC in January 1977. It has a snapshot with eight polygons moving.
- Animation: the run `shazam` is SHAZAM, of 1974 and 1975, by Ron Baecker and Tom Horsley, in Smalltalk-72, for children: you draw a ball, show with the mouse how it
  bounces, and it goes on by itself, while you change its drawing. It has a snapshot with the ball moving,
  and another with an original movie of PARC, a basketball that spins. `./build-shazam-pack.sh`, after `./fetch-resources.sh`, has an
  Alto make its pack, once, in 4 to 15 minutes. Its menu pictures and some definitions were lost: ours are those of [altorb](https://github.com/sumim/altorb).
- Smalltalk-76 pictures and programs: the run `st76` shows the five pictures of its disk, an elf and a balloon among them;
  the run `st76-boots` starts QuickSilver, a publication layout system, and two calendars, and its help says what to open in each.
- Smalltalk-80: the runs `st80-maststlk`, `st80-asprstlk` and `st80-st80src` start three of its images. Their help asks them a sum
  and `100 factorial`, and in the first two it reads the code of the turtle and draws the square spiral that its authors left in it.

## Writing and fonts

- Bravo: the runs `nonprog`, `nonprog-bfs` and `proofreader` open Bravo's own manual in Bravo, and their help teaches Bravo in it step by step: undo,
  a paragraph turned into Greek, as in the photo of Bravo in BYTE of September 1981, and a window split in two. The run `bravo` has a help to learn it too.
- Bravo X: the help of `bravox`, `bravox-bfs` and `bravox54` writes a heading, makes it big, bold and centered with the menus, and saves it.
- Spelling: the help of `proofreader` checks a text with mistakes with ProofReader, of 1976, which lists the words it does not know.
- Cut and paste: the run `gypsy` is the editor of 1975 where they took the form of today, by Larry Tesler and Timothy Mott. It runs on the Alto I, on a pack that
  `./fetch-resources.sh` builds from its files in the second archive of the Computer History Museum, as no image of its own is known. It prints, too, on the
  HyType daisy-wheel printer plugged into its Alto: Printer and then Start, and the sheet shows in the card of the Alto.
- TeX: in `tex`, the TeX of 1980 of PARC, a partial backport (its sources cannot show a page on an Alto, and Interim changed them), sets a page in the Alto's fonts, another of mathematics in Knuth's Computer Modern and then a line of yours, and shows them. The room `network-tex` prints them. Only the
  sources survive: `./build-tex-pack.sh`, after `./fetch-resources.sh`, has an Alto compile them, once, in 10 to 20 minutes.
- Mockingbird, backported from the Dorado: in `mockingbird`, the score editor of PARC for composers, of 1980 to 1982, opens a score, whose notes you change, move and
  add with the mouse. It never ran on an Alto: `./build-mockingbird-pack.sh`, after `./fetch-resources.sh`, has one compile its sources, with changes of ours, once, in 15 to 30
  minutes. There is no sound, as it needed a synthesizer, and its Print does not work yet.
- Finished pages: in `straw`, an editor of 1980, you open a photograph, make it lighter, cut it or turn it, move it and add a drawing and letters to its page. Only its
  sources survive for the Alto: `./build-straw-pack.sh`, after `./fetch-resources.sh`, has an Alto compile them, with changes of ours, once, in 5 to 15 minutes. It is slow with
  photographs, a minute or more each time, as its manual warns.
- Links: in `poppy`, a program of 1978, you click a term in bold to jump to where it is defined, in the same document or in another, Back returns, and you can add a
  link of your own. `./fetch-resources.sh` builds its pack from the files in the same archive. In the room `network-poppy` the same documents are on
  Ivy, a file server, as in 1978, and a link that Alan adds shows for Adele.
- Outlines: in `ugh`, an editor in the style of Engelbart's NLS, you fold an outline, move a section with all it hides and unfold it, with one hand on the mouse and the
  other on the keyset, or on the keyboard. `./fetch-resources.sh` builds its pack from the program, in the same archive, and an outline of ours.
- Fonts: in the run `fred` you draw a letter with curves in FRED, PrePress turns it into dots and Bravo writes with it. Its help goes step by step, and
  `./fetch-resources.sh` builds its pack from the programs in the archive of the Computer History Museum.
- Processes and the mouse: in `bounce` you shove a ball, and it bounces from the edges for ever. It is BOUNCE, the example that Bob Metcalfe, co-inventor of Ethernet, wrote
  for the process primitives of the Alto, printed in June 1975. No disk with it is known: `./build-bounce-pack.sh`, after `./fetch-resources.sh`, has an Alto compile the copy of
  its listing, once, in 1 to 5 minutes, as the recipe [bounce](../recoveries/alto/bounce/README.md) tells. A small file is ours.
- Modern, an Alto with nothing of Xerox's: in `prime-sieve` microcode of our own, of 2026, finds the primes below 1,000,000 in the memory that the screen shows, so you see the
  multiples turn black. It needs no disk and no download: its ROM is in `resources/roms/sieve/`, made of [`microcode/sieve`](../microcode/sieve/README.md).
- Modern, as many decimals of pi as ENIAC: in `pi` microcode of our own, of 2027, finds 2,035 of them in 15.6 seconds, where ENIAC took 70 hours in 1949 with the same formula. The
  screen shows the memory of the sum, and then the decimals. It needs no disk and no download either: its ROM is made of [`microcode/pi`](../microcode/pi/README.md).
- Modern, a machine that learns: in `wopr`, a new program of ours of 2027, an Alto knows only the rules of tic-tac-toe and plays against itself, 2,048 times in about 4 minutes, while a graph shows how the
  wins turn into draws. The idea is that of MENACE, which Donald Michie made of matchboxes in 1961. It is in BCPL, in [`bcpl/wopr`](../bcpl/wopr/README.md): `./build-wopr-pack.sh`,
  after `./fetch-resources.sh`, has an Alto compile it, once, in 1 to 5 minutes.
- A language for texts: `poplar`, of 1978 and 1979, by Jim Morris, Eric Schmidt and Philip Wadler, cuts a phrase into words, reads a date, puts a file in order, and has a list with
  no end, as it works out nothing until it is needed. No disk with it is known: `./build-poplar-pack.sh`, after `./fetch-resources.sh`, has an Alto compile the copy of its printed
  listing, once, in 4 to 15 minutes, as the recipe [poplar](../recoveries/alto/poplar/README.md) tells. How it reads files is ours,
  and `exec` is missing.
- Work without paper: `cholla` is what PARC used in the clean room where it made chips. You take a lot of wafers through a step: its bulletin board, its steps,
  the instructions of the furnace, an original recipe of 1983, and a form for the measurements. The lot is invented: `tools/cholla-pack/` has it.
  `./fetch-resources.sh` builds its pack from the files in the second archive of the Computer History Museum.

## Drawing and design

- Draw: the runs `draw`, `nonprog`, `gsl`, `bcpl`, `stancsl` and `mesa6` have it. Their help teaches it with a picture to draw step by step: lines, curves, brushes,
  dashes and a copy in a mirror, as in the photos of Draw in BYTE of September 1981.
- `jam` is JaM, the language that PostScript comes from: you type a line and it draws. `griffin` makes illustrations of lines, curves and filled areas, and
  has ten of PARC to open. `./fetch-resources.sh` builds the pack of each from its files in the second archive of the Computer History Museum.
- `simmos` is SimMOS, a simulator of chips of 1980 that works inside JaM: you write a gate of three transistors and try it, then a shift register, and then a
  circuit of PARC with 581 transistors, where it finds wires that are not joined. `./fetch-resources.sh` builds its pack.
- `beads` is Beads, of 1980, by Will Crowther, the author of the first adventure game: it takes the drawing of two inverters of a chip and squeezes it on the screen, in a
  minute, to a quarter of its width and a fifth of its height. `./build-beads-pack.sh`, after `./fetch-resources.sh`, has an Alto compile its sources, with
  one character changed so that it opens more than one drawing, once, in 3 to 10 minutes.
- `ale` draws plans to scale, in inches: ALE, of 1980, by Dick Sweet, opens the plans of his own kitchen, of 1982. You measure its island, draw a table of the size you want
  and see the sheets of the wiring, the pipes and the darkroom, with one hand on the mouse and the other on the keyset. `./fetch-resources.sh` builds its pack.
- `loom` draws a cloth from the order of its threads and of the pedals of the loom: Loom, of June 1979, by Dick Sweet, weaves its one pattern, Puritan Maiden, and then one of
  yours. It needs an environment of Mesa 5 that seemed lost, and that was inside a game of chess: its history tells how it was found. `./fetch-resources.sh` builds its pack.
- `viewdata` draws a table of numbers as a surface in three dimensions, that you turn and zoom in on with the mouse: ViewData, of 1977, with a table of ours.
  `./fetch-resources.sh` builds its pack from the program in the archive of the Computer History Museum.
- Photographs: in the room `network-photos` an Alto shows with ShowAIS, of 1980, photographs of PARC's archive that Ivy, a file server, keeps: the building of PARC, a mandrill,
  peppers. They come over the cable and appear in dots; the mouse marks what to see closer.
- `markup` paints, with what was almost certainly the first pop-up menu.
- `sil` draws circuits and `icarus` chips, and their help makes an adder and a transistor step by step. `sil` also has three drawings of PARC to open, of 1981:
  the circuit and the wiring of the optical mouse, and the 900 little squares of its chip. `./fetch-resources.sh` adds them to a copy of the pack of `stancsl`.
- `optical-mouse` opens in Icarus the chip itself, of December 1981, by Richard Lyon and Martin Haeberli: its 16 light sensors, the names of the moves it tells apart, and the
  corner where LYON and EYE cross. It has a snapshot with the whole chip drawn. `./fetch-resources.sh` builds its pack, the one of the recipe
  [optical-mouse](../recoveries/alto/optical-mouse/README.md).
- `speech-chip` opens in Icarus the drawing of Synth, a chip by Jim Cherry: the filter of a machine that speaks, not the whole machine. In its corners are its name with a mouth,
  the name of its author, and the squares where the sound goes in and the voice comes out. The chips that were tested were of an earlier version than this one, of August 1981.
  It has a snapshot with the whole chip drawn. `./fetch-resources.sh` builds its pack.
- `menuedit` draws the menu of a program with the mouse, in 1978: its help compiles it with a small program of ours in BCPL and uses it.
- `tajo` is a small version for the Alto, of October 1980, of the windows where Xerox's programmers worked: they overlap, and you move them, stretch them, turn them into
  icons, and open and write files in them, with menus under the pointer. With it goes Blow, a tool of theirs. `./fetch-resources.sh` builds its pack.
- The Alto of BYTE's article of September 1981: the run `stancsl` is a disk of Stanford's Computer Science Department of that year, with
  Neptune, Draw and Icarus. Its Executive asks for a name and a password, and any will do.

## Files, printing and the keyboard

- Files with the mouse: Neptune, in the runs `neptune`, `nonprog`, `gsl`, `bcpl`, `stancsl`, `mesa5`, `mesa6` and `alto-boots`, copies and deletes the files you
  mark; the help of each one says how.
- DDS, in the run `dds`, sorts the files of a disk, chooses them by a part of their name, shows what they say and draws what fills the disk. Its help goes step by
  step with memos of ours, and `./fetch-resources.sh` builds its pack.
- Crumple, in the run `crumple`, makes a file smaller and locks it with a key, in 1977. Its help locks a letter of ours, tries a wrong key and opens it with the
  right one.
- Printing: the run `spruce-print` prints two sheets on the Dover, to keep as PDF, or as PNG on the web.
- The fonts of PARC: the run `font-sampler` shows in Bravo a page with a line in each of ten fonts, from Old English to Cyrillic, and prints it on the Dover
  with the fonts of Clover, a printer of PARC. It also prints A Font Sampler, the one that Lyle Ramshaw made there in 1981. `./fetch-resources.sh` builds its pack.
- Symmetry: the run `symmetry` prints on the Dover the patterns of commas that PARC drew in 1981 with Markup, one for each of twelve ways to repeat a drawing on a
  plane, and four in two colors. `./fetch-resources.sh` builds its pack.
- The keyboard: the run `keytest` starts KeyTest, which draws the Alto's keyboard and blackens each key you hold; its help
  has the drawing with the key of today for each one of the Alto.

## Games

Each one of these has its run, its picture and its keys:

- `pinball`, which sounds, `astro-roids`, `missile-command`, by the later head of software at Apple, and `star-wars`, of January 1978, where you
  fly into the trench of the Death Star.
- `invaders`, `galaxian`, `breakout`, `pac-man`, version 7, and `pac-man-6`, version 6.2, follow the arcade games of their names; `iran-wars` is
  Invaders with OPEC tankers and oil wells.
- `blackjack` can also teach you to count cards. The program is of 1980; the file with its cards is lost, and the recipe [blackjack](../recoveries/alto/blackjack/README.md)
  tells how we drew others.
- `polish-pong` is a Pong with no paddles, and `pool` a pool table, both played with the mouse.
- `trek-79` is the Star Trek of the 70s for one player; `othello`, `reversi` and `mastermind` play against you.
- `life` is the Game of Life of Conway, `rubic` the cube of Rubik, `cutie` and `turkey` two sliding puzzles, `mugshot` faces in pieces, and
  `maze` draws mazes and solves them.
- `kids` makes pages for children and prints them on the Dover: mazes with their way out, word searches with the animals of a list of ours, and sums with their
  answers, others each time. The programs are of Dick Sweet, of Xerox, from 1980 to 1982, and `./fetch-resources.sh` builds their pack.

The runs `games`, `gamesb`, `clark-games` and `netboot-games` have more games and graphics, each started with a command.
Pinball, in `pinball`, `games`, `gamesb`, `netboot-games` and `alto-boots`, sounds through the loudspeaker plugged into the Alto of the run.
The games for two are [rooms](#rooms).

## Demos to look at

- `globe` is the Earth turning, `alto-clock` a clock with hands, `dali-clock` a clock whose digits melt, `dancing-cube` a cube of lines, and
  `kaleidoscope`, `kinetic`, `petal` and `polygons` draw figures without end.
- `fog` measures how hard a text is to read, by the length of its words, its sentences and its paragraphs. It is of 1980 and works inside Laurel, the mail program: you
  give it a letter and it answers with another. The run has a fable, of index 3, and the start of a speech of Lincoln, of index 10.
- `laurel-jam` is JaM, the ancestor of PostScript, inside Laurel, as Doug Brotz and John Warnock joined them in June 1981 to send each other pictures by mail. A letter
  brings a drawing written as a program: you give it to JaM with Shift and the mouse, and the tree appears under the letter. This JaM draws with letters only; `jam` has
  lines and curves.
- Programs inside the mail: Laurel, the mail program, has a command, Run, that runs others in its window. In `basic` it is a BASIC, of 1983, and its help writes a
  program that draws a sine; in `kal`, a kaleidoscope that draws another figure when you give it other numbers. They need no mail server, and
  `./fetch-resources.sh` builds the pack they share from the files in the second archive of the Computer History Museum.
- `calculator` is a pocket calculator of 1975 whose keys you press with the mouse.
- `ti-55` is another one, of 1981: a scientific calculator, with sines, logarithms, powers, roots and a memory, that writes under it a tape of what you do. Its menu of keys
  was drawn with MenuEdit, the program of the run `menuedit`.

## Tests of Xerox

`dmt` tests the memory, `madtest` the microcode and the arithmetic, and `crttest` shows the grids that adjusted the screen.

## The other runs

All, in the Lobby, shows the rest: more packs of Smalltalk, Mesa, BCPL and the Alto OS as they were kept, the print, mail, file and gateway servers on
their own, and the diagnostics of the machine, the disks and the printer. `cable-diag`, on ContrAlto's UDP cable, is the only run that is not on the web.

## Rooms

A room is a JSON file in `resources/rooms/` that says all of each of its Altos, with the keys
of a run file, so it needs no other file. All of them run at once; a click or a tap on one gives it the keyboard and the mouse. All of them are heard, that one a little louder.

| Room | Altos | Cable |
|---|---|---|
| `smalltalks` | Smalltalk-72, Smalltalk-74, Smalltalk-76 and Smalltalk-80 | no |
| `two-stations` | One Alto fetches a file from another with Ftp | yes |
| `time-server` | An Alto learns the time and its network number from the Mesa Gateway | yes |
| `network-names` | Ftp opens a connection by the other Alto's name, which the Mesa Gateway looks up | yes |
| `network-grapevine` | Two servers of Grapevine, Chelois and Aurora, with the registry of PARC of 1983: turn one off and the other answers the same. From scratch they take more than an hour and a half, so open it from its snapshot | yes |
| `network-grapevine-mail` | A visitor writes to a curator with Laurel 6.1, through a server of Grapevine; NameMatch searches the names of Xerox of 1983, and RemoteTTY lets another Alto read the mail. In its snapshot the server has the registry of PARC; from scratch it is a new one, with a registry of yours | yes |
| `network-netexec` | NetExec loads programs that the Mesa Gateway serves over the cable, not from the Alto's disk | yes |
| `network-new-alto` | An Alto with an empty disk starts over the cable, erases its disk, installs its system and fetches its programs from an IFS file server, with the list that Xerox kept for a new disk. Make the server's disk first, once: `./fetch-resources.sh` and then `./build-indigo-pack.sh` | yes |
| `network-maze-war` | Maze War for two | yes |
| `network-etherwatch` | Two Altos play Maze War, and a third one, a silent observer, watches their packets with EtherWatch | yes |
| `network-control` | Two Altos watch the Mesa Gateway: GateControl asks it questions, by mouse, and PupWatch shows the packets as they go by | yes |
| `network-trek` | Trek for two | yes |
| `network-battleship` | BattleShip for two, in turns | yes |
| `network-chess` | Chess for two people: each move shows on both boards | yes |
| `network-go` | Go for two people, on a board of nine by nine | yes |
| `network-telesil` | Two people draw on the same page with TeleSil, of 1977, which we adapted to a later Mesa. Make its disk first, once: `./fetch-resources.sh` and then `./build-telesil-pack.sh` | yes |
| `network-chat` | Two Altos in conversation with Chat | yes |
| `network-teleswat` | Swat, the debugger, on one Alto debugs the other | yes |
| `network-messenger` | A message wakes an Alto that was asleep, testing its memory, and goes by on its screen | yes |
| `network-print` | An Alto sends a memo to the print server, whose Dover prints it | yes |
| `network-bravo-print` | You write a line in Bravo and print the document on the Dover | yes |
| `network-ledger` | Ledger turns a list of invented checks into the account book of a home, and the Dover prints it | yes |
| `network-tex` | TeX sets a page in the Alto's fonts, another of mathematics in Knuth's Computer Modern and a line of yours, and the Dover prints them. Make its disk first, once: `./fetch-resources.sh` and then `./build-tex-pack.sh` | yes |
| `network-mail` | Alan writes to Adele with Laurel, through an IFS file server. Make its disk first, once: `./fetch-resources.sh` and then `./build-ivy-pack.sh` | yes |
| `network-office` | An office with all its machines, on six Altos: Alan writes to Adele with Laurel, her loudspeaker plays when the letter comes, and the Dover prints it; beside them Gypsy, with no cable, prints on its daisy wheel. Make the server's disk first, once, as for `network-mail` | yes |
| `network-poppy` | Alan and Adele read with Poppy the documents of an IFS file server, and share a link. Make the server's disk first, once, as for `network-mail`; if you made it before it had these documents, run `./build-ivy-pack.sh` again | yes |
| `network-photos` | An Alto shows with ShowAIS the photographs of an IFS file server. Make the server's disk first, once, as for `network-mail`; if you made it before it had the photographs, run `./build-ivy-pack.sh` again | yes |
| `network-smalltalk-ftp` | Smalltalk-76 fetches a picture from another Alto and shows it | yes |

`time-server`, `network-netexec`, `network-new-alto`, `network-control`, `network-mail` and `network-poppy` can start from a [snapshot](#snapshots) with their servers ready, `network-telesil` with its two Altos connected, `network-office` with its servers ready, Laurel open for both and Gypsy at its File Cabinet, or from another with all of them at work, `network-grapevine` with its two servers running, `network-grapevine-mail` with its server running and Laurel open for both, and `smalltalks` with its four Smalltalks open.

## Snapshots

A snapshot is a room saved as it was at one moment, its packs inside. It is a file to hand out, as a Smalltalk image is, but it holds
Xerox software, so mind whom you give it to.

**Make one.** Snapshot, at the top of the right panel. On the iPad and iPhone it keeps every Alto as it is at that moment, packs
included, under the name you give it, and the app offers it the next time you open that room or run. Swipe it to the left
to export it or delete it. On the web it asks what it carries, its disks and its PROMs, and the browser
downloads it; neither the page nor the server keeps it, and Open…, in the Lobby, starts from it. As you save it you can type a description and an
author, and both show where a snapshot is chosen or opened.

**Open one.** Open…, in the lobby of the web, and the folder button in that of the app open it in the room it carries, with neither that
room, nor its packs, nor the PROMs installed. On the iPad and iPhone a tap on it in Files, or AirDrop, opens it too.

- It carries the JSON of its room or run and opens in that room, though today's file says something else. One saved before snapshots carried it
  opens as long as the room's hardware is the one it was saved with; if not, it says what changed.
- It carries the sheets printed until then, and they are in the card of the Alto that printed them, as PDF too. One saved before snapshots carried them opens
  with none.
- It does not carry the help nor the background image.
- One saved without its disks has only what changed in each, and one without its PROMs has none: they open only where those same disks, or the
  PROMs, are installed, and otherwise say which is missing.

The help shows only the steps that are left in a snapshot of the demo, with the others folded, and the title bar of each Alto names the snapshot under the name of the Alto.

**Rooms that start from one.** A room or run file can name its own `snapshots`, and `room.html` and the app then ask as they open the room: Start
from scratch, set apart at the top, or one of the snapshots, each with what is left to do and the screen of every Alto. These files are not in git and no
script downloads them, as they have the packs inside; without its file a room or run asks nothing and starts from scratch:

| File in `resources/restricted/snapshots/` | What is ready |
|---|---|
| `time-server.snapshot` | The room `time-server` after the `UseCurrent!` of its help |
| `network-netexec.snapshot` | The room `network-netexec` with its Gateway ready |
| `network-new-alto.snapshot` | The room `network-new-alto` with its Gateway and its file server in operation, and the new Alto, its disk still empty, at NetExec |
| `network-control.snapshot` | The room `network-control` with its Gateway ready |
| `network-telesil.snapshot` | The room `network-telesil` with its two Altos connected and a drawing begun |
| `network-grapevine-repaired.snapshot` | The room `network-grapevine` with Chelois and Aurora running, the damaged file of the mailboxes of Chelois made again, the registry copied, and Chat at the question of the address |
| `network-grapevine-mail.snapshot` | The room `network-grapevine-mail` with Aurora running, the registry of PARC and two users more, and Laurel open for the visitor and the curator: only the letter is left to write |
| `network-mail.snapshot` | The room `network-mail` with its mail server and its Gateway in operation, and Laurel open for Alan and Adele: only the letter is left to write |
| `network-office.snapshot` | The room `network-office` with its mail server, its print server and its Gateway in operation, Laurel open for Alan and Adele, and Gypsy at its File Cabinet |
| `network-office-busy.snapshot` | The same room at work, to look at in the Overview with no Alto in use: a command file of Alan copies a file from Ivy and back and prints on the Dover, over and over, a letter is on its way to Adele, and Gypsy types one page and then rests |
| `xmsmall.snapshot` | The run `xmsmall` with Smalltalk-76 open and the three demos Steve Jobs saw written, the first one selected: only `doit` is left |
| `griffin-three-altos.snapshot` | The run `griffin` with the three Altos of AltoCover drawn, which takes ten minutes, to draw on top of them |
| `simmos-ready.snapshot` | The run `simmos` with SimMOS loaded, which takes two and a half minutes, to go straight to the first gate |
| `pygmalion-ready-to-teach.snapshot` | The run `pygmalion` with Pygmalion on the screen, which takes twelve minutes, to teach it a program with the mouse |
| `pygmalion-factorial-of-3.snapshot` | The run `pygmalion` with a 3 in the icon that knows the factorial: only `Eval (6)` is left |
| `shazam-ball.snapshot` | The run `shazam` with a ball that bounces, drawn and moved with the mouse, to change it or make another |
| `shazam-basketball.snapshot` | The run `shazam` with an original movie of PARC, a basketball that spins, already read, which `moviein` cannot do |
| `simpulafns-eight-polygons.snapshot` | The run `simpulafns` with eight polygons moving, which takes two minutes, to add more |
| `twang-ready.snapshot` | The run `twang` with the fugue read: only `fuga10 p` is left |
| `score-editor-song.snapshot` | The run `score-editor` with a song for two voices written with the mouse: only a click on `once` is left |
| `sampling-music-ready.snapshot` | The run `sampling-music` with the fugue read: only `fuga10 p` is left |
| `chrisrock-ready.snapshot` | The run `chrisrock` with the piece loaded and the organ keyboard done without: only `cj4 p` is left |
| `feasting-ready.snapshot` | The run `feasting`, the same, with the end of its fourth voice corrected: only `feast p` is left |
| `fbrand3-ready.snapshot` | The run `fbrand3`, the same: only `brand3 p` is left |
| `smalltalk-74-repaired.snapshot` | The run `smalltalk-74` with its windows as they were found and its menu repaired, which the original needs after each start |
| `optical-mouse-chip.snapshot` | The run `optical-mouse` with the whole chip drawn, which takes more than ten minutes, to go straight to its sensors and its corners |
| `speech-chip.snapshot` | The run `speech-chip` with the whole chip drawn, which takes ten minutes, to go straight to its mouth and its author |
| `network-poppy.snapshot` | The room `network-poppy` with its Gateway and Ivy in operation, and Poppy open for Alan and Adele: only `Info` is left |
| `four-smalltalks-repaired.snapshot` | The room `smalltalks` with its four Smalltalks open and the menu of Smalltalk-74 repaired |

To offer one of yours, copy the exported or downloaded file to that folder and name it in the `snapshots` of its room or run file. Build the web page
or the app again, and start `./serve-wasm.sh` again, as it lists them as it starts. `./fetch-resources.sh` keeps them.
