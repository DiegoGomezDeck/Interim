external
	[
	Check; EndTests
	PrepareRules; StartGame; Play
	PrepareScreen; ShowGame; ClearGraph; ShowColumn; CloseScreen; boardBits; graphBits; titleLine
	FixedLeft; Wns; dsp
	]

get "game.d"

manifest [ BoardWords = 32; BoardMargin = 96; GraphWords = 32; WhiteOnBlack = #40000 ]

let Main() be
[
PrepareRules()
PrepareScreen()
TestNewLine()
TestEmptyBoard()
TestMarks()
TestNextGame()
TestMapUnderMarks()
TestColumn()
TestLastColumn()
TestClearGraph()
CloseScreen()
Wns(dsp, FixedLeft())
EndTests()
]

and InkAt(bits, words, x, y) = (bits!(y*words+x rshift 4) & (#100000 rshift (x & 15))) ne 0

and BoardInk(x, y) = InkAt(boardBits, BoardWords, BoardMargin+x, y)

and GraphInk(x, y) = InkAt(graphBits, GraphWords, x, y)

and ShowMoves(squares) be
[
let game = vec lGAME
StartGame(game)
for move = 1 to squares!0 do Play(game, squares!move)
ShowGame(game)
]

and TestNewLine() be Check(((@titleLine)!1 & WhiteOnBlack) ne 0, "a line with no text yet is black")

and TestEmptyBoard() be
[
ShowMoves(table [ 0 ])
Check(BoardInk(104, 10) & BoardInk(10, 104) & not BoardInk(48, 48), "an empty board has its lines and no marks")
]

and TestMarks() be
[
ShowMoves(table [ 2; 0; 5 ])
Check(BoardInk(48, 48) & BoardInk(15, 15) & not BoardInk(48, 12), "X is a cross in its square")
Check(BoardInk(272, 124) & not BoardInk(272, 160), "O is a ring in its square")
]

and TestNextGame() be
[
ShowMoves(table [ 2; 0; 5 ])
ShowMoves(table [ 1; 5 ])
Check(not BoardInk(48, 48) & BoardInk(272, 160), "the next game replaces the marks")
]

and TestMapUnderMarks() be
[
ShowMoves(table [ 0 ])
let map = BoardSum()
ShowMoves(table [ 9; 0; 1; 2; 4; 3; 5; 7; 6; 8 ])
ShowMoves(table [ 0 ])
Check(BoardSum() eq map, "the marks leave the map as it was")
]

and BoardSum() = valof
[
let sum = 0
for index = 0 to BoardWords*320-1 do sum = sum*3+boardBits!index
resultis sum
]

and TestColumn() be
[
ClearGraph()
ShowColumn(3, 16, 8, 8)
Check(GraphInk(24, 159) & GraphInk(25, 159) & GraphInk(30, 80) & GraphInk(31, 81), "the draws are solid from the bottom")
Check(GraphInk(24, 60) ne GraphInk(25, 60), "the games that X wins are gray above them")
Check(not GraphInk(32, 159) & not GraphInk(23, 159), "a column has its own place")
]

and TestLastColumn() be
[
ShowColumn(63, 32, 0, 0)
Check(GraphInk(511, 0) & GraphInk(504, 159), "the last column ends at the right edge")
]

and TestClearGraph() be
[
ClearGraph()
Check(not GraphInk(24, 159) & not GraphInk(511, 0), "a clear graph is black")
]
