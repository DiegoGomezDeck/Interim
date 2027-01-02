external
	[
	PrepareScreen; CloseScreen; ShowGame; ClearGraph; ShowColumn; boardBits; graphBits
	titleLine; countsLine; legendLine; messageLine; Say; StartLine
	FillRectangle; InvertPicture; DrawMap
	GetFixed; Zero; SetBlock; CreateDisplayStream; ResetLine; SetBitPos; CharWidth; Puts; sysFont
	]

get "game.d"

manifest
	[
	adrDisplayList = #420
	WhiteOnBlack = #40000
	IndentUnit = #400
	WidthMask = #377
	ScreenWords = 38
	ScreenDots = 606
	TextBlockWords = 620
	StopAtRightEdge = 4
	TitleLetters = 4
	TitleWords = 12
	TitleHeight = 56
	BoardWords = 32
	BoardMargin = 96
	BoardWidth = 320
	BoardHeight = 320
	MarkWords = 6
	MarkDots = 96
	SquarePitch = 112
	GraphWords = 32
	GraphHeight = 160
	ColumnDots = 8
	DotsPerGame = 5
	]

structure DCB:
	[
	next word
	shape word
	bits word
	halfHeight word
	]
manifest lDCB = size DCB/16

structure DS:
	[
	firstDCB word
	lastDCB word
	]

structure STRING: [ length byte; char^1,255 byte ]

static
	[
	savedDisplayList
	lastDCB
	boardBits
	graphBits
	pictures
	shown
	titleLine
	countsLine
	legendLine
	messageLine
	]

let PrepareScreen() be
[
boardBits = NewBits(BoardWords*BoardHeight)
graphBits = NewBits(GraphWords*GraphHeight)
shown = GetFixed(Squares)
Zero(shown, Squares)
DrawMap(boardBits, BoardWords)
DrawLines()
DrawPictures()
savedDisplayList = @adrDisplayList
lastDCB = NewBits(lDCB)
let chain = lastDCB
AddGap(24)
AddBand(TitleBits(), TitleWords, TitleHeight)
AddGap(18)
titleLine = AddText()
AddGap(24)
AddBand(boardBits, BoardWords, BoardHeight)
AddGap(24)
countsLine = AddText()
AddGap(14)
AddRule()
AddBand(graphBits, GraphWords, GraphHeight)
AddRule()
AddGap(8)
legendLine = AddText()
AddGap(22)
messageLine = AddText()
AddGap(60)
@adrDisplayList = chain>>DCB.next
]

and CloseScreen() be @adrDisplayList = savedDisplayList

and Even(address) = (address+1) & -2

and NewBits(words) = valof
[
let bits = Even(GetFixed(words+1))
Zero(bits, words)
resultis bits
]

and AddBand(bits, words, height) be
[
let dcb = NewBits(lDCB)
dcb>>DCB.shape = WhiteOnBlack+((ScreenWords-words)/2)*IndentUnit+words
dcb>>DCB.bits = bits
dcb>>DCB.halfHeight = height/2
Append(dcb, dcb)
]

and AddGap(height) be
[
let dcb = NewBits(lDCB)
dcb>>DCB.shape = WhiteOnBlack
dcb>>DCB.halfHeight = height/2
Append(dcb, dcb)
]

and AddRule() be
[
let bits = NewBits(2*GraphWords)
SetBlock(bits, -1, 2*GraphWords)
AddBand(bits, GraphWords, 2)
]

and AddText() = valof
[
let stream = CreateDisplayStream(1, GetFixed(TextBlockWords), TextBlockWords, sysFont, ScreenWords, StopAtRightEdge)
Append(stream>>DS.firstDCB, stream>>DS.lastDCB)
StartLine(stream, 0)
resultis stream
]

and Append(first, last) be
[
lastDCB>>DCB.next = first
lastDCB = last
last>>DCB.next = 0
]

and Say(line, text) be
[
StartLine(line, (ScreenDots-DotsOf(line, text))/2)
for index = 1 to text>>STRING.length do Puts(line, text>>STRING.char^index)
]

