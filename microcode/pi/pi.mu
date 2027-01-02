// Pi to 2,035 decimals on an Alto II that has no disk, no operating system and no other microcode.
//
// Machin's formula: pi = 16 arctan(1/5) - 4 arctan(1/239), with arctan(1/x) = 1/x - 1/(3 x^3) + 1/(5 x^5) - ...
// Microcode written from the Alto Hardware Manual: the numbers of sections are the manual's. README.md has the algorithm.

// A long number is 852 bytes, one in each word of memory, the most significant first. Bytes 0 and 1 count units of 65536.

.constant CELLS           852
.constant TABLE           0
.constant RECIPROCALS     175000B
.constant RECIPROCALS.HALF 76400B   // as an address of RECIPROCALS is twice 76400B + n
.constant SUM             171000B
.constant SUM.END         SUM + CELLS
.constant SUM.LAST        SUM.END - 1
.constant TERM            SUM + 1008          // 56 rows of the picture after the sum
.constant TERM.END        TERM + CELLS
.constant TO.TERM         TERM - SUM
.constant FRACTION        TERM + 4  // the decimals come from here, the least significant byte first
.constant FONT            174600B
.constant WORK            167400B   // all of the above but TABLE
.constant WORK.END        177000B

// What the microcode leaves in memory. TICKS is a double word.

.constant PAIRS           160000B   // the decimals, two in each word
.constant FINISHED        176000B
.constant SUMMED          176001B
.constant TICKS           176002B

.constant SCREEN          62000B
.constant SCREEN.END      SCREEN + 30704
.constant LINE.WORDS      38
.constant FIRST.PLACE     SCREEN + 381        // 10 lines and a word
.constant COUNT.PAIRS     1018
.constant ROW.PAIRS       35
.constant BEFORE.ODD      SCREEN - 1
.constant BEFORE.EVEN     SCREEN - 1 - LINE.WORDS
.constant NEXT.ROW        953                 // 26 lines less the 35 words of a row
.constant FIELD.LINES     404
// While it works, the screen shows the memory from PICTURE on, in rows of 18 words and 6 lines: some zeros, the sum, more
// zeros and the term.

.constant PICTURE         SUM - 216
.constant PICTURE.LINES   348                 // 116 rows, 3 lines each in a field
.constant ROW.LINES       3
.constant ROW.WORDS       18
.constant LOW.RESOLUTION  100000B
.constant POINT           10
.constant BLANK           11

.constant BIT.0           100000B
.constant LOW.BYTE        377B
.constant ONE.HIGH        400B
.constant BIAS            40000B              // makes a cell of the sum positive
.constant MINUS.BIAS      177700B             // minus the high byte of BIAS

// Twelve characters of 8 x 8 dots, 0 to 9, the point and the blank: two lines in each word, four words each.

.constant UPPER0          036146B
.constant LOWER0          063146B
.constant UPPER1          063146B
.constant LOWER1          036000B
.constant UPPER2          014070B
.constant LOWER2          014030B
.constant UPPER3          014030B
.constant LOWER3          036000B
.constant UPPER4          036146B
.constant LOWER4          003014B
.constant UPPER5          014060B
.constant LOWER5          077000B
.constant UPPER6          036146B
.constant LOWER6          003034B
.constant UPPER7          003146B
.constant LOWER7          036000B
.constant UPPER8          006034B
.constant LOWER8          036154B
.constant UPPER9          077014B
.constant LOWER9          006000B
.constant UPPER10         077140B
.constant LOWER10         076006B
.constant UPPER11         003146B
.constant LOWER11         036000B
.constant UPPER12         036146B
.constant LOWER12         060174B
.constant UPPER13         063146B
.constant LOWER13         036000B
.constant UPPER14         077006B
.constant LOWER14         003014B
.constant UPPER15         014030B
.constant LOWER15         014000B
.constant UPPER16         036146B
.constant LOWER16         063074B
.constant UPPER17         063146B
.constant LOWER17         036000B
.constant UPPER18         036146B
.constant LOWER18         063076B
.constant UPPER19         003146B
.constant LOWER19         036000B
.constant UPPER20         000000B
.constant LOWER20         000000B
.constant UPPER21         000070B
.constant LOWER21         034000B
.constant UPPER22         000000B
.constant LOWER22         000000B
.constant UPPER23         000000B
.constant LOWER23         000000B

