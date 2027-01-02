external
	[
	PrepareRules; StartGame; Play; IsGameOver; WinnerOf; PositionAfter; IsFree; MarksOf
	GetFixed; Zero
	]

get "game.d"

manifest Patterns = 512

static [ marks; completes ]

let PrepareRules() be
[
marks = GetFixed(2*Squares*Images)
for player = 1 to 2 do
	for square = 0 to Squares-1 do
		for image = 0 to Images-1 do
			MarksOf(player)!(square*Images+image) = player*PowerOfThree(SquareInImage(square, image))
completes = GetFixed(Patterns)
for pattern = 0 to Patterns-1 do completes!pattern = HasLine(pattern)
]

and MarksOf(player) = marks+(player-1)*Squares*Images

and PowerOfThree(exponent) = exponent eq 0 ? 1, 3*PowerOfThree(exponent-1)

and SquareInImage(square, image) = valof
[
let row = square/3
let column = square rem 3
if (image & 4) ne 0 then
	[
	let line = row
	row = column
	column = line
	]
if (image & 2) ne 0 then row = 2-row
if (image & 1) ne 0 then column = 2-column
resultis 3*row+column
]

and HasLine(pattern) = valof
[
let lines = table [ #7; #70; #700; #111; #222; #444; #421; #124 ]
for line = 0 to 7 do
	if (pattern & lines!line) eq lines!line then resultis true
resultis false
]

and StartGame(game) be Zero(game, lGAME)

and Play(game, square) be
[
let moves = game>>GAME.moves
let player = (moves & 1)+1
let before = lv game>>GAME.positions^(moves*Images)
let after = before+Images
let mark = MarksOf(player)+square*Images
for image = 0 to Images-1 do after!image = before!image+mark!image
let taken = game>>GAME.taken^player % (1 lshift square)
game>>GAME.taken^player = taken
game>>GAME.squares^moves = square
game>>GAME.moves = moves+1
if completes!taken then game>>GAME.winner = player
]

and IsFree(game, square) =
	((game>>GAME.taken^1 % game>>GAME.taken^2) & (1 lshift square)) eq 0

and IsGameOver(game) = game>>GAME.winner ne 0 % game>>GAME.moves eq Squares

and WinnerOf(game) = game>>GAME.winner

and PositionAfter(game, moves, image) = game>>GAME.positions^(moves*Images+image)
