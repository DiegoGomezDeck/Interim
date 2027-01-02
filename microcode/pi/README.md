# Pi to 2,035 decimals in microcode

It finds as many decimals of pi as ENIAC did in 1949, with the same formula, on an Alto II with no disk pack, no operating system and nothing of Xerox's: the machine starts in it. The screen shows
the memory of the sum while it works, and then the decimals, 70 in each row.

`pi.mu` is the source, and `resources/roms/pi/` has its PROM images. After a change, make them again from the root of the repository; a test fails until you do:

```sh
./assemble-microcode.sh microcode/pi/pi.mu resources/roms/pi
```

[The reference](../../docs/reference.md#microcode-of-our-own) has the language. The Alto needs the RAM board, as the microcode uses S registers.

## The algorithm

Machin's formula of 1706: pi = 16 arctan(1/5) - 4 arctan(1/239), and arctan(1/x) = 1/x - 1/(3 x³) + 1/(5 x⁵) - ... It takes 1,463 terms of the first and 430 of the second. A number is 852 bytes, one in
each word of memory.

- From a term to the next there is a division by 25, or two by 239. A table has the quotient and the remainder of each remainder and byte, so a byte is one look at it.
- Each term is also divided by 1, 3, 5 and so on. The divisor is shifted until its high bit is 1, and a table made for each divisor gives a byte of the quotient, with two corrections at most.
- The sum is not carried until the end: its words have room for all the terms.
- To write it, the fraction is multiplied by 100, with a table too: what it carries out are two decimals more.

The sum takes 12.0 seconds of the Alto and the decimals 3.6 more, 15.6 in all. About a quarter of the time of the sum goes to its picture.

## What the screen shows

While it sums, each dot, two dots wide and six high, is a bit of memory. Above is the sum, whose first bytes stop changing first. Below is the term that is added, which empties from the top as the terms
get smaller. Then the decimals take the place of the picture.

## What it leaves in memory

Addresses in octal.

| Address | What |
|---|---|
| 160000 to 161771 | The decimals, two in each word, as a number from 0 to 99. The last word has one more than the 2,035 |
| 176000 | 0 while it works, 177777 when it has finished |
| 176001 | 0 while it sums, 177777 after that |
| 176002, 176003 | Ticks of 38.08 microseconds since it started, high word and low word, stored when it finishes |

## Sources

The calculation of ENIAC is in George W. Reitwiesner, "An ENIAC Determination of pi and e to more than 2000 Decimal Places", Mathematical Tables and Other Aids to Computation, volume 4, 1950: 2,035 decimals
with Machin's formula, in about 70 hours with the handling of the cards.

It is written from the Alto Hardware Manual, and tried on Interim. It takes nothing from Xerox's microcode. ContrAlto 2, another simulator, finds the same decimals with these PROM images. It has not run on a
real Alto.