.register ENTRY           0         // of TABLE: the remainder or the carry in its high byte, the result in its low byte
.register POINTER         1
.register CARRIED         2
.register SWAPPED         3
.register REMAINDER       4
.register DIVISOR         5
.repeat 2
.register BYTE#           6 + #
.register QUOTIENT#       10B + #
.end
.register INDEX           12B
.register LIMIT           13B
.register REST            14B
.register QUOTIENT        15B
.register EXCESS          16B
.register START           17B       // the first cell of the term that is not 0, in TERM
.register DISPLAYED       20B       // the last word that the display took
.register TICKS.LOW       21B
.register TICKS.HIGH      22B
.register SIGN            23B       // 0 when the next term is to be added
.register PLACE           24B       // on the screen
.register LEFT            25B
.register RIGHT           26B
.register LINES           34B       // the lines that are left of a field
.register ODD.START       30B       // the word before the first one of a field
.register EVEN.START      31B
.register NARROW          32B       // not 0 while the screen shows the sum and the term
.register REPEATS         33B       // the lines of a field that are left of a row
.register HEIGHT          35B       // the lines of a field, and 1
.register REFRESHED       37B       // RSELECT = 37B with MAR<- is a refresh (2.3)

.register FACTOR          41B
.register SQUARES         42B       // times that a term is divided by FACTOR to get the next one
.register TIMES           43B
.register HALF.STEP       44B
.register PAIRS.LEFT      45B       // 0 until the decimals
.register COLUMNS.LEFT    46B
.register DROP            47B
.register PAIR.ADDRESS    50B
.register TENS            51B
.register HUNDREDTHS      52B
.register LOOPS           53B


.task EMULATOR
          L<- 0
          TICKS.LOW<- L
          TICKS.HIGH<- L
          PAIRS.LEFT<- M
          SIGN<- L
          L<- PICTURE - 1
          NARROW<- L
          ODD.START<- L
          EVEN.START<- L
          L<- PICTURE.LINES + 1
          HEIGHT<- L
          L<- WORK
          INDEX<- L, TASK
          NOP

CLEAR:    MAR<- INDEX
          T<- 2
          MD<- 0
          MD<- 0
          L<- INDEX + T
          INDEX<- L
          T<- WORK.END
          L<- M - T
          SH=0, TASK
          NOP, :CLEAR|CLEARED
CLEARED:  NOP


// 16 arctan(1/5): the term starts as 2^15 * 16 * 5 = 40 * 65536.

          MAR<- TERM
          L<- 25
          MD<- 0
          MD<- 40
          FACTOR<- M
          L<- 1
          SQUARES<- M, :SERIES

// 4 arctan(1/239): the term starts as 2^15 * 4 * 239 = 478 * 65536.

SECOND:   MAR<- TERM
          L<- 239
          MD<- 1
          MD<- 222
          FACTOR<- M
          L<- 2
          SQUARES<- M
          L<- 1
          SIGN<- L, :SERIES

// A division by FACTOR, at most 256, is one look at TABLE for each byte: TABLE + remainder * 256 + byte has the new
// remainder in its high byte and the quotient in its low byte.

SERIES:   L<- FACTOR
          LIMIT<- L LCY 8
          L<- TABLE
          INDEX<- L
          ENTRY<- L, TASK
          NOP
DIVIDED:  MAR<- INDEX
          T<- ONE.HIGH
          MD<- ENTRY
          L<- ENTRY + T
          ENTRY<- L
          T<- LIMIT
          L<- M - T
          L<- INDEX + 1, ALUCY, TASK
          INDEX<- L, :DIVIDED|NEXTQUOTIENT
