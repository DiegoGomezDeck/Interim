external [ SoundMove; SoundDraw; Pause; Tone; Endofs; keys ]

manifest
	[
	adrClock = #430
	LinesInMillisecond = 26
	HighHalfPeriod = 19
	LowHalfPeriod = 40
	TrillHalfPeriod = 9
	TopHalfPeriod = 7
	]

let SoundMove(player, milliseconds) be
	test player eq 1
	ifso Sound(HighHalfPeriod, milliseconds)
	ifnot Sound(LowHalfPeriod, 2*milliseconds)

and SoundDraw(milliseconds) be
	for pip = 1 to 3 do
		[
		Sound(TrillHalfPeriod, milliseconds)
		Sound(TopHalfPeriod, milliseconds)
		]

and Sound(halfPeriod, milliseconds) be Tone(halfPeriod, (milliseconds*LinesInMillisecond)/halfPeriod)

and Pause(ticks) be
[
let start = @adrClock
[ ] repeatwhile @adrClock-start ls ticks & Endofs(keys)
]
