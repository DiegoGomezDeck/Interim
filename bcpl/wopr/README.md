# WOPR, an Alto that teaches itself tic-tac-toe

It starts with only the rules, plays against itself 2,048 times in about 4 minutes, and shows in a graph how the wins turn into draws. It is a new program, of 2027, not one of
Xerox PARC, in BCPL, the language of much of the software of the Alto. The run `wopr` of Interim opens it.

`./build-wopr-pack.sh`, after `./fetch-resources.sh`, has an Alto compile it with Xerox's BCPL of 1977. The `WOPR.Run` that comes out also holds pieces of Xerox's library, so it is not in the repository.

## How it learns

The idea is that of [MENACE](https://en.wikipedia.org/wiki/Matchbox_Educable_Noughts_and_Crosses_Engine), which Donald Michie made of 304 matchboxes and colored beads in 1961.

- Each position that a move can leave has a number of beads, 32 at first. The program takes a move at random, and one with more beads comes out more often. It never looks ahead.
- After a game each move of the winner gains a bead and each move of the loser loses one. In a draw all gain one.
- The move that won gets 255 beads, and the one that let it win is left with 1. When all the answers to a move are left with 1, that move gets 255 and the mistake was the move before it.
  That is ours, not Michie's: what is proved goes back from the end of the games to their beginning.
- The eight images of a board, turned and in a mirror, learn together.

A move that is not proved bad keeps at least 2 beads, and one that is, 1: so about one game in twenty is still not a draw at the end.

## The files

| File | What |
|---|---|
| `game.d` | One game: its moves and the number of each of its positions |
| `rules.c` | The rules, and the number of a position: a digit in base 3 for each square |
| `beads.c` | What it knows, two positions to a word, and how it learns and chooses |
| `tally.c` | The results, and the graph |
| `screen.c`, `bitblt.c` | The screen, from its own display list |
| `map.c`, `missiles.c` | The map behind the board, and the missiles that cross it |
| `sound.c`, `tone.a` | The loudspeaker of the utility port: a tone for X, a lower one for O and a trill |
| `wopr.c` | What it does, and the keys |
| `tests` | The tests, which run on an Alto |

## The tests

From the root of the repository, in 2 to 4 minutes:

```sh
build/InterimTools/room-operator resources resources/restricted tools/wopr-pack/compile.room.json tools/wopr-pack/test.operator
```

An Alto compiles them and runs them, and the command fails if one does. `./fetch-resources.sh` has to put your change on the disk first, and the sha256 in `tools/wopr-pack/pack` and in `resources/MANIFEST.sha256`
has to be that of the new disk.

## What is not ours

The land of the map comes from [Natural Earth](https://www.naturalearthdata.com/) (1:110m, in the public domain), at 128 by 64 points. The name is a greeting to the film WarGames, of 1983. Nothing else comes from it:
the sounds and the pictures are ours.