NEXTQUOTIENT: T<- LIMIT
          L<- ENTRY - T
          L<- M + 1
          ENTRY<- L
          T<- ONE.HIGH
          L<- M - T
          SH=0, TASK
          NOP, :MOREENTRIES|TABULATED
MOREENTRIES: NOP, :DIVIDED

TABULATED: L<- TERM
          START<- L
          L<- BIT.0
          DIVISOR<- L
          HALF.STEP<- M


// The next term: divide by the square of x.

NEXTTERM: L<- SQUARES
          TIMES<- M
SCALETERM: L<- START
          POINTER<- L
          L<- 0
          ENTRY<- L, TASK
          NOP

SCALE:    MAR<- POINTER
          T<- LOW.BYTE
          L<- ENTRY AND NOT T
          CARRIED<- L
          T<- MD
          L<- MD
          BYTE1<- L
          MAR<- CARRIED + T
          T<- LOW.BYTE
          NOP
          NOP
          L<- MD
          BYTE0<- L
          L<- BYTE0 AND NOT T
          T<- BYTE1
          MAR<- M + T
          T<- LOW.BYTE
          L<- BYTE0 AND T
          BYTE0<- L
          L<- MD
          ENTRY<- L
          L<- ENTRY AND T
          MAR<- POINTER
          T<- 2
          MD<- BYTE0
          MD<- M
          L<- POINTER + T
          POINTER<- L
          T<- TERM.END
          L<- M - T
          SH=0, TASK
          NOP, :SCALE|SCALED

SCALED:   T<- PAIRS.LEFT, BUS=0
          NOP, :DECIMALS|SUMMING

SUMMING:  MAR<- START
          NOP
          NOP
          T<- MD
          L<- MD OR T
          T<- 2, SH=0
          L<- START + T, :KEEP|PASSEMPTY
PASSEMPTY: START<- L
          T<- TERM.END
          L<- M - T
          SH=0
          NOP, :NOTENDED|ENDED
NOTENDED: NOP
KEEP:     L<- TIMES - 1
          TIMES<- M
          SH=0, TASK
          NOP, :SCALEAGAIN|RECIPROCATE
SCALEAGAIN: NOP, :SCALETERM


// The term is divided by an odd number n = 1, 3, 5... as n * 2^s, which is DIVISOR, from 100000B on: the term has been
// multiplied by 2^s. A digit of the quotient, a byte, comes from the high byte h of the remainder: RECIPROCALS + 2 h has
// the remainder and the quotient of h * 65536 by DIVISOR. With what is left of the remainder and the next byte of the
// term the quotient is at most 2 more.

RECIPROCATE: L<- DIVISOR - 1
          SWAPPED<- L LCY 8
          T<- LOW.BYTE
          T<- SWAPPED . T
          L<- T<- RECIPROCALS.HALF OR T
          L<- M + T
          LIMIT<- L
          L<- DIVISOR
          EXCESS<- L LSH 1
          L<- 0
          REST<- L
          QUOTIENT<- L
          L<- RECIPROCALS
          INDEX<- L, TASK
          NOP

RECIPROCAL: MAR<- INDEX
          T<- EXCESS
          MD<- REST
          MD<- QUOTIENT
          L<- REST - T
          REST<- L, ALUCY
          T<- DIVISOR, :ONCE|TWICE
ONCE:     L<- M + T
          REST<- L
          L<- QUOTIENT + 1, :COUNTED
TWICE:    T<- 2
          L<- QUOTIENT + T
COUNTED:  QUOTIENT<- L
          T<- LIMIT
          L<- INDEX - T
          T<- 2, SH=0
          L<- INDEX + T, TASK, :MORERECIPROCALS|RECIPROCATED
MORERECIPROCALS: INDEX<- L, :RECIPROCAL
RECIPROCATED: NOP

          T<- TO.TERM
          L<- START - T
          POINTER<- L
          L<- 0
          REMAINDER<- L, TASK
          NOP

// Adds the quotient to the sum, two bytes each time, or takes it away. The cells of the sum are not carried until the end:
// they are numbers with sign that never get to 10,000.

