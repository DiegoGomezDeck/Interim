external
	[
	Check; EndTests
	PrepareRules; PrepareScreen; CloseScreen; graphBits
	ForgetTally; CountGame; GamesPlayed; GamesWonBy; IsGraphFull
	]

let Main() be
[
PrepareRules()
PrepareScreen()
TestTotals()
TestColumnOfDraws()
TestFullGraph()
CloseScreen()
EndTests()
]

and CountGames(games, winner) be for game = 1 to games do CountGame(winner)

and TestTotals() be
[
ForgetTally()
CountGames(3, 1); CountGames(2, 2); CountGames(5, 0)
Check(GamesPlayed() eq 10 & GamesWonBy(1) eq 3 & GamesWonBy(2) eq 2 & GamesWonBy(0) eq 5, "every result has its total")
]

and TestColumnOfDraws() be
[
ForgetTally()
CountGame(0)
Check(graphBits!(159*32) eq #177400, "the first game is at the bottom of the first column")
CountGames(30, 0)
Check(graphBits!0 eq 0, "31 games do not fill a column")
CountGame(0)
Check(graphBits!0 eq #177400, "32 draws fill the first column")
CountGames(32, 0)
Check(graphBits!0 eq -1, "the next 32 draws fill the next column")
]

and TestFullGraph() be
[
ForgetTally()
Check(graphBits!0 eq 0 & GamesPlayed() eq 0, "a forgotten tally has no games")
CountGames(2047, 0)
Check(not IsGraphFull(), "2047 games do not fill the graph")
CountGame(0)
Check(IsGraphFull(), "2048 games fill the graph")
]
