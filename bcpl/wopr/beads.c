external
	[
	PrepareBeads; ForgetAll; BeadsAfter; Learn; ChooseByLuck; SeedLuck; Luck
	IsGameOver; WinnerOf; PositionAfter
	GetFixed; SetBlock; MarksOf
	]

get "game.d"

manifest
	[
	Positions = 19683
	Newborn = 32
	Proved = 255
	Doubtful = 2
	Refuted = 1
	]

static [ beads; lastLuck = 1 ]

let PrepareBeads() be
[
beads = GetFixed(Positions/2+1)
ForgetAll()
]

and ForgetAll() be SetBlock(beads, Newborn lshift 8+Newborn, Positions/2+1)

and BeadsAfter(game, moves) = BeadsAt(game>>GAME.positions^(moves*Images))

and BeadsAt(position) = (position & 1) eq 0 ? beads!(position rshift 1) rshift 8, beads!(position rshift 1) & #377

and PutBeads(game, moves, count) be
[
let position = lv game>>GAME.positions^(moves*Images)
for image = 0 to Images-1 do
	[
	let pair = beads+(position!image rshift 1)
	@pair = (position!image & 1) eq 0 ? (@pair & #377)+(count lshift 8), (@pair & #177400)+count
	]
]

and Learn(game) be
[
let winner = WinnerOf(game)
for moves = 1 to game>>GAME.moves do
	test winner eq 0 % winner eq PlayerOf(moves)
	ifso Praise(game, moves)
	ifnot Blame(game, moves)
if winner ne 0 then Prove(game, game>>GAME.moves)
]

and PlayerOf(moves) = 2-(moves & 1)

and Praise(game, moves) be
[
let count = BeadsAfter(game, moves)
if count ls Proved then PutBeads(game, moves, count+1)
]

and Blame(game, moves) be
[
let count = BeadsAfter(game, moves)
if count gr Doubtful then PutBeads(game, moves, count-1)
]

and Prove(game, moves) be
[
PutBeads(game, moves, Proved)
if moves eq 1 then return
PutBeads(game, moves-1, Refuted)
if moves gr 2 & HasNoGoodMove(game, moves-2) then Prove(game, moves-2)
]

and HasNoGoodMove(game, moves) = valof
[
let taken = 0
for move = 0 to moves-1 do taken = taken % (1 lshift game>>GAME.squares^move)
let weights = vec Squares
Weigh(weights, taken, moves, game>>GAME.positions^(moves*Images))
for square = 0 to Squares-1 do if weights!square gr Refuted then resultis false
resultis true
]

and Weigh(weights, taken, moves, position) = valof
[
let mark = MarksOf((moves & 1)+1)
let total = 0
for square = 0 to Squares-1 do
	[
	let after = position+mark!0
	let count = (taken & 1) ne 0 ? 0, (after & 1) ne 0 ? beads!(after rshift 1) & #377, beads!(after rshift 1) rshift 8
	weights!square = count
	total = total+count
	taken = taken rshift 1
	mark = mark+Images
	]
resultis total
]

and WeighMoves(weights, game) = Weigh(weights, game>>GAME.taken^1 % game>>GAME.taken^2, game>>GAME.moves, game>>GAME.positions^(game>>GAME.moves*Images))

and ChooseByLuck(game) = valof
[
let weights = vec Squares
let left = Luck(WeighMoves(weights, game))
let square = 0
while left ge weights!square do
	[
	left = left-weights!square
	square = square+1
	]
resultis square
]

and SeedLuck(seed) be lastLuck = seed eq 0 ? 1, seed

and Luck(choices) = valof
[
lastLuck = lastLuck xor (lastLuck lshift 7)
lastLuck = lastLuck xor (lastLuck rshift 9)
lastLuck = lastLuck xor (lastLuck lshift 8)
resultis (lastLuck rshift 1) rem choices
]
