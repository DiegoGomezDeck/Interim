# The sieve of Eratosthenes in microcode

It finds the primes below 1,000,000 on an Alto II with no disk pack, no operating system and nothing of Xerox's: the machine starts in it. The screen shows the sieve itself, 606 by 808 dots,
while it works. After 5 seconds of whole passes it stops, and the last sieve stays on the screen.

`sieve.mu` is the source, and `resources/roms/sieve/` has its PROM images. After a change, make them again from the root of the repository; a test fails until you do:

```sh
./assemble-microcode.sh microcode/sieve/sieve.mu resources/roms/sieve
```

[The reference](../../docs/reference.md#microcode-of-our-own) has the language. The Alto needs the RAM board, as the microcode uses S registers.

## The algorithm

One bit for each odd number, 500,000 bits. A pass clears them all, and then takes each factor from the sieve itself and marks its odd multiples one by one from its square, until the square is past
1,000,000. A mark is a fetch and a store, 10 cycles.

## What it leaves in memory

Addresses in octal.

| Address | What |
|---|---|
| 1000 | 0 while it works, 177777 when it has finished |
| 1001 | Whole passes made, stored after each pass |
| 1002, 1003 | Ticks of 38.08 microseconds since it started, high word and low word, stored when it finishes |
| 1020 to 1037 | A table of its own: the word 1020 + n has only bit n |
| 2756 to 77777 | The sieve, 31,250 words |

Bit i of the sieve, the most significant of each word first, is the number 2i + 1, and 1 says that it is not prime. The number 1 is marked, so the zeros are the odd primes: with 2, 78,498.

The screen has room for 30,704 words: the last 546 are not on it, nor the last 2 bits of each 38 words.

## Sources

It is written from the Alto Hardware Manual, and tried on Interim. It takes nothing from Xerox's microcode.

The manual does not say which bits of an address are the row that a memory cycle refreshes. The microcode takes chips of 16K bits, with 128 rows to refresh in 2 milliseconds, and counts the rows in both halves
of a chip's address at once. It has run on Interim only, not on a real Alto.
