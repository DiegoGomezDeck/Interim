external
	[
	Check; EndTests
	DrawMap; InvertDot; PrepareMissiles; FlyMissiles; EndFlights
	GetFixed; Zero
	]

manifest [ BoardWords = 32; BoardHeight = 320 ]

static [ bits ]

let Main() be
[
bits = GetFixed(BoardWords*BoardHeight)
Zero(bits, BoardWords*BoardHeight)
InvertDot(bits, 17)
Check(bits!1 eq #40000, "a dot is where it is asked")
InvertDot(bits, 17)
Check(bits!1 eq 0, "a dot drawn twice is gone")
DrawMap(bits, BoardWords)
Check(DotsIn(260, 104, 32, 32) gr 20, "Europe is land")
Check(DotsIn(176, 112, 32, 32) eq 0, "the Atlantic is not")
TestFlights()
EndTests()
]

and DotsIn(left, top, width, height) = valof
[
let dots = 0
for y = top to top+height-1 do
	for x = left to left+width-1 do
		if (bits!(y*BoardWords+x rshift 4) & (#100000 rshift (x & 15))) ne 0 then dots = dots+1
resultis dots
]

and SumOfBits() = valof
[
let sum = 0
for index = 0 to BoardWords*BoardHeight-1 do sum = sum*3+bits!index
resultis sum
]

and TestFlights() be
[
PrepareMissiles(bits, BoardWords)
let map = SumOfBits()
FlyMissiles(false)
Check(SumOfBits() eq map, "with no launch the sky is clear")
FlyMissiles(true)
Check(SumOfBits() ne map, "a missile shows from its launch")
for game = 1 to 110 do FlyMissiles(false)
Check(SumOfBits() ne map, "its trail stays for a while")
FlyMissiles(false)
Check(SumOfBits() eq map, "a flight that ends leaves the map as it was")
for game = 1 to 30 do FlyMissiles(true)
EndFlights()
Check(SumOfBits() eq map, "all the flights can end at once")
]
