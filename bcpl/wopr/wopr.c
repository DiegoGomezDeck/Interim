external
	[
	PrepareRules; StartGame; Play; IsGameOver; WinnerOf
	PrepareBeads; ForgetAll; Learn; ChooseByLuck; SeedLuck
	ForgetTally; CountGame; GamesPlayed; GamesWonBy; IsGraphFull
	PrepareScreen; CloseScreen; ShowGame; Say; StartLine
	boardBits; titleLine; countsLine; legendLine; messageLine
	PrepareMissiles; FlyMissiles; EndFlights
	SoundMove; SoundDraw; Pause
	GetFixed; Gets; Endofs; keys; Wss; Wns; SetBitPos
	]

get "game.d"

manifest
	[
	adrClock = #430
	UpperCase = #137
	BoardWords = 32
	SlowGames = 10
	GamesInColumn = 32
	GamesPerPicture = 4
	GamesToConclude = 2048
	FewestDrawsPerTrill = 2
	GamesPerDrawLess = 200
	LongTone = 120
	ShortTone = 15
	LongPip = 35
	ShortPip = 8
	]

static [ game; drawsSinceTrill = 0 ]

let Main() be
[
PrepareRules()
PrepareBeads()
PrepareScreen()
PrepareMissiles(boardBits, BoardWords)
SeedLuck(@adrClock)
game = GetFixed(lGAME)
	[
	ForgetAll()
	ForgetTally()
	] repeatuntil LearnAlone() eq $Q
CloseScreen()
]

and LearnAlone() = valof
[
Say(titleLine, "An Alto that teaches itself tic-tac-toe")
Say(legendLine, "White: draws     Gray: X wins     Dark: O wins")
Say(messageLine, "N: newborn again     Q: quit")
ShowCounts()
let command = TypedCommand()
until IsGraphFull() % command ne 0 do
	[
	PlayAlone(TicksPerMove(GamesPlayed()))
	command = TypedCommand()
	]
EndFlights()
while command eq 0 do command = TypedCommand()
resultis command
]

and TypedCommand() = valof
[
if Endofs(keys) then resultis 0
let key = Gets(keys) & UpperCase
resultis key eq $N % key eq $Q ? key, 0
]

and TicksPerMove(games) = games ge SlowGames ? 0, (table [ 13; 11; 9; 7; 5; 4; 3; 2; 1; 1 ])!games

and PlayAlone(ticks) be
[
test ticks eq 0
ifso PlayFast()
ifnot PlaySlowly(ticks)
Learn(game)
CountGame(WinnerOf(game))
if ticks ne 0 % GamesPlayed() rem GamesInColumn eq 0 then ShowCounts()
]

and PlayFast() be
[
StartGame(game)
until IsGameOver(game) do Play(game, ChooseByLuck(game))
if GamesPlayed() rem GamesPerPicture eq 0 then ShowGame(game)
let isTrill = WinnerOf(game) eq 0 & IsTimeToTrill()
FlyMissiles(isTrill)
if isTrill then SoundDraw(ShortPip)
]

and IsTimeToTrill() = valof
[
drawsSinceTrill = drawsSinceTrill+1
if drawsSinceTrill ls DrawsPerTrill() then resultis false
drawsSinceTrill = 0
resultis true
]

and DrawsPerTrill() = FewestDrawsPerTrill+(GamesToConclude-GamesPlayed())/GamesPerDrawLess

and PlaySlowly(ticks) be
[
StartGame(game)
ShowGame(game)
until IsGameOver(game) do
	[
	PlayAndSound(ChooseByLuck(game), ticks*LongTone/13+ShortTone)
	Pause(ticks)
	]
if WinnerOf(game) eq 0 then SoundDraw(LongPip)
Pause(ticks)
]

and PlayAndSound(square, milliseconds) be
[
let player = Turn()
Play(game, square)
ShowGame(game)
SoundMove(player, milliseconds)
]

and Turn() = (game>>GAME.moves & 1)+1

and ShowCounts() be
[
StartLine(countsLine, 104)
ShowCount("Game ", GamesPlayed(), 104)
ShowCount("X wins ", GamesWonBy(1), 212)
ShowCount("O wins ", GamesWonBy(2), 320)
ShowCount("Draws ", GamesWonBy(0), 424)
]

and ShowCount(name, count, left) be
[
SetBitPos(countsLine, left)
Wss(countsLine, name)
Wns(countsLine, count)
]
