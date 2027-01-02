external
	[
	Check; EndTests
	Ws; Wns; dsp
	]

static [ checks = 0; failures = 0 ]

let Check(holds, name) be
[
checks = checks+1
unless holds do
	[
	failures = failures+1
	Ws("*NFAILED "); Ws(name)
	]
]

and EndTests() be
[
Ws("*N"); Wns(dsp, checks); Ws(" checks, "); Wns(dsp, failures); Ws(" failures*N// The tests end*N")
]