ADD:      T<- TO.TERM
          MAR<- POINTER + T
          NOP
          NOP
          NOP
          L<- MD
          BYTE0<- L
          L<- MD, TASK
          BYTE1<- L
.repeat 2
          L<- REMAINDER
          SWAPPED<- L LCY 8
          T<- LOW.BYTE
          T<- SWAPPED . T
          L<- T<- RECIPROCALS.HALF OR T
          MAR<- M + T
          T<- LOW.BYTE
          L<- SWAPPED AND NOT T
          T<- BYTE#
          L<- M + T
          T<- MD
          L<- M + T
          REMAINDER<- L, ALUCY
          T<- DIVISOR, :FITS#|CARRIES#
FITS#:    L<- M - T
          T<- MD, ALUCY
          NOP, :NOMORE#|ONEMORE#
NOMORE#:  L<- T, TASK, :DIGIT#
ONEMORE#: REMAINDER<- L
          L<- 0 + T + 1, TASK, :DIGIT#
CARRIES#: L<- M - T
          REMAINDER<- L
          L<- M - T
          T<- MD, ALUCY
          NOP, :ONLYONE#|TWOMORE#
ONLYONE#: L<- 0 + T + 1, TASK, :DIGIT#
TWOMORE#: REMAINDER<- L
          L<- 2 + T, TASK, :DIGIT#
DIGIT#:   QUOTIENT#<- L
.end
          MAR<- POINTER
          T<- SIGN, BUS=0
          T<- QUOTIENT0, :MINUS|PLUS
PLUS:     L<- MD + T
          T<- QUOTIENT1
          BYTE0<- L
          L<- MD + T, :STORE
MINUS:    L<- MD - T
          T<- QUOTIENT1
          BYTE0<- L
          L<- MD - T, :STORE
STORE:    MAR<- POINTER
          T<- 2
          MD<- BYTE0
          MD<- M
          L<- POINTER + T
          POINTER<- L
          T<- SUM.END
          L<- M - T
          SH=0, TASK
          NOP, :ADD|ADDED
ADDED:    NOP

// The next odd number: DIVISOR grows by twice HALF.STEP. When it would not fit in a word, 2^s is half of what it was, and
// the term with it.

          T<- 1
          L<- SIGN XOR T
          SIGN<- L
          T<- HALF.STEP
          L<- DIVISOR + T
          DIVISOR<- L, ALUCY
          L<- M + T, TASK, :WIDER|HALVE
WIDER:    DIVISOR<- L, :NEXTTERM
HALVE:    NOP
          L<- HALF.STEP
          LIMIT<- L RSH 1
          L<- LIMIT
          HALF.STEP<- M
          T<- BIT.0
          L<- LIMIT + T
          DIVISOR<- L
          L<- START
          POINTER<- L
          L<- 0
          CARRIED<- L, TASK
          NOP
HALF:     MAR<- POINTER
          T<- CARRIED
          NOP
          NOP
          L<- MD + T
          BYTE0<- L RSH 1
          T<- 1
          L<- M AND T
          CARRIED<- L LCY 8
          MAR<- POINTER
          L<- POINTER + 1
          MD<- BYTE0
          POINTER<- L
          T<- TERM.END
          L<- M - T
          SH=0, TASK
          NOP, :HALF|HALVED
HALVED:   NOP, :NEXTTERM


ENDED:    T<- 25
          L<- FACTOR - T
          SH=0
          NOP, :CARRY|TOSECOND
TOSECOND: NOP, :SECOND

// The carries of the sum, from its last byte on. The bytes go to TERM in that order, so that a division that starts at the
// first byte becomes a multiplication that starts at the last one.

CARRY:    L<- SUM.LAST
          POINTER<- L
          L<- FRACTION
          START<- L
          INDEX<- L
          L<- 0
          CARRIED<- L, TASK
          NOP
