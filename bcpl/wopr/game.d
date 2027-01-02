manifest [ Squares = 9; Images = 8 ]

structure GAME:
	[
	moves word
	winner word
	taken^1,2 word
	squares^0,8 word
	positions^0,79 word
	]
manifest lGAME = size GAME/16
