external
	[
	Check; EndTests
	PrepareRules; StartGame; Play; IsGameOver; WinnerOf
	PrepareBeads; ForgetAll; BeadsAfter; Learn; ChooseByLuck; SeedLuck
	]

get "game.d"

let Main() be
[
PrepareRules()
PrepareBeads()
SeedLuck(1961)
TestNewborn()
TestDraw()
TestWin()
TestMirroredWin()
TestLostPosition()
TestSelfPlay()
EndTests()
]

and PlayAll(game, squares) be
[
StartGame(game)
for move = 1 to squares!0 do Play(game, squares!move)
]

and LearnFrom(squares) be
[
let game = vec lGAME
PlayAll(game, squares)
Learn(game)
]

and BeadsOf(squares) = valof
[
let game = vec lGAME
PlayAll(game, squares)
resultis BeadsAfter(game, squares!0)
]

and TestNewborn() be
[
ForgetAll()
Check(BeadsOf(table [ 1; 0 ]) eq 32 & BeadsOf(table [ 2; 4; 8 ]) eq 32, "a newborn has 32 beads for every move")
]

and TestDraw() be
[
ForgetAll()
LearnFrom(table [ 9; 0; 1; 2; 4; 3; 5; 7; 6; 8 ])
Check(BeadsOf(table [ 1; 0 ]) eq 33 & BeadsOf(table [ 2; 0; 1 ]) eq 33, "a draw gives both players a bead")
]

and TestWin() be
[
ForgetAll()
LearnFrom(table [ 5; 0; 3; 1; 4; 2 ])
Check(BeadsOf(table [ 1; 0 ]) eq 33, "a move of the winner gains a bead")
Check(BeadsOf(table [ 2; 0; 3 ]) eq 31, "a move of the loser loses a bead")
Check(BeadsOf(table [ 5; 0; 3; 1; 4; 2 ]) eq 255, "the move that wins fills its box")
Check(BeadsOf(table [ 4; 0; 3; 1; 4 ]) eq 1, "the move that let it win keeps one bead")
for again = 1 to 40 do LearnFrom(table [ 5; 0; 3; 1; 4; 2 ])
Check(BeadsOf(table [ 2; 0; 3 ]) eq 2, "a move that is not proved bad keeps two beads")
]

and TestMirroredWin() be
[
ForgetAll()
LearnFrom(table [ 5; 0; 3; 1; 4; 2 ])
Check(BeadsOf(table [ 4; 8; 5; 7; 4 ]) eq 1, "a turned game is the same lesson")
]

and TestLostPosition() be
[
ForgetAll()
LearnFrom(table [ 7; 0; 1; 6; 3; 8; 2; 4 ])
LearnFrom(table [ 7; 0; 1; 6; 3; 8; 4; 7 ])
LearnFrom(table [ 7; 0; 1; 6; 3; 8; 5; 4 ])
Check(BeadsOf(table [ 4; 0; 1; 6; 3 ]) gr 2, "while an answer is left the mistake is the last move")
LearnFrom(table [ 7; 0; 1; 6; 3; 8; 7; 4 ])
Check(BeadsOf(table [ 5; 0; 1; 6; 3; 8 ]) eq 255, "a move with no good answer fills its box")
Check(BeadsOf(table [ 4; 0; 1; 6; 3 ]) eq 1, "with no good answer the mistake came earlier")
]

and TestSelfPlay() be
[
ForgetAll()
let first = DrawsIn(256)
for round = 1 to 7 do DrawsIn(256)
let last = DrawsIn(256)
Check(first ls 100, "a newborn seldom draws")
Check(last gr 225, "after 2000 games nearly all are draws")
]

and DrawsIn(games) = valof
[
let game = vec lGAME
let draws = 0
for played = 1 to games do
	[
	StartGame(game)
	until IsGameOver(game) do Play(game, ChooseByLuck(game))
	if WinnerOf(game) eq 0 then draws = draws+1
	Learn(game)
	]
resultis draws
]