CARRYBYTE: MAR<- POINTER
          T<- CARRIED
          NOP
          NOP
          L<- MD + T
          T<- BIAS
          L<- M + T
          BYTE0<- L
          SWAPPED<- L LCY 8
          T<- LOW.BYTE
          T<- SWAPPED . T
          L<- MINUS.BIAS + T
          CARRIED<- L
          T<- LOW.BYTE
          L<- BYTE0 AND T
          MAR<- INDEX
          T<- SUM
          MD<- M
          L<- INDEX + 1
          INDEX<- L
          L<- POINTER - T
          SH=0
          L<- POINTER - 1, TASK, :MORECARRY|CARRIEDALL
MORECARRY: POINTER<- L, :CARRYBYTE
CARRIEDALL: NOP

          MAR<- SUMMED
          NOP
          MD<- 177777B


// The decimals: each multiplication of the fraction by 100 carries two of them out. TABLE + carry * 256 + byte has now
// 100 * byte + carry, which is the new carry and the new byte.

          L<- 0
          INDEX<- L
          CARRIED<- L
          ENTRY<- L, TASK
          NOP
PRODUCT:  MAR<- INDEX
          T<- 100
          MD<- ENTRY
          L<- ENTRY + T
          ENTRY<- L
          L<- INDEX + 1
          INDEX<- L
          T<- LOW.BYTE
          L<- M AND T
          SH=0, TASK
          NOP, :PRODUCT|NEXTCARRY
NEXTCARRY: L<- CARRIED + 1
          CARRIED<- L
          ENTRY<- L
          T<- 100
          L<- M - T
          SH=0
          NOP, :MOREPRODUCTS|BLANKSCREEN
MOREPRODUCTS: NOP, :PRODUCT

BLANKSCREEN: L<- SCREEN
          INDEX<- L, TASK
          NOP
WHITE:    MAR<- INDEX
          T<- 2
          MD<- 0
          MD<- 0
          L<- INDEX + T
          INDEX<- L
          T<- SCREEN.END
          L<- M - T
          SH=0, TASK
          NOP, :WHITE|WHITENED
WHITENED: L<- FONT
          INDEX<- L, TASK
          NOP
.repeat 24
          MAR<- INDEX
          T<- 2
          MD<- UPPER#
          MD<- LOWER#
          L<- INDEX + T, TASK
          INDEX<- L
.end
          L<- FIELD.LINES + 1
          HEIGHT<- L
          L<- 0
          NARROW<- L
          L<- BEFORE.ODD
          ODD.START<- L
          L<- BEFORE.EVEN
          EVEN.START<- L, TASK
          NOP
          L<- PAIRS
          PAIR.ADDRESS<- M
          L<- 3
          DROP<- M
          L<- COUNT.PAIRS
          PAIRS.LEFT<- M
          L<- ROW.PAIRS + 1
          COLUMNS.LEFT<- M
          L<- FIRST.PLACE
          PLACE<- L
          L<- 3
          LEFT<- L
          L<- POINT
          RIGHT<- L, TASK
          NOP, :DRAW
NEXTPAIR: NOP, :SCALETERM

DECIMALS: L<- ENTRY
          SWAPPED<- L LCY 8
          T<- LOW.BYTE
          L<- SWAPPED AND T
          RIGHT<- L
          MAR<- PAIR.ADDRESS
          NOP
          MD<- RIGHT
          L<- PAIR.ADDRESS + 1
          PAIR.ADDRESS<- M
          L<- 0
          LEFT<- L, TASK
          NOP
TEN:      T<- 10
          L<- RIGHT - T
          T<- LEFT, ALUCY
          NOP, :UNITS|ANOTHERTEN
ANOTHERTEN: RIGHT<- L
          L<- 0 + T + 1, TASK
          LEFT<- L, :TEN
UNITS:    L<- PAIRS.LEFT - 1
          PAIRS.LEFT<- M
          SH=0
          NOP, :DRAW|ODDDECIMAL
ODDDECIMAL: L<- BLANK
          RIGHT<- L, :DRAW

// Two characters in a word, each dot two lines high. A word of FONT has two lines of a character.

DRAW:     L<- RIGHT
.repeat 2
          RIGHT<- L LSH 1
          L<- RIGHT
.end
          T<- FONT
          L<- M + T
          RIGHT<- L
          L<- LEFT
