external
	[
	Check; EndTests
	PrepareRules; StartGame; Play; IsGameOver; WinnerOf; PositionAfter; IsFree
	]

get "game.d"

let Main() be
[
PrepareRules()
TestNewGame()
TestPlayersTakeTurns()
TestRowWins()
TestDiagonalWins()
TestFullBoardIsDraw()
TestMirroredGames()
EndTests()
]

and PlayAll(game, squares) be
[
StartGame(game)
for move = 1 to squares!0 do Play(game, squares!move)
]

and TestNewGame() be
[
let game = vec lGAME
StartGame(game)
Check(IsFree(game, 4) & not IsGameOver(game), "a new game is open and its squares are free")
]

and TestPlayersTakeTurns() be
[
let game = vec lGAME
PlayAll(game, table [ 2; 4; 0 ])
Check(not IsFree(game, 4) & not IsFree(game, 0) & IsFree(game, 1), "a played square is taken")
Check(PositionAfter(game, 1, 0) eq 81 & PositionAfter(game, 2, 0) eq 83, "the first player plays X and the second O")
]

and TestRowWins() be
[
let game = vec lGAME
PlayAll(game, table [ 5; 0; 3; 1; 4; 2 ])
Check(IsGameOver(game) & WinnerOf(game) eq 1, "three in a row win for X")
]

and TestDiagonalWins() be
[
let game = vec lGAME
PlayAll(game, table [ 6; 0; 2; 1; 4; 8; 6 ])
Check(IsGameOver(game) & WinnerOf(game) eq 2, "a diagonal wins for O")
]

and TestFullBoardIsDraw() be
[
let game = vec lGAME
PlayAll(game, table [ 8; 0; 1; 2; 4; 3; 5; 7; 6 ])
Check(not IsGameOver(game), "eight squares are no end")
Play(game, 8)
Check(IsGameOver(game) & WinnerOf(game) eq 0, "a full board with no line is a draw")
]

and TestMirroredGames() be
[
let corner = vec lGAME
let other = vec lGAME
PlayAll(corner, table [ 2; 0; 1 ])
PlayAll(other, table [ 2; 8; 5 ])
let shared = false
for image = 0 to 7 do if PositionAfter(other, 2, image) eq PositionAfter(corner, 2, 0) then shared = true
Check(shared, "a turned or mirrored game has the same position among its eight images")
]
