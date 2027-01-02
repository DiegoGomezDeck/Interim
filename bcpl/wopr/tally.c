external
	[
	ForgetTally; CountGame; GamesPlayed; GamesWonBy; IsGraphFull
	ClearGraph; ShowColumn; Zero
	]

manifest [ GamesInColumn = 32; GamesInGraph = 2048 ]

static [ games; results; recent ]

let ForgetTally() be
[
games = 0
results = table [ 0; 0; 0 ]
recent = table [ 0; 0; 0 ]
Zero(results, 3)
Zero(recent, 3)
ClearGraph()
]

and CountGame(winner) be
[
games = games+1
results!winner = results!winner+1
recent!winner = recent!winner+1
ShowColumn((games-1)/GamesInColumn, recent!0, recent!1, recent!2)
if games rem GamesInColumn eq 0 then Zero(recent, 3)
]

and GamesPlayed() = games

and GamesWonBy(player) = results!player

and IsGraphFull() = games eq GamesInGraph