.repeat 2
          LEFT<- L LSH 1
          L<- LEFT
.end
          L<- M + T
          LEFT<- L
          L<- PLACE
          INDEX<- L
          L<- 4
          LOOPS<- M, TASK
          NOP
TWOLINES: MAR<- LEFT
          NOP
          NOP
          NOP
          L<- MD
          BYTE0<- L
          MAR<- RIGHT
          NOP
          NOP
          NOP
          L<- MD
          BYTE1<- L
          SWAPPED<- L LCY 8
          T<- LOW.BYTE
          L<- BYTE0 AND NOT T
          CARRIED<- L
          T<- SWAPPED . T
          L<- CARRIED OR T
          REST<- L
          L<- BYTE0
          SWAPPED<- L LCY 8
          T<- LOW.BYTE
          L<- SWAPPED AND NOT T
          CARRIED<- L
          T<- BYTE1 . T
          L<- CARRIED OR T
          QUOTIENT<- L, TASK
          NOP
.repeat 2
          MAR<- INDEX
          T<- LINE.WORDS
          MD<- REST
          L<- INDEX + T
          INDEX<- L
.end
.repeat 2
          MAR<- INDEX
          T<- LINE.WORDS
          MD<- QUOTIENT
          L<- INDEX + T
          INDEX<- L
.end
          L<- LEFT + 1
          LEFT<- L
          L<- RIGHT + 1
          RIGHT<- L
          L<- LOOPS - 1
          LOOPS<- M
          SH=0, TASK
          NOP, :TWOLINES|DRAWN
DRAWN:    L<- COLUMNS.LEFT - 1
          COLUMNS.LEFT<- M
          SH=0
          L<- PLACE + 1, :SAMEROW|NEWROW
NEWROW:   L<- ROW.PAIRS
          COLUMNS.LEFT<- M
          T<- NEXT.ROW
          L<- PLACE + T + 1, :SAMEROW
SAMEROW:  PLACE<- L

// Each pair of decimals needs 6.6 bits less of the fraction: three pairs, two bytes less.

          L<- DROP - 1
          DROP<- M
          SH=0
          T<- 2, :KEEPLENGTH|SHORTEN
SHORTEN:  L<- START + T
          START<- L
          L<- 3
          DROP<- M
KEEPLENGTH: L<- PAIRS.LEFT
          SH=0, TASK
          NOP, :NEXTPAIR|FINISH

FINISH:   NOP
          MAR<- TICKS
          NOP
          MD<- TICKS.HIGH
          MD<- TICKS.LOW
          NOP
          MAR<- FINISHED
          NOP
          MD<- 177777B
          NOP
REST.HERE: TASK
          NOP, :REST.HERE
// The memory refresh task, every 38.08 microseconds, counts the time. Memory chips of 16K bits forget in 2 milliseconds,
// 52 ticks, a row out of 128 that is not refreshed: three rows a tick are enough. The manual does not say which 7 bits of
// the address are the row, so 376B, 400B - 2, counts at once down in bits 8-14 and up in bits 1-7, the two halves of a
// chip's address. The borrow from bits 8-14 makes a row of bits 1-7 come twice, where the carry of 402B would skip one:
// in both halves a row comes back within 43 ticks.

.task MRT
TICK:     T<- 376B, BLOCK
          MAR<- L<- REFRESHED + T
          REFRESHED<- L
          L<- TICKS.LOW + 1
          TICKS.LOW<- L, ALUCY
          NOP, :SAMEHIGH|NEXTHIGH
NEXTHIGH: L<- TICKS.HIGH + 1
          TICKS.HIGH<- L
SAMEHIGH: MAR<- L<- REFRESHED + T
          REFRESHED<- L
          MAR<- L<- REFRESHED + T
          REFRESHED<- L
          NOP
          NOP
          TASK
          NOP, :TICK


// The screen has 808 lines of 38 words, those of one field and of the other taking turns. While the program sums it shows
// 18 words in each line, of dots twice as wide.

// The display word task gives a line in double words, as fast as the memory does. The copy that runs is the count.

