//bounce.c - Example use of process primitives - Bob Metcalfe
//bldr bounce procc proca initaltoio

external
	[
	INITALTOIO; GetFixed; WS; WO
	BeginProcessInit; EndProcessInit; InitProcessSystem
	DisableInterrupts; EnableInterrupts; Block; WakeUp
	]

manifest
	[
	AdrCursorMap=#431
	AdrCursorX=#426; AdrCursorY=#427 //Cursor X&Y
	AdrMouseX=#424; AdrMouseY=#425 //Mouse X&Y
	MouseLevel=15; FlashLevel=14 //Process levels
	]

//Main program; initializes processes and loops WSing
let BounceMain() be
[BounceMain
INITALTOIO() //Link to OS IO
InitProcessSystem()
@#453=#401 //Swat and parity wakeups only (not old keyboard)
InitFlashCursor(FlashLevel,GetFixed(50),50) //Make cursor flash
InitBounce(MouseLevel,GetFixed(50),50)
					//Strange mouse control of cursor
[ WS("*NCursor XY "); WO(@AdrCursorX); WO(@AdrCursorY)] repeat
]BounceMain

//Process which makes cursor a bouncing ball with shove from mouse
and InitBounce(Level,Stack,Size) be
[InitBounce
let WakeBit=1 lshift (Level-1) //Bit of chosen process level
@(#500+Level)=BeginProcessInit(Level,Stack,Size) //Int dispatch
@AdrCursorX=0; @AdrCursorY=0 //At top left
@AdrMouseX=0; @AdrMouseY=0 //No shove
let CursorSpeedX=0; let CursorSpeedY=0 //Not moving
EndProcessInit(MouseFix) //Process init ended; give init PC
DisableInterrupts()
@#421=(@#421)%WakeBit	//Arrange periodic wakeup from display
@#453=(@#453)%WakeBit	//Activate interrupt
EnableInterrupts()
return //Process initialized and running, proceed at level 16

MouseFix: //Comes here when process first awakened
CursorSpeedX=Limit(CursorSpeedX+(@AdrMouseX/2),-30,30) //Shove cursor
CursorSpeedY=Limit(CursorSpeedY+(@AdrMouseY/2),-30,30)
@AdrCursorX=Limit(@AdrCursorX+CursorSpeedX,0,606-16) //Cursor is moving
@AdrCursorY=Limit(@AdrCursorY+CursorSpeedY,0,808-16)
@AdrMouseX=0; @AdrMouseY=0 //Incremental shoves
if (@AdrCursorX le 0) then CursorSpeedX=Abs(CursorSpeedX) //Bounce
if (@AdrCursorY le 0) then CursorSpeedY=Abs(CursorSpeedY)
if (@AdrCursorX ge 606-16) then CursorSpeedX=-Abs(CursorSpeedX)
if (@AdrCursorY ge 808-16) then CursorSpeedY=-Abs(CursorSpeedY)
if ((@AdrCursorX eq 0)&(@AdrCursorY eq 0)) then
	[
	@AdrMouseX=0; @AdrMouseY=0 //No shove
	CursorSpeedX=0; CursorSpeedY=0 //Not moving
	]
WakeUp(FlashLevel) //Provide periodic wakeup of flashing
Block()
//Done for now, let lower processes run until next display wakeup
goto MouseFix //Awake again, do the same thing again
]InitBounce

//Process which flashes cursor (gray and black slowly)
and InitFlashCursor(Level,Stack,Size) be
[InitFlashCursor
let WakeBit=1 lshift (Level-1) //Bit of chosen process level
@(#500+Level)=BeginProcessInit(Level,Stack,Size) //Int dispatch
EndProcessInit(BeginFlash) //Process init ended; give init PC
DisableInterrupts()
@#453=(@#453)%WakeBit	//Activate interrupt
EnableInterrupts()
return //Process initialized and running, proceed at level 16

//Periodically sweep cursor on and off (driven by mouse routine)
BeginFlash:
for i=0 to 15 do [ @(AdrCursorMap+i)=-1; Block()] //Gradually blacken
for i=0 to 15 do [ @(AdrCursorMap+i)=#125252; Block()] //Now gray
goto BeginFlash
]InitFlashCursor

and Abs(Value)=valof
[ test (Value ls 0) ifso resultis (-Value) ifnot resultis (+Value)]

and Limit(Val,Min,Max)=valof
[ if (Val gr Max) then Val=Max; if (Val ls Min) then Val=Min;
 resultis Val]
