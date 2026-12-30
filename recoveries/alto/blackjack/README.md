# BlackJack, with cards drawn again (1980)

[More recipes: other software of Xerox PARC, running again](../../README.md)

To see it in [Interim](https://github.com/DiegoGomezDeck/Interim), our own emulator, open the demo `blackjack`.

BlackJack is a game of cards for the Alto that also teaches you to win: ask it for the "Ten Count Strategy" and it tells you when a play is wrong, and which one is right.
Its file is of January 26, 1980. The program survived on a disk of games, but the file with its cards, `bjfont`, did not, and without it BlackJack does not play.

**The program is Xerox's, as it was. The pictures of the cards are ours**: the suits, the values in the lower corner, the edges and the back. We have not seen the original ones, not even in a photograph.

<img src="images/hands.png" width="48%" alt="Five hands against the dealer"> <img src="images/wrong-play.png" width="48%" alt="Wrong Play: Correct Play is Double Down">

Five hands, two of them from a pair of sevens that we split; a sixth position had a blackjack and is already paid. The dealer has 20. At the right, the program corrects a play: with 11 against a 6, the right one is to double the bet.

**There is no Xerox software here**, only our scripts, our drawings and these notes. The script downloads the program and a typeface from the sites that publish them. The
Computer History Museum offers its files for non-commercial use only: read its terms before you run the script.

## Build the pack

You need `bash`, `curl`, `tar`, `shasum`, `python3` and a C compiler.

```sh
./build-blackjack-pack.sh
```

It writes `blackjack.dsk`, a Diablo 31 pack, and checks that it has the sha256 it had for us.

## Use it

Load `blackjack.dsk` in drive 0 of an Alto II with 1K of control RAM.

1. Type `BlackJack` and Return, and wait some 15 seconds.
2. Answer `n` to the instructions, which are lost. Return accepts what each of the other questions proposes. You can play up to six hands.
3. `PLACE BETS`: two asterisks mark whose turn it is. Type an amount and Return, or only Return to bet 10.
4. Wait until the asterisks show below the dealer's cards, and play each hand, from right to left. Keys that you press before are lost.

| Key | Play |
|---|---|
| Return | Stand |
| Space | Hit: one more card |
| `d` | Double down |
| `s` | Split a pair |

Any key while the dealer plays brings a menu, with the prompt `>`. There `?` lists what it has, `c` and Return go on, and `q` and Return leave the game.

## What was missing

The pack [games.dsk](https://github.com/hsnaves/alto_files) has `BlackJack.RUN`. The program looks for three files that are not on it:

- `Clarity14.strike`, the typeface of all its texts, and of the value in the upper corner of each card. It is in the [archive of PARC](https://xeroxalto.computerhistory.org/), and the script takes it from there.
- `bjfont`, the cards. We looked for it, by its name and by its shape, on every Alto disk that we have, deleted files included. It is not there.
- `bjhelp.txt`, the instructions. It is not there either. The game does without it: it says `No "bjhelp.txt" file` and goes on. We did not write one.

## How we made the cards again

The program says what the file must be like, by how it reads it: one word with the length, and then a typeface in the Alto's `.al` format, without its first two words.
Then we played with a file where each character was different, to see where each one went:

| Characters, in octal | What they draw |
|---|---|
| 0 to 3 | The four suits |
| 12 to 15 | The same suits, upside down |
| 16, 17, 20, 21 | A, J, Q and K for the lower corner, upside down |
| 22 to 33 | 1, 0 and 2 to 9, for the same corner |
| 7 and 10 | The left and right edges of the card |
| 11 | The back |

[cards.txt](cards.txt) has our drawings, made of `#` and `.`, and `make-bjfont` turns them into the file. Change them, and you have your own cards. The script then stops, because the pack is not ours any more: change its sha256 too.

## What is a deduction, and what we did not see

- The size of the suits, 9 by 9 dots, is a deduction: the program puts them 10 dots apart.
- Which suit is which is our choice: clubs, diamonds, hearts and spades. The program only numbers them, and the game plays the same.
- J, Q and K have no figure, only their letter and their suit. The program puts nothing else on them.
- The strategy is likely the one of [Edward O. Thorp](https://en.wikipedia.org/wiki/Edward_O._Thorp), whose book of 1962, "Beat the Dealer", has a [ten count](https://exhibits.lib.uci.edu/thorp/beat). The program does not name him.
- We do not know who wrote BlackJack.
- We saw the insurance, against an ace of the dealer, only when the program played alone. We did not try it by hand.
- We ran it on Interim, as an Alto II, and on no other emulator nor on a real Alto.

## Thanks

To hsnaves, for [palo](https://github.com/hsnaves/palo) and [alto_files](https://github.com/hsnaves/alto_files), where the program is; to PARC and the Computer History Museum, for the archive.

The scripts, the drawings and these notes are under the [MIT license](../../LICENSE). It does not cover the files that the script downloads.