.task DWT
          NOP, :LINE0
.repeat 18
LINE#:    MAR<- L<- DISPLAYED + 1
          DISPLAYED<- L
          L<- DISPLAYED + 1
          DISPLAYED<- L
          DDR<- MD, TASK
          DDR<- MD
.end
          MAR<- L<- DISPLAYED + 1
          DISPLAYED<- L
          L<- DISPLAYED + 1
          DISPLAYED<- L, BLOCK
          DDR<- MD
          T<- NARROW, BUS=0, TASK
          DDR<- MD, :ROW0|LINE0

.repeat 8
ROW#:     MAR<- L<- DISPLAYED + 1
          DISPLAYED<- L
          L<- DISPLAYED + 1
          DISPLAYED<- L
          DDR<- MD, TASK
          DDR<- MD
.end
          MAR<- L<- DISPLAYED + 1
          DISPLAYED<- L
          L<- DISPLAYED + 1
          DISPLAYED<- L, BLOCK
          DDR<- MD
          T<- NARROW, BUS=0, TASK
          DDR<- MD, :ROW0|LINE0

// The display horizontal task runs at the start of a field and after each line: it skips the line of the other field, or
// repeats a row. LINE.WORDS and LOW.RESOLUTION set the mode too, with their high bits: black on white. After the last line
// it blocks, or the word task would wake once more before the vertical retrace (4.2), and lose its place in the line.

.task DHT
NEXTLINE: T<- NARROW, BUS=0
          L<- LINES - 1, :ROWLINE|WIDELINE
WIDELINE: LINES<- L, SH=0
          T<- SETMODE<- LINE.WORDS, :MORE|LAST
MORE:     L<- DISPLAYED + T, TASK
          DISPLAYED<- L, :NEXTLINE
LAST:     BLOCK
          TASK
          NOP, :NEXTLINE
ROWLINE:  LINES<- L, SH=0
          SETMODE<- LOW.RESOLUTION, :MOREROWS|LASTROW
LASTROW:  BLOCK, :NEVER1|ASLEEPROW
NEVER1:   NOP
ASLEEPROW: TASK
          NOP, :NEXTLINE
MOREROWS: L<- REPEATS - 1, :NEVER2|REPEAT
NEVER2:   NOP
REPEAT:   REPEATS<- L, SH=0
          T<- ROW.WORDS, :SAMEROWLINE|NEXTROWLINE
SAMEROWLINE: L<- DISPLAYED - T, TASK
          DISPLAYED<- L, :NEXTLINE
NEXTROWLINE: L<- ROW.LINES, TASK
          REPEATS<- L, :NEXTLINE

.task DVT
FIELD:    L<- 1
          REPEATS<- L
          L<- HEIGHT
          LINES<- L, EVENFIELD
          NOP, :ODD|EVEN
ODD:      L<- ODD.START, TASK, :TOP
EVEN:     L<- EVEN.START, TASK, :TOP
TOP:      DISPLAYED<- L, :FIELD

// A cursor with no dots, once in each field.

.task CURT
CURSOR:   CSR<- 0
          XPREG<- 0
          BLOCK
          TASK
          NOP, :CURSOR


// The disk sector task stops the disk word task, with WDINHIB and XFEROFF. With no pack in the drive it would wake again
// at once after its BLOCK, as the drive is not ready, but for CLRSTAT, which clears that for a while.

.task KSEC
SECTOR:   KCOMM<- 60000B
          CLRSTAT
          BLOCK
          TASK
          NOP, :SECTOR


// The tasks of the devices that the program does not use.

.task 1
QUIET:    BLOCK
ASLEEP:   TASK
          NOP, :QUIET
.task 2
          BLOCK, :ASLEEP
.task 3
          BLOCK, :ASLEEP
.task 5
          BLOCK, :ASLEEP
.task 6
          BLOCK, :ASLEEP
.task ETHER
          BLOCK, :ASLEEP
.task PART
          BLOCK, :ASLEEP
.task KWD
          BLOCK, :ASLEEP
.task 17B
          BLOCK, :ASLEEP
