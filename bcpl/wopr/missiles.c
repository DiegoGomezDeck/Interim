external [ PrepareMissiles; FlyMissiles; EndFlights; GetFixed; Zero ]

manifest
	[
	Missiles = 12
	Routes = 16
	RouteWords = 5
	LastStage = 64
	TrailStages = 48
	DotsPerCell = 4
	MapTop = 32
	TopOfArc = 1024
	]

structure MISSILE:
	[
	stage word
	route word
	]
manifest lMISSILE = size MISSILE/16

structure POINT: [ place word; dot word ]
manifest lPOINT = size POINT/16

static [ missiles; routes; nextRoute = 0 ]

let PrepareMissiles(bits, words) be
[
missiles = GetFixed(Missiles*lMISSILE)
Zero(missiles, Missiles*lMISSILE)
routes = GetFixed(Routes*LastStage*lPOINT)
for route = 0 to Routes-1 do
	for stage = 1 to LastStage do Plot(PointOf(route, stage), RouteOf(route), stage, bits, words)
]

and PointOf(route, stage) = routes+(route*LastStage+stage-1)*lPOINT

and Plot(point, route, stage, bits, words) be
[
let x = Between(route!0, route!2, stage)
let y = Between(route!1, route!3, stage)-Height(stage, route!4)
point>>POINT.place = bits+(MapTop+y)*words+(x rshift 4)
point>>POINT.dot = #100000 rshift (x & 15)
]

and FlyMissiles(isLaunch) be
	for missile = missiles to missiles+(Missiles-1)*lMISSILE by lMISSILE do
		test missile>>MISSILE.stage eq 0
		ifso if isLaunch then
			[
			Launch(missile)
			isLaunch = false
			]
		ifnot Fly(missile)

and Launch(missile) be
[
missile>>MISSILE.route = nextRoute
missile>>MISSILE.stage = 1
InvertPoint(missile, 1)
nextRoute = (nextRoute+1) rem Routes
]

and Fly(missile) be
[
let stage = missile>>MISSILE.stage+1
InvertPoint(missile, stage)
InvertPoint(missile, stage-TrailStages)
missile>>MISSILE.stage = stage eq LastStage+TrailStages ? 0, stage
]

and EndFlights() be
	for missile = missiles to missiles+(Missiles-1)*lMISSILE by lMISSILE do
		until missile>>MISSILE.stage eq 0 do Fly(missile)

and InvertPoint(missile, stage) be
[
if stage ls 1 % stage gr LastStage then return
let point = PointOf(missile>>MISSILE.route, stage)
@point>>POINT.place = @point>>POINT.place xor point>>POINT.dot
]

and Height(stage, top) = (((stage*(LastStage-stage))/8)*top)/(TopOfArc/8)

and Between(start, end, stage) = start*DotsPerCell+((end-start)*stage)/(LastStage/DotsPerCell)

and RouteOf(number) = (table
	[
	28; 17; 90; 14; 70
	72; 15; 34; 19; 60
	60; 18; 76; 15; 40
	31; 16; 100; 11; 64
	112; 12; 24; 21; 76
	78; 16; 58; 19; 44
	45; 24; 72; 15; 36
	90; 14; 31; 16; 80
	24; 21; 112; 12; 70
	84; 20; 62; 18; 30
	36; 18; 80; 12; 50
	80; 13; 38; 19; 72
	118; 28; 96; 16; 40
	66; 17; 88; 15; 48
	100; 11; 27; 18; 66
	50; 30; 34; 20; 24
	])+number*RouteWords
