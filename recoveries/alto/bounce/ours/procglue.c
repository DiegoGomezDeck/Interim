//procglue.c - what BOUNCE needs and the process primitives in the sources of Gypsy do not have. Not of Xerox: made for this recipe

external
	[
	InitProcessSystem; WakeUp //In the primitives of June 1975
	INITALTOIO; WS; WO; BMOVE; SWAT; SYSERR //In the operating system of 1975
	WakeUpBits //In ml1
	Ws; Wo; MoveBlock; CallSwat; lvUserFinishProc; lvAbortFlag //In the later operating system
	]

manifest
	[
	AdrDisplayInterrupts=#421
	AdrActiveInterrupts=#453
	AdrInterruptVector=#500
	AdrLeftShiftKey=#177036; LeftShiftKey=#100 //0 while the key is down
	AdrSwatKey=#177037; SwatKey=#4
	]

static [ OldFinish; OldActive; OldDisplay ]

let InitProcessSystem() be
	[
	OldActive=@AdrActiveInterrupts
	OldDisplay=@AdrDisplayInterrupts
	OldFinish=@lvUserFinishProc
	@lvUserFinishProc=RestoreInterrupts
	@lvAbortFlag=@lvAbortFlag+1 //An abort inside a process has no room in its stack
	]

and RestoreInterrupts() be
	[
	@AdrDisplayInterrupts=OldDisplay
	@AdrActiveInterrupts=OldActive
	@lvUserFinishProc=OldFinish
	@lvAbortFlag=@lvAbortFlag-1
	]

and WakeUp(Level) be
	[
	if (Level ls 1)%(Level gr 16) then CallSwat("Bad level")
	if @(AdrInterruptVector+Level) eq 0 then CallSwat("No process at this level")
	WakeUpBits(1 lshift (Level-1))
	]

and AbortKeysDown()=(((@AdrLeftShiftKey)&LeftShiftKey) eq 0)&(((@AdrSwatKey)&SwatKey) eq 0)

and AbortWithKeys() be
	[
	unless AbortKeysDown() do return
	while AbortKeysDown() do [] //Or the operating system aborts a second time
	abort
	]

and INITALTOIO() be return
and WS(String) be [ AbortWithKeys(); Ws(String) ]
and WO(Number) be Wo(Number)
and BMOVE(From,To,Last) be MoveBlock(To,From,Last+1)
and SWAT(Message) be CallSwat(Message)
and SYSERR() be CallSwat("SYSERR")
