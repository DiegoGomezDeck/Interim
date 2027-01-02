external [ FillRectangle; InvertPicture; Zero; MoveBlock ]

structure BBT:
	[
	function word
	spare word
	bitmap word
	wordsPerLine word
	left word
	top word
	width word
	height word
	source word
	sourceWordsPerLine word
	sourceLeft word
	sourceTop word
	gray^1,4 word
	]
manifest [ lBBT = size BBT/16; InvertWithSource = 2; ReplaceWithGray = #14 ]

let FillRectangle(bits, words, left, top, width, height, gray) be
[
let block = vec lBBT+1
let bbt = Even(block)
Aim(bbt, bits, words, left, top, width, height)
bbt>>BBT.function = ReplaceWithGray
MoveBlock(lv bbt>>BBT.gray^1, gray, 4)
BitBlt(bbt)
]

and InvertPicture(bits, words, left, top, width, height, picture, pictureWords) be
[
let block = vec lBBT+1
let bbt = Even(block)
Aim(bbt, bits, words, left, top, width, height)
bbt>>BBT.function = InvertWithSource
bbt>>BBT.source = picture
bbt>>BBT.sourceWordsPerLine = pictureWords
BitBlt(bbt)
]

and Aim(bbt, bits, words, left, top, width, height) be
[
Zero(bbt, lBBT)
bbt>>BBT.bitmap = bits
bbt>>BBT.wordsPerLine = words
bbt>>BBT.left = left
bbt>>BBT.top = top
bbt>>BBT.width = width
bbt>>BBT.height = height
]

and Even(address) = (address+1) & -2

and BitBlt(bbt) be
	(table [
	#055001
	#115000
	#051401
	#111000
	#126400
	#061024
	#031001
	#035001
	#001401
	])(bbt)