and StartLine(line, left) be
[
ResetLine(line)
let dcb = line>>DS.firstDCB
dcb>>DCB.shape = dcb>>DCB.shape % WhiteOnBlack
SetBitPos(line, left)
]

and DotsOf(line, text) = valof
[
let dots = 0
for index = 1 to text>>STRING.length do dots = dots+CharWidth(line, text>>STRING.char^index)
resultis dots
]

and TitleBits() = valof
[
let rows = table
	[
	#21; #16; #36; #36
	#21; #21; #21; #21
	#21; #21; #21; #21
	#25; #21; #36; #36
	#25; #21; #20; #24
	#25; #21; #20; #22
	#12; #16; #20; #21
	]
let bits = NewBits(TitleWords*TitleHeight)
for row = 0 to 6 do
	for letter = 0 to TitleLetters-1 do
		for dot = 0 to 4 do
			if (rows!(row*TitleLetters+letter) & (#20 rshift dot)) ne 0 then
				FillRectangle(bits, TitleWords, letter*48+dot*8, row*8, 7, 7, White())
resultis bits
]

and White() = table [ -1; -1; -1; -1 ]

and Black() = table [ 0; 0; 0; 0 ]

and Gray() = table [ #125252; #052525; #125252; #052525 ]

and DarkGray() = table [ #104210; 0; #021042; 0 ]

and DrawLines() be
	for line = 0 to 1 do
		[
		let place = line*SquarePitch+102
		FillRectangle(boardBits, BoardWords, BoardMargin+place, 0, 4, BoardHeight, White())
		FillRectangle(boardBits, BoardWords, BoardMargin, place, BoardWidth, 4, White())
		]

and DrawPictures() be
[
pictures = NewBits(2*MarkWords*MarkDots)
for down = 0 to MarkDots/2-1 do
	for right = 0 to down do
		[
		let apart = down-right
		if apart le 6 & down le 38 then DrawEightTimes(1, down, right)
		let distance = down*down+right*right
		if distance ge 900 & distance le 1764 then DrawEightTimes(2, down, right)
		]
]

and DrawEightTimes(mark, down, right) be
[
DrawFourTimes(mark, down, right)
DrawFourTimes(mark, right, down)
]

and DrawFourTimes(mark, down, right) be
[
DrawTwice(mark, MarkDots/2+down, right)
DrawTwice(mark, MarkDots/2-1-down, right)
]

and DrawTwice(mark, y, right) be
[
DrawDot(PictureOf(mark)+y*MarkWords, MarkDots/2+right)
DrawDot(PictureOf(mark)+y*MarkWords, MarkDots/2-1-right)
]

and DrawDot(line, x) be line!(x rshift 4) = line!(x rshift 4) % (#100000 rshift (x & 15))

and PictureOf(mark) = pictures+(mark-1)*MarkWords*MarkDots

and ShowGame(game) be
	for square = 0 to Squares-1 do
		[
		let mark = MarkAt(game, 1 lshift square)
		if mark ne shown!square then
			[
			InvertMark(square, shown!square)
			InvertMark(square, mark)
			shown!square = mark
			]
		]

and InvertMark(square, mark) be
	if mark ne 0 then InvertPicture(boardBits, BoardWords, BoardMargin+(square rem 3)*SquarePitch, (square/3)*SquarePitch, MarkDots, MarkDots, PictureOf(mark), MarkWords)

and MarkAt(game, squareBit) = (game>>GAME.taken^1 & squareBit) ne 0 ? 1, (game>>GAME.taken^2 & squareBit) ne 0 ? 2, 0

and ClearGraph() be Zero(graphBits, GraphWords*GraphHeight)

and ShowColumn(column, draws, xWins, oWins) be
[
let bottom = GraphHeight
bottom = StackBar(column, bottom, draws, White())
bottom = StackBar(column, bottom, xWins, Gray())
StackBar(column, bottom, oWins, DarkGray())
]

and StackBar(column, bottom, games, gray) = valof
[
let height = games*DotsPerGame
if height ne 0 then FillRectangle(graphBits, GraphWords, column*ColumnDots, bottom-height, ColumnDots, height, gray)
resultis bottom-height
]
