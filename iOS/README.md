# Interim for iPad and iPhone

A UIKit app in Objective-C++ (iPadOS and iOS 17, one app for both; every orientation and any window size) that lists the web's runs, boots the one chosen and shows its screen, 606 by 808 Alto
points, in one of two scales: antialiased, as large as the page allows (`AntialiasedScaling`), or pixel perfect, with
the same whole number of pixels for every Alto point (`PixelPerfectScaling`). Spreading and pinching two fingers goes from
one to the other (Rooms).

## Panels

The colours that the lobby and the room share are in `InterimPalette`: the light blue of what is chosen or can be tapped, the red of a warning, the grays and the beige of the Alto's plastic; `RoomPalette` and `LobbyPalette` add those of their own. `TileButton` is a button with an icon over its name, and `PanelPartView` a part that folds.

Every button looks pressed while a finger holds it, and for at least 0.2 seconds, so that a quick tap can be seen, also in a video of the screen; its action never waits for the look
(`PressedLook`, which covers it with a `PressedVeil`: light blue, or white where the button is light blue already). A button made by hand needs one line, `[PressedLook follow:button]`; those of
`TileButton` and `CloseButton` have it. The keys of the keyboard and the keyset and RED, YELLOW and BLUE change their own colours for the same time. The buttons of the system's bars and menus keep the system's look.

What the app asks or says over a page is a `QuestionViewController`, in the look of the web's dialogs: a dark card in the middle of the dimmed page, above the keyboard, with its `QuestionAnswer`s side by side, the main one, light blue, at the right.
It answers to a finger, to the mouse and to Return and Escape. Before going back to the Lobby or powering an Alto off, Return cancels, as on the web, and only its button confirms. The choices of the system, as its share sheet and its file picker, keep its look.

Panels slide in from the edges of the page (`EdgePanelsController`, over `EdgePanels` and `EdgeSwipe` in
`cpp/InterimHost`): a swipe from an edge towards the middle shows its panel, a swipe on the panel's grip (the strip
with the handle that faces the screen, and in the keyboard and the keyset the 4 points free before their keys) back towards the edge hides it, and several may be open at once. None of it needs a finger: the round button at the bottom right of the room (`PanelButtonView`), always in sight, opens the right panel, and its tiles Keyboard and Keyset
open and close the other two (they close the right panel too where it covers most of the room). The open panel has the same button in the same place, lit (`roundButton` of `RightPanelView`), which closes it; its parts keep the height of the button free at their end, so that the last one can always rise over it, and a panel so low that the button would cover its tiles has none. `RoomStage` places the button and keeps the Altos off it: a screen or title that would reach it takes the page above it or beside it, whichever leaves larger screens. A × at the top left
of each panel, always in sight, closes it too, as the × of the card of an Alto (`closeAtEdge:onTapOf:`); it is light
(`CloseButton`) whatever the appearance of the device in the right panel and the card, which are always dark, and white on a black disc in the keyboard and the keyset, which are beige, grip included. The ground of a panel goes on to the edges of the
screen, under the home indicator too (`PanelGround`), but its keys stay in the safe area, away from the gestures of the system. The bottom and
left panels are docked: the screen, with its title, sits in the middle of the page they leave free, below the Dynamic
Island (the app hides the status bar), with the background of the room or the one chosen in Setup around it, and moves up into the middle of what the
keyboard leaves when it opens; the antialiased screen shrinks, in its proportions, when the page left free is smaller
than it, and the pixel perfect one goes to the largest whole number of pixels that fits there. On an iPhone 15 (393 by 852 points, 59 above the page and 34 below) the antialiased screen of a run
is 377 by 502.7 points, 223.3 points down, and moves up to 116 points down, 335.4 by 447.2, when the 235.8 point keyboard
opens; on an 11-inch iPad the pixel perfect screen is 606 by 808 points, with the 270 point keyboard open or not. The right panel is an overlay: it lies over the screen, which keeps
its size and shows through the panel's black background at 0.65 alpha, so reading it never makes the display
smaller. With the keyboard and the keyset open on an 11-inch iPad in portrait (834 by 1194 points) the antialiased
screen is 528 points wide, in the 544 that the keyset leaves, with the right panel open or not; docked, the right panel would take
417 of those 544. Only Setup takes it beside the room on an iPad, so that what it changes is in sight (`EdgePanels::hold`); no swipe hides it then. The right edge, half the short side of the iPad wide, 417 points on an 11-inch one, in landscape too, has the × that closes it, the name of the room and Lobby, Overview, Pause, Snapshot, Setup, Its story, Keyboard and Keyset, up to five in a row, at its top, and below them, down to the bottom,
Description, Help and Using Interim, which fold (`RightPanelView`, laid out by `RightPanelLayout`), the bottom edge the Alto keyboard with
the ×, Paste and the mouse buttons in a row above it, and the left edge the Alto's keyset, under its ×. The right panel opens by itself,
with the help in it, each time a run, a room or a snapshot starts, and covers part of the screen, or nearly all of it on an iPhone, until it is closed or swiped away. On a
small page (`LobbyPage::isCompact`), as an iPhone's or a small window's, Description starts folded, so the help is near. When an Alto halts, its card
opens by itself to show why.

The panels fit the page at each layout (`PanelThicknesses`): on every iPad, from the iPad mini (744 points wide) up,
they keep the thicknesses told here, 270 points for the keyboard, 290 for the keyset and half the short side for the right panel; on a
narrower page, as an iPhone's, the keyboard takes at most 0.6 of the width and the keyset is a row along the bottom, 94 points high, over the keyboard when both are open, or takes 0.45 of the width at the left if the page is not taller than wide. On a page under 500 points high, as an iPhone's in landscape or a low window of the iPad, the keyboard takes at most 200 points: its keys are lower, as wide as before. The right panel goes by the
short side of the window: 0.9 of it when it is under 500 points, as an iPhone's, and half of it, and at least 360 points, from there up. On an iPhone SE (375 by 667 points) they are 225, 94 and 337.5
points, and the keyboard leaves the antialiased screen of a run 299 points of the 375; on an iPhone 15 (393 points wide)
235.8, 94 and 353.7. The row of Paste and the mouse buttons keeps its share of the keyboard panel, 52 of 256
points, so on an iPhone SE the keys are about 17 points wide and 29 tall.

## Description

The room the screen leaves shows the `backgroundImage` of the run or of the room, or its `backgroundColor` (see the web's README; `RunBackground`; over an image the right panel has a black rim on its inner edge, `EdgePanelView`; the keyboard and the keyset have none), plain gray (`#808080`) when it says neither, and black around an image with no color, so that no dither blurs the edges of the Alto screen (the lobby is on
the beige of the Alto's plastic, `LobbyPalette`, and shows the card of a run or a room on its `backgroundColor`, `RunBackground`). Description, in the right panel, shows the `description` of the room or the run, the description of its text in
`resources/help/`, the `backgroundCredit` of its image and, folded, where its packs and PROMs come from: the page `HelpPage::descriptionOf`, in a `HelpView`. How the
fingers, a mouse and a keyboard work the Alto is in Using Interim. Description is as tall as its text and scrolls when longer than its room. What belongs to one Alto is in its card.

## The card of an Alto

A tap on the title of an Alto opens its card (`AltoCardView`, laid out by `AltoCardLayout` of `cpp/InterimHost`) over the
room, translucent, 393 points wide on an iPad, without taking the focus; another tap, or the × at its top left, closes it, as does its Alto losing the focus, and one is open at a time, beside the right panel if that is open too. At its top it shows
its name and the Alto's status: running, at its speed once a second (in red below real time), or where it halted; under them Larger and Smaller, those that its size offers, Screenshot and Power off. Then come the steps of the
turn, each command with a Type button that focuses the Alto and types it, the button of the next turn and the commands that no step types; the only Alto of a room has the numbered steps of its help, which the right panel has too. Below, in parts that fold, are
Printed sheets, if it has a printer, This Alto, with its description, its model, its control RAM, its devices (sound, printer, Ethernet, Trident packs) and the packs in its drives (`InfoView`, `InfoText::ofAltoOfARoom`, or `ofAltoWithoutItsHelp`; `ThisAltoView` puts `DrivesView` under them), and Hardware activity, the first of them, as the web shows it: a light blue bar for each group of tasks with its part of the frame, the
read, write and seek lights of each drive and where its heads are, and in Details the cycles each task ran, the emulator's MPC and the Nova PC, and the DAC's samples. Screenshot shares the screen of the Alto as a PNG of 606 x 808, a pixel for each of its points, named after its run
as on the web (`ShareSheet`): Photos, Files, Copy or another app. `InterimMachine_iOS` keeps its card up to date.

Beside Screenshot the card has Power off / Power on, unless the `power` of its run or machine is `"auto"`. An Alto that is off has a black
screen with Power on in its middle, whatever its `power` says. Power off asks first (`PowerOffQuestion` of `cpp/InterimHost`), Power on does not: powering it off loses its memory and keeps its packs, its host address and
its printed pages; the other Altos go on. Beside the name of each pack, as on the web, Change… puts in the one of a file (the system's picker) while the Alto goes on running, and Download saves the pack as it is now, with what the Alto wrote, where the same picker says; once
the pack of drive 0 has changed, Start from it turns that Alto off and on (`Interim_iOS::changePack`, `startAgain`). A file that is not a pack is refused, with its reason, and the pack stays. A room with an Alto off can be saved, one with a halted Alto cannot.

## Help

Under the buttons, which stay in sight and are lower in a panel under 500 points high, the right panel has three parts, Description, Help and Using Interim, each with its own scroll, or all with one where they do not fit; a tap on its title, whose chevron turns, folds
or unfolds it, and the others take its space (`PanelPartsLayout` of `cpp/InterimHost`). The parts of the panel, and those of the card of an Alto, move to their new places in a quarter of a second, each body staying still while the part uncovers or covers it (`PartsMotion`); with Reduce Motion they change at once. Using Interim starts folded, and it and Help
fold each other. It is the general help of the apps, `resources/help/using-interim.html`: the drawing of the Alto's keyboard with the key of today for each
one, the fingers, the mouse, the keyset, the Altos on the screen, the printed sheets and how to keep the work. Using Interim in the bar of the lobby shows it too, on a page of its own
(`HelpPageViewController`), its title light on the dark bar of the lobby in both appearances of the device. On an iPhone, or in a narrow window, the buttons of that bar, Open a snapshot, Encyclopedia, Using Interim and Credits, are in a menu, More, so that the title is whole. Its link to the keyboard demo opens the run `keytest`, after asking when a room is open. Help is what follows the description in the text of
`resources/help/` of the room or the run, the one the web shows: `HelpPage` (`cpp/InterimHost/help`) makes it a page and
`HelpView` shows it in a `WKWebView` with the web's `interim.css`. "Bundle runs" copies both into the bundle's `help`, with the pictures of the Encyclopedia and its `encyclopedia.css`, and the screenshots that the text on the Alto shows. A
button of a step focuses the Alto of the step, types the command on it and gives the hardware keyboard back to it. From a snapshot it has the steps left, and those already done are folded under them, as The other steps of the demo (`StepsLeft`). The help of a room of several Altos has its turns: the button of each focuses its Alto and opens its card with the steps of the turn (`HelpTurns`). A site a text
links to opens in the browser, and the room stays in the app. The first page of a `WKWebView` waits for WebKit to start, so once the lobby shows, `HelpViews` gets an empty
`HelpView` ready, and the next page opened, the text on the Alto, the Encyclopedia or any other, goes in it.

## Encyclopedia

The stories of the programs, the entries the web shows (`resources/help/encyclopedia/`, see its [README](../resources/help/README.md#the-encyclopedia)):
`HelpPage` makes each a page in the web's look and a `HelpPageViewController` shows it. In the lobby Encyclopedia, in its bar, pushes the list, and Its story, a button on
the card of a run or a room with an `entry`, pushes the entry; VoiceOver has it as an action of the card. From Its story, a button at the top of the right panel of a room, and from its help, the entry opens over the whole screen, with a × at its top left, and the
Altos keep running under it. The demo of an entry asks before it leaves the room, once the Encyclopedia is closed.

## Printer

A run with `"printer": "dover"` (`spruce-print.json`, `orbittest.json`) gets the Orbit board and a Dover
(`RunSession` gives its `InterimSession` the board), one with `"utilityPort": "hytype"` (`gypsy.json`) the HyType printer, and its card a part, Printed sheets (`AltoCardLayout`), for the
`PrintTrayView`: how many sheets there are, and a row that slides, the third one peeking to show it, with a thumbnail of each sheet printed, 444 pixels tall and the only picture of the sheet it keeps, stood up as it comes
out of the printer (`PrintedPageImage`, 1-bit gray from `PrintedPageRows`), and Share PDF, which offers the share sheet with `<run>.pdf`, every sheet printed so far
(`PrintedPagesPDF`). A tap on any thumbnail opens that same PDF in Quick Look (`QLPreviewController`), Apple's viewer, with its pages, zoom, Done and
share; a sheet printed while it is open is there the next time. `InterimMachine_iOS`, one Alto of the room, is its session's `PrintTrayListener`; opened from a snapshot, it shows first the sheets printed before it was saved.
The thumbnails and the PDF follow the pile as one picks it up: with a Dover the last sheet printed goes first (`Run::lastSheetOnTop`), for Spruce prints
the last page first; with a HyType, last. An Alto without a printer has no such part in its card, and the right panel, which is the room's, shows no sheets.
`PrintTrayPanelTests` tests it with a page made by the test; the screenshot of a printed run is taken on a Mac.

## Sound

The app plays what the Alto stores at 177776B when its run has `"playsAudioDAC": true`, the audio DAC, and the loudspeaker in the utility port of an Alto whose run
has `"utilityPort": "loudspeaker"`, as the web page does: `Interim_iOS` connects an
`AudioOutput_iOS`, over a `SoundEngine`, to its `InterimSession`, and the Alto writes
to it, through the counter of the session's `AltoHardwareActivity`, every sample stamped with the cycle it stored it in. Each Alto of a room has its `ResamplingAudioSink`, in the `RoomSpeakers` of `cpp/InterimHost` that the web
plays too, so all of them are heard, the one with the focus 3 dB louder. They run at the rate of the engine's output, and the engine renders them, through `LockedRoomSpeakers`,
on a thread of its own while the display link's steps write to it. The category of the audio session is playback, mixed with others: the Alto's sound
mixes with other apps' and the silent switch does not silence it. It starts again when the configuration of the engine changes, as
when headphones come out, and once an interruption ends, as a call or Siri. The acceptance test `AltoIMusicSessionTest`
(`cpp/InterimTests`) plays the Smalltalk-72 Music System from music.dsk through a session and checks that the iOS
output and the web's get the same stamped samples and render the same levels.

Every room sounds as the hardware of its Altos too: the fans, the disks, the HyType and the Dover, as on the web ([`cpp/InterimHost`](../cpp/InterimHost/README.md), `hardwaresound/`). `LockedHardwareSound` (Proxy) takes the noises of each Alto from
the threads that run them and mixes what its `RoomHardwareSound` synthesizes into each block the engine asks for, after the samples; it follows the focus of the room (`RunningRoom::followFocus`). Sound of the hardware, in Setup, on at first, switches it off, and Fans and motors, under it, only the noise that does not stop.

The engine of the app is `SpeakerEngine`, an `AVAudioEngine` that plays through an `AVAudioSourceNode`. The tests give
`Interim_iOS`, and the `soundEngineMaker` of `SceneDelegate`, a `SoundEngineFake`: in the simulator, `AVAudioEngine` ends the
app when the sound server of the Mac does not answer. For that reason `SpeakerEngineTests` run on a device only, and are
skipped in the simulator.

## Landscape

The panels work in landscape as in portrait: each slides in, the right one over the screen, which has the whole page while they
are closed: its whole height too, down over the home indicator (`PageOverHomeIndicator`), so an 11-inch iPad shows the focused Alto
at two pixels for each Alto point, 808 of its 834 points. In portrait too, so the margin below the Altos is as the one above.

The app turns to every orientation on iPad and iPhone and has no `UIRequiresFullScreen`, so iPadOS and iOS may resize
its window (Apple TN3192). The layout only follows the page's size, so a window is laid out like a page of that size. The scene asks for
windows no smaller than 375 by 375 points, the short side of an iPhone SE either way. `AltoViewController` defers the gestures
of the system at the bottom edge, where a swipe opens the keyboard and not the Dock, only while its window fills the screen: the
other edges, and all those of a smaller window, are the system's, which resizes it from there.

## Build

1. `./fetch-resources.sh`: the app bundles the Alto I and Alto II PROMs and the dispatch PROMs, `ACSOURCE.OLD` for the Alto II
   and `ACSOURCE.NEW` for the Alto I, from `resources/restricted/contralto2/`; the build fails when they are missing.
   Its "Bundle runs" phase runs `tools/bundle-runs.sh`, which bundles the run files of
   `resources/runs/`, the room files of `resources/rooms/`,
   the screenshots both name from `resources/screenshots/`, and the packs and snapshots from `resources/restricted/`, a Trident pack (`trident0` ... `trident7`) compressed with gzip
   under its own name, which `TridentPackFile` reads with zlib (`-lz`); the `backgroundImage` of each run and each room, from
   `resources/backgrounds/` or from `resources/restricted/`, goes at the path it says, and so do the ROM images that an Alto names with `roms`, from `resources/roms/`; it warns of each pack or image it lacks, and the list shows that run as
   unavailable (the app target turns user script sandboxing off for it, as the files it copies vary). The packs, the snapshots and the PROMs never go
   into git, and an app that bundles them must not be distributed.
2. Open `Interim.xcodeproj`, choose an iPad or an iPhone, a simulator or a real one, and Product > Run (⌘R) or Test
   (⌘U). `../test-ios.sh` runs the tests on both simulators, optimised. To run on a real iPad or iPhone, or on a Mac as an iPad app (My Mac, Designed for iPad), name your team
   in `iOS/Team.xcconfig`, which git ignores and `Signing.xcconfig` includes: `DEVELOPMENT_TEAM = <team id>`. Choosing
   the team in Signing & Capabilities works too, but writes it in the project: do not commit that. With a team that is not the maintainer's, change the Bundle
   Identifier there, without committing it either: the [README](../README.md#run-it-on-an-ipad-or-an-iphone) has every step. A Personal Team's profile
   expires after 7 days, then run the app from Xcode again.

## Runs

The app starts on the Interim Alto Lobby, the runs sorted by file name as the web lobby sorts them, each on a card with the
look of the web's (`LobbyCardCell`, `LobbyPalette`): its screenshot (or "No screenshot"), its name, its description, Its story when it has an entry in the Encyclopedia, the label of a backport or of a modern program, the icons of what the
demo has, the web's (`LobbyIcons`), drawn with SF Symbols (`LobbyIconImages`), Ready to use, its topics, Sound and
Printer. The cards have the widths of the web lobby's (`LobbyPage`): on an iPad as many as fit side by side, three in portrait on an 11-inch one and four in landscape, each with the
proportion of the Alto screen, 606 by 808, the screenshot on the whole card, or a wide one, as a room's, whole across its top, and the texts on a dark translucent panel over the bottom, under which the screenshot is softly blurred (`LobbyThumbnails`), as tall as the longest texts of its row need, without the Alto, control RAM and packs, to leave the screen in sight (`LobbyCardShape`); on an iPhone, or in a small window, the
same card, smaller and without the description, which VoiceOver still says: two in portrait and four in landscape. `LobbyThumbnails` keeps the
last ones drawn, so that a long lobby scrolls without reading them again. Like the web lobby, it starts on the Highlights, the rooms and runs that say `"featured": true`, or on All with none
(`LobbySelection` of `cpp/InterimHost`). Over the cards (`LobbyToolsView`, a view of the list itself and not one of its reusable headers, so that the keyboard stays while the cards change), a button for each filter that has some card (`LobbyFiltersView`: Highlights, All,
Ready to use, each topic, Sound, Printer), in as many rows as they need or, on an iPhone, in one that scrolls sideways (on a low page, as an iPhone's in landscape, A museum you can use, without its second line, is beside the field, `LobbyPage::hasItsToolsInARow`), and a field that finds a text in the names, the descriptions and
the commands, in all the demos when the Highlights are chosen; a card found by one of its commands says which, as `Command: Pinball`. Choosing one boots it with its packs in drives 0 and 1 and its control
RAM. To choose another, tap Lobby, at the top of the right panel, and confirm (`BackToLobby` of `cpp/InterimHost`): the Alto, or every Alto of the room, is switched off, whatever it had
in memory is lost, and the lobby shows again. A run boots the Alto it names, an Alto I or an Alto II XM.

## Rooms

Above the runs the lobby shows the rooms of the bundle's room files, under Rooms, with the short help "Spaces with several Altos connected over Ethernet" beside the title (the runs under Runs, with "One Alto"), on a strip with the side margins of the cards (`LobbyCaptionView`), sorted by file
name, network-battleship first: its screenshot (the room's own `screenshot`, or, when it says none, its first Alto's), its name, its description, its number of Altos in a circle before its icons
(`RoomText`), dimmed, with the script that gets it, when the app lacks a pack of one of its runs. A room whose file is wrong is left out
and the lobby says why under the rooms.

Choosing a room starts every Alto in it, each with its own screen, placed by a `RoomStage` (`cpp/InterimHost`) in a
`RoomScreensView` on the page the panels leave free:

- A room of two or more starts in the overview: every Alto the same size, as large as they all fit, the first one focused.
- A tap on an Alto focuses it, and nothing moves in the overview: its title turns light blue or, with the title bars off, its border is light blue for a second (`AltoScreenView flashBorderOf:`). With an Alto large, the one tapped takes its place, so the large one always has the focus. The
  fingers, the iPad's pointer and the keyboard follow the focused Alto (`TouchMouse` and `PointerMouse` follow
  its screen, `RoomFocus` gives it the input and the pointer), and Type shows its commands. The Alto that loses the
  focus has every key and button held on it released.
- The arrows in the title of an Alto, or Larger and Smaller in its card (`SizeText`), change its size: outward, as large as the page allows, the others in the space it leaves below it or on its right, and then alone; inward, back. `RoomStage::canEnlarge` and `canReduce` say which ones show. They skip whole pixels, and the large Alto of a page that would not show it larger so: it goes straight to alone.
- Spreading two fingers on an Alto goes one stop on, and pinching them one back: overview, whole pixels, all the free
  space, and that Alto alone, on the color of the room or the Background chosen in Setup. A stop that looks the same as the one before is skipped,
  and so are whole pixels when they do not show the focused Alto at least 1.2 times as large as the overview does, as on an iPhone.
- Each Alto has a title (`AltoTitleView`) with its `label` and, under it, the name of the snapshot it started from, which opens its card, and at its end the arrows of its size. Between them it shows the speed of the Alto (`AltoSpeedView`), focused or not: a bar for each second, as many as fit up to the last 40, light blue at real
  time and red below it, dots at their average, and the speed now, alone where the title has no room for a bar. A tap on it opens the card too.
  It is as long as the short side of the screen, turned or not: the name at its start, the speed and the arrows at its end. The stickers of the drawn Altos have the arrows too, when they are at least 150 points wide.
  It is above the screen, or turned on its left, whichever leaves larger screens (in the overview, turned titles
  change the rows of the screens only when they are at least 1.1 times as large: four Altos stay in a row on an iPad in landscape); with focus, first the title of the focused Alto and then those of the others, all alike,
  each where it leaves larger screens; with no room for the speed, up to 350 points long, it has the name in up to two lines of 12 points, without that of the snapshot; 38 points tall, down to the screen it touches, black on light blue on the focused Alto and white on gray on the others.
- Title bars, Cable and devices, Sound of the hardware, Fans and motors and Room button, switches in Setup (`AppearanceView`, `SwitchRowView`), show each its thing or not, whatever the others say, but Fans and motors, which counts only while Sound of the hardware is on. Title bars hides the names on the monitors of the drawn Altos too (`AltoTitleView stickOn:`). Title bars, Sound of the hardware, Fans and motors and Room button are on at first, and Cable and devices is there only in a room with something to draw.
  With the three off only the Altos are left on their background, for a picture, with no room kept for anything else. Room button hides with the round button the Power on of an Alto, the sign of a paused room and the home indicator. Once the panel is closed, a line (`PassingNotice`) says for two seconds how to bring the button back:
  a finger held still for two seconds, anywhere, or a button of the mouse on the background, which no Alto gets (`RoomButton` in `cpp/InterimHost` has the texts and the times). Command with Return hides it and brings it back too. Pinching two fingers together still brings the room back from an Alto alone.
- Background and Border, rows of swatches (the choices of `LookChoice`) at the end of Setup, folded under the title Background and border (`FoldButton`), are for pictures too: they show where the display of each Alto ends. Background paints the page black, gray, white, beige
  or with `DesktopDither`, also behind an Alto alone; Original, the choice at first, is the background of the room, or gray when it says none. The Alto has no gray, so its screen always stands out on it. Border draws a line of 2 points, black, the choice at first, or white, outside
  the screen of every Alto and round its title, one piece (`AltoScreenView`'s `borderLayer`, `AltoTitleView`'s `borderView`); None leaves no line around them. The screens do not move, so a screen as wide as the page shows no border at its sides.
- The Altos move to their places in 0.3 s, unless Reduce Motion is on in Settings > Accessibility.
- With the keyboard open the room shrinks into the page above it (`PageAboveKeyboard`), unless that is under 40 % of
  the page or 250 points, as on an iPhone in landscape: there the keyboard covers the room.
- Its story, at the top of the right panel of a room or a run with an `entry`, opens it over the whole screen.
- Altos, in Setup, chooses what is drawn of each Alto, in the overview and with the focus (`AltoPortrait`): only its screen, at first, or the Alto around its real screen, with its keyboard and mouse or whole, with its cabinet. `AltoDrawing` has the measures and the boxes, once for the web (`html/alto-drawing.js`) and iOS (`AltoDrawingView`); the pages place the drawings as they place the screens. An Alto alone has no drawing. Choosing one goes to the overview (`RoomStage::choosePortrait`).
- The keyboard, the mouse and the first drive of a drawn Alto, each device, drawn or as an icon, and the name of the cable are buttons that open the panel at their part of Using Interim, whichever Alto has the focus, which stays where it is. `RoomStage::helpPlaces` places them (`HelpPlace`: the mouse and the name of the cable get the width of a finger, a drawn device takes its name in, and what an Alto covers of its Dover is the Alto's), `HelpPlacesView` makes them, and `HelpView openSection:` opens the parts of `using-interim.html` with their name in `data-section`. A printer that has sheets, touched anywhere, its tray too, opens a menu with two lines instead, its sheets or its help (`HelpPlace::printsFor`, `PrinterMenu`).
- Cable and devices, in Setup, only in a room with something to draw, and on at first, until someone chooses, on any page (`RoomStage::isWiringShown`). The devices go under each Alto with their names or, where that would not leave the Altos at least 85% of their size and their whole pixels, beside it without them. It draws the Ethernet cable and the devices of each Alto
  around the Altos, in the overview and with the focus, unless one is alone (`RoomSchematicView`, from the boxes, icons and names of the `RoomSchematic` of the stage, as on the web), and draws with each drawn Alto its devices (`DrawnDevicesView`, each drive with the label of its pack), the Dover behind it, coming out by the left, or whole beside or under it where there is space. With the whole Alto, a Trident T-300 stands on the floor, partly behind the cabinet or whole beside it where there is width to spare (`TridentPlace`).
- Lights of the devices, with Cable and devices, as on the web: `DeviceLightsView`, one for each Alto, paints with `DeviceLampLayer` the lights that `RoomStage::lights` places, and the circles that leave a loudspeaker or a DAC that sounds. `InterimMachine_iOS` shows them the `HeldLights` of its Alto when one changes, and they stop while the room is paused. With keyboard, the light of the first drive and its name are on the front of the desk (`DriveUnderTheDesk`). The lamps the real ones had are in the drawing (`DeviceDrawing`, by the `DeviceState` that `RoomStage::showPower` and the packs give): LOAD, READY, CHECK and POWER of a Diablo, and the green READY of a Trident and of a Dover, dark while their Alto is off. `RoomScreensView` tells the stage which Altos are on.
- Sheets of a printer, as on the web: `PrinterSheetsView`, one for each Alto, takes them from the `PrintTrayView` of its card, and opens the menu of its printer.
- Paper of a HyType, as on the web: `HyTypePaperView`, one for each Alto, takes the `HyTypeWork` of each frame that typed, or recovered the sheet of a snapshot, from `InterimMachine_iOS`.
- Lights of the cable, as on the web: `DeviceLightsView` paints that of the transceiver of its Alto with the others. `CableSignalView` paints the thin line inside the cable, on with any packet (`CableLight`).
- Overview, beside Lobby at the top of the right panel of a room, goes back to the overview, with the same Alto focused.
- Pause, at the top of the right panel, stops every Alto of the room, its sound and its cable (`Interim_iOS::pause`), and a `PausedView` says so
  in the middle of what the open panels leave (`PausedSignLayout`), and waits for one to close where it does not fit, as on an iPhone. Its Resume, or the one that takes the place of Pause in the panel, goes on from the same cycle: the `RoomClock`
  of the room leaves out the time it was paused, so no Alto runs to catch up. Nothing held stays pressed, what the keyboard and the mouse do
  while it is paused goes to no Alto, and a command or a pasted text is typed once it goes on. Of a run on the cable of other devices,
  the packets that came meanwhile are lost, as those of a station that was silent. A room paused stays so when the app comes back from the background.

A run is a room of one: its Alto is focused from the start and has its title and its card too, and the panel has no Overview button.

Each Alto of a room with no cable runs on a thread of its own, so each keeps real time on an iPad with a core for it:
`Room::lanes()` (`cpp/InterimShared`) gives each machine off the room's cable a lane of its own and the machines on it
one lane, and `Interim_iOS`, started with `RoomThreads::LANES`, runs a room of two or more Altos with `LaneThreads`
(`cpp/InterimHost`), a `LaneThread` for each lane: its `FrameTimer_iOS`, a serial dispatch queue with a timer, steps the lane 60 times a second through
`LaneTurns`, holding the lane's `LaneLock` of `LaneLocks`. A lane off the cable steps its Alto a frame
at a time; the lane of the room's cable (`two-stations`'s stations) is one `CableLane`: its Altos plugged into the room's
`EthernetHub`, in turns of 1000 microcycles, with one pacer. They take each turn at once, on up to a thread for each Alto and for each core (`AltoThreads`), all
with the priority of the lane's queue, user interactive. A run, and the tests' `RoomThreads::HOST`, run with
`HostTurns`, the `LaneTurns` of every lane in turn at each step of the `CADisplayLink`, with a `NoRoomLock`. The main thread touches an Alto only with the room locked: `LockedMachineFocus`
moves the focus, `LockedRoomPointer` moves the mouse, `RoomInput` hands over the keys, buttons,
motion and pastes, and the print tray's PDF reads the printed pages. An Alto stepped off the main thread paints its
frame where it steps and sends it to the main queue, one on its way at a time, with its speed, activity, halt and
printed pages (`InterimMachine_iOS`).

The app logs what happens to it, one line for each event and never one a second, each after `Interim:`: its version, the
room that starts and from where, how long each Alto took to be ready, the room that turns slow and the one that is back to
real time, an Alto that halts, a snapshot saved, not saved or refused, and the peers of the cable. `cpp/InterimHost/log`
decides the events and their texts, the same as on the web, and `LogSink_iOS` writes them with `os_log`. Only here it also
logs each wait of the main thread for the room's lock of 100 ms or more (`TimedRoomLock`, `cpp/InterimHost`), in which the
screens, the keyboard and the fingers stand still, and, when the room opens and each time either changes, the thermal
state that iOS gives (`nominal`, `fair`, `serious` or `critical`) and whether Low Power Mode is on
(`DeviceConditions_iOS`, `DeviceConditionsText_iOS`), as both slow the processor down. iOS does not tell the processor's
frequency, so `nominal` does not rule out that it went down. To read the log, look at Xcode's console (View, Debug Area,
Activate Console) while the app runs from Xcode, or, with no debugger, connect the iPad to the Mac by cable, open
Console.app, choose the iPad, press Start and search for `Interim:`.

### Where to start

When the app has a snapshot that the room or run names, choosing it asks first where to start, in
`StartChoiceViewController`: from scratch, in a block of its own at the top, or from one of the snapshots, each with its help and the
screen every Alto had as it was saved (`SnapshotScreenImages`), black until it is read, in the background, and the description and author it was saved with, if any. With none it asks nothing and
starts from scratch. It, `SaveSnapshotViewController` and `CreditsViewController` are `LobbyTableViewController`s: dark cards on the beige of the Lobby, under its dark bar, with the clock and the battery light over it. A snapshot that does not open, as it is damaged or carries no room and is of another hardware than today's, stays in the
list, dim, with the reason in red under it, and the others can still be chosen; Back goes to the lobby. Started from
a snapshot, every Alto goes on where it was, with the packs and the PROMs of the snapshot, and Help shows the help of the snapshot above
the room's. The app types nothing for the user. A run on the cable asks for its station number before.

### Setup

Before a room or run starts, Setup shows over it, at the right (`SetupView`, in the right panel, laid out by `SetupLayout`), what the room looks and sounds like. The room is there already, dimmed, with the screens of the snapshot or black (`VeiledRoomView`), and what is
changed in Setup changes in it, but nothing runs nor sounds until START, which Return presses too: `Interim_iOS` opens `RoomOpening::WAITING`, with its clock paused, and `begin` starts it. On an upright iPhone Setup covers the whole page. Back, or Lobby where there was no start to choose, loses what was touched.

It shows the first time, where Skip Setup next time is off, and once for each setup proposed that is not the user's (`RoomSetup::asks`); otherwise the room starts at once. The values are the user's, else the proposed, those of the last demo or Interim's. What a
snapshot proposes and is not the user's is told at the top and marked under each setting (`ProposalMark`), and one button takes it or gives the user's back.

START keeps the values for that room, and as those of the last demo, in the `NSUserDefaults` (`KeptSetups_iOS`), and a snapshot saved carries those of its room. While the room runs, Setup, beside Snapshot at the top of the right panel, opens it again: each change is kept at once and Done returns to the panel. Where the user skips Setup, choosing where
to start has a Setup button too (`SetupViewController`). A snapshot opened as a file follows the same rules, with what is kept of the room it was saved in.

### Your snapshots

Snapshot, at the top of the right panel, takes a snapshot of every Alto of the room at the moment of the tap and then asks for its name in a
`SaveSnapshotViewController`, which proposes the file name of the room or run, the date and the time, as `network-mail-2026-12-23 17.45`; a description and an author may be typed too, and show where the snapshot is chosen, and in Help once it is opened; a name already used gets a number after it, so no snapshot is
ever written over. The room waits, for a moment too short to see, until no packet is on its cable; with a halted Alto
nothing is saved, and a `QuestionViewController` says why. The packs of a run live in memory only, so this is also the way to keep what was
written on them. The snapshots are in the app's Documents, in `Snapshots/rooms/<room>/` or `Snapshots/runs/<run>/`
(`UserSnapshots`), and stay there when the app is updated.

Disks and ROMs, both on, are what else goes in. With Disks off the snapshot has only the sectors that changed in each disk and the checksum
of the disk in the app (`OriginalPacks`, `cpp/InterimPlatform`): much smaller, it opens only in an Interim with those same disks. A disk the app does
not have goes in whole. With ROMs off it opens with the ROMs of the app that opens it. The room, the state of its Altos and the sheets they have printed always go in. When
something is missing or is another one, the snapshot is not opened and the app says which disk or ROMs.

The Files app shows them under On My iPad, Interim (`UIFileSharingEnabled`). The folder button of the lobby, a tap in Files and AirDrop
open any `.snapshot` file (`com.consultar.interim.snapshot`, declared in `Info.plist`) in the room it carries, though the app does not have it, and never copy or delete the file.
With a room open the app asks before it leaves it. A file that is damaged, or saved before snapshots carried their room, is not opened, and a `QuestionViewController` says why.

They are listed under Your snapshots in `StartChoiceViewController`, which then asks where to start also in a room or run with no
snapshots of its own. The ••• menu of each exports it with the share sheet (AirDrop, Files) or deletes it, with no more questions.
A snapshot carries the JSON of its room or run (`RoomFile`), so it goes on in the room it was saved in though a later version of
the app changes it, and a run on the UDP cable at the station number it was saved with, whichever is chosen. One saved before
snapshots carried it opens in today's room, and such a run only with its station number chosen again. The packs are compressed as the snapshot is taken, on the main thread, so a room with a
Trident pack, as the mail room, stops for that long.

## Keyboard

A Bluetooth or USB keyboard types on the Alto's, mapped by `HIDKeyCodes` (`cpp/InterimHost`): the left arrow is ←, the
down arrow LF, F1-F3 the blank keys, F4 LOCK and F5-F9 the keyset. The keys the Alto lacks, as Command, go to iPadOS,
and so do the keys pressed while Command is held, for its shortcuts. When the app stops being active, as on Command-Tab,
every key and mouse button held is released, Command and Option too: iPadOS may not tell the app when they go up.

Command-V pastes: `AltoViewController` sends `paste:` for it, as iPadOS's Edit menu does, and `pasteFromClipboard`
reads the text of its clipboard (a `TextSource`: the general pasteboard of iPadOS, through `PasteboardTextSource`) and
hands it to `PacedInput`, whose `PastedText` types it on the Alto as the web does: only while no key the user pressed
waits or is held, a line break as RETURN, skipping what the Alto keyboard cannot type, up to 16384 keystrokes. An
empty clipboard types nothing.

With none, the bottom panel (270 points: a strip of 14 with its handle and 256 for `KeyboardPanelView`, laid out by `KeyboardPanelLayout`)
has, on a page wider than 700 points (a narrower one captions Paste and Type with that word alone), a row of 52 points with the × at its left, as wide as two keys, Paste right of it, as wide as two and a half, Type half a key right of it, as wide, and RED,
YELLOW and BLUE in the rest, and under
it the Alto's own keyboard (`AltoKeyboardView`, laid out by `AltoKeyboardLayout`): the 61 keys of the Microswitch
keyboard in its five rows, where Xerox's KeyTest draws them for the Alto I: DEL at the right end of the digits, BS right
of ←, LOCK left of the left shift, and the three blank keys at the right end of the rows of TAB, CTRL and LOCK. The keys
keep the width they have without the row, 43.9 points on an 11-inch iPad, and are 36 points tall. The bottom blank key is
SWAT, labelled in red: the Alto OS aborts the running program when it is pressed with left shift, and enters the Swat
debugger with CTRL and left shift too. Abort, in red right of the space bar, holds left shift and SWAT together while a
finger touches it. A key is held while a finger touches it, several at once, as shift and a letter (`AltoKeyTouches`),
and is released when the last finger on it lifts; a finger that slides keeps the key it touched first, as a finger
resting on a real key would. Its keys go through the same `InputPacer` as those of a hardware keyboard. Paste does what
Command-V does. Type shows only for a run with `commands` (see the web's README): captioned by `RunCommandsCaption`, it
types the one command's text and RETURN through the same paste, or offers several as a menu, each by its label with its
text under it, and types the one chosen. The user presses it when the Alto is ready for it: the app never types by
itself.

## Keyset

The left panel (290 points: a strip of 14 with its handle and 276 for the keys) draws the Alto's five-key keyset (`KeysetView`, laid out by
`KeysetLayout`): five tall keys side by side under the × that closes the panel, or five in a row at its right on a narrow page, where the panel lies along the bottom, numbered 0 to 4 from left to right, as UTILIN's bits 8 to 12 number them.
A key is held while a finger touches it, several at once for a chord (`KeysetTouches`), and is released when the last
finger on it lifts. Its keys go through the same `InputPacer` as F5 to F9 of a hardware keyboard, which holds each
change of a keyset key six fields, and of a mouse button twelve, so a quick tap or chord reaches the Alto. They are for fingers
only, as the mouse buttons: a click of the iPad's pointer presses none.

## Mouse

A USB or Bluetooth mouse works the Alto's. Its buttons come from GameController (`HardwareMouse`): the left one is RED,
the middle one YELLOW and the right one BLUE; Option and the left button is YELLOW too, for a mouse with no middle
button, as on the web (`MouseEventButtons`). Its moves come from iPadOS's pointer, which the app never asks to lock: the Alto's mouse follows it by moves of
its own (`PointerMouse`, over the focused Alto's `Pointer`, which `RoomFocus` gives) on all the page, also past the screen's edges and over the panels, and the
pointer is hidden over the screen. Only fingers swipe the panels in from the edges, so a drag
of the mouse from an edge is the Alto's.

The fingers move it too: dragging one on the screen moves the cursor (`TouchMouse`), a tap clicks RED with one finger, BLUE with two and YELLOW with three (`FingerTap` of `cpp/InterimHost`), and the buttons
in the row above the keyboard (`MouseButtonsView`, laid out by `MouseButtonsLayout`), RED, YELLOW and BLUE from left to
right as on the Alto's mouse, hold each button while a finger touches it, several at once (`MouseButtonTouches`), while
another finger drags; a tap while its button is held clicks nothing. RED does not wait for a second tap, so two taps are a double click, and two fingers that
pinch click nothing. iPadOS keeps the tap of three fingers for its editing menu unless the first responder refuses it, as `AltoViewController` does. They are for fingers only: a touch of the iPad's pointer is left to the mouse, which has buttons
of its own. Paste and Lobby take a click of the pointer too, as they press none of the Alto's buttons. The Alto has one mouse:
the USB one goes on from where a finger left the cursor, and is under the pointer again once it reaches an edge.

## Ethernet

A run that says `"ethernet": "udp"` plugs its Alto into a cable made of the Interims of the other iPhones and iPads on
the same local network (the same Wi-Fi), the iPad app on a Mac among them. An iPhone or an iPad cannot broadcast
without the multicast entitlement, which a free (Personal Team) account cannot have, so the app cannot join ContrAlto
2's cable of broadcasts on port 42424 that `./alto-run.sh` joins. Instead `Interim_iOS` plugs the Alto into a
`PeerCable` (`cpp/InterimPlatform`) on a free UDP port, and `BonjourPeers_iOS` advertises that port as the Bonjour
service `_interim-alto._udp`, under the device's model and a UUID, a name no other cable has, so Bonjour has none to
rename. It browses the others, resolves each to an IPv4 address on every network interface Bonjour finds it on and joins
it to the cable, and lets go of the ones that leave the last interface; its own service never joins. The cable sends each of the Alto's packets to every peer, one
unicast datagram each, in the frame ContrAlto 2 uses (a length word, then the words, big-endian), and delivers what
comes in before each frame, as every station on the coaxial cable hears every packet. It needs no server and no hub.
When the cable cannot send a packet to a peer, that peer loses the packet, the others still get it, and
`PeerCableLog` (`cpp/InterimPlatform`) logs it once, as `Interim: could not send a packet to <peer>`, until the peer joins
or leaves; it also logs the peers that join and leave.
Each Alto on the cable needs its own Ethernet host address, its station number. So when a run on the cable starts,
`SceneDelegate` asks for it with a `HostAddressAlert`: one field on the number pad, in octal, with the address
`HostAddressProposal` (`cpp/InterimHost/session`) proposes, the run's own `hostAddress` or, for a run on the default 42B, one
from 1 to 375B a `DeviceRandomSource` draws. Start stays off while the field is not an address from 1 to 375B, and the
question then says why in the words that refuse such a `hostAddress` in a run file (`HostAddress`, `cpp/InterimShared`). The run starts on the
address chosen (`Run::onHostAddress`); Cancel leaves the list as it was. A run with no cable asks for nothing.

To try the cable: run **Ethernet cable (diag)** (`runs/cable-diag.json`, under All) on an iPhone and an iPad
on the same Wi-Fi, and allow the local network on both. Keep the station number each one proposes, or type another, as
long as they differ. On both Altos type `Ftp`. On one, at the `*` of FTP User, type the other's number and `#` (as
`102#`): it answers `< Alto Pup Ftp Server`. `Retrieve DIAG.CM` and RETURN brings DIAG.CM over the cable. There is no
name lookup server on the cable yet, so type numbers, not names.

The first such run asks for the local network, with the words of `NSLocalNetworkUsageDescription` in `iOS/Info.plist`,
which also declares the service in `NSBonjourServices`; the app adds that file to the Info.plist Xcode generates. Until
the user allows it the cable finds no peers and its packets are lost, as on a cable with no other station; Settings >
Privacy & Security > Local Network turns it on later. The simulator does not ask.

## Layout

- `Interim/`: the app. `SceneDelegate` shows `RunListViewController`, a card (`LobbyCard`, `cpp/InterimHost`) for each run of a `RunCatalogue`
  (`cpp/InterimShared`) and room a `LobbySelection` shows, on beige under an opaque bar, and, when one is chosen,
  starts it, after a `HostAddressAlert` asks for the station number of a run on the cable; as the `AltoViewControllerDelegate`
  it switches it off and shows the lobby again when Lobby is confirmed, and saves the room in its `UserSnapshots` (`cpp/InterimPlatform`) under the name, and with the contents, a `SaveSnapshotViewController` asks for. Of a room or run with snapshots, its own or the user's (a run is a `RunRoom` of `cpp/InterimHost`) it pushes `StartChoiceViewController`, which shows the `OfferedSnapshots`
  (`cpp/InterimPlatform`) of the room, and starts `Interim_iOS` with the `RoomStart` (Strategy) chosen, `StartFromScratch` or `StartFromSnapshot`, waiting for the START of Setup where its `RoomSetup` asks; the controller, the `PointerMouse` and the `RoomScreensView`
  share the `Interim_iOS` whose input, pointer and `RoomStage` they use (Counted Pointer), so it goes with the last of them. The lobby shows the rooms of a `RoomCatalogue`
  (`cpp/InterimHost`) first, and Credits in its bar pushes `CreditsViewController`, the `Credits` of `cpp/InterimHost` and under them its `Origins`, where each pack and PROM comes from: each
  opens its site in the browser. The app icon at the left of its bar opens `resources/help/about-interim.html`,
  what Interim is, its version, stamped by Bundle runs with the day and the commit, and doors to the other three. Above the rooms, A museum you can use opens `resources/help/about.html`, what the Alto was and what was made
  with it, on a `HelpPageViewController` with the look of the Encyclopedia. `Interim_iOS` takes the chosen room, or the chosen run as a `Room` of one
  (`cpp/InterimShared`), is the Facade of its `RunningRoom` (`cpp/InterimHost`), whose `RoomStage`, input and pointer it gives and, through the `RoomRunner` (Strategy) it chooses for the room, `HostTurns` at each
  step of the `CADisplayLink` in `SceneDelegate` or `LaneThreads` on a thread for each lane (Rooms), steps one `InterimMachine_iOS` for
  each machine of the room: the `RunningMachine` and `InterimSessionHost` that runs the `RunSession` (`cpp/InterimPlatform`) of the machine's
  `Run` with its PROMs and cable, and keeps its `AltoScreenView`, its `AltoTitleView` and its `AltoCardView`; `Interim_iOS` is the `MillisClock`
  they ask the time, shows the machine its `RoomStage` focuses, and gives the host's audio output and `RoomInput` to the Alto its
  `RoomFocus` focuses. `AltoScreenImage` paints an `AltoScreen` as a `UIImage`, `AltoScreenView` shows it,
  `AltoViewController` places the `RoomScreensView` of every Alto's screen, whose
  changes of focus `SceneDelegate` follows, in the page its `EdgePanelsController` leaves free, and the `HelpView`s of the description and the help in the
  right panel, and hands
  the key presses to `RoomInput`, `BonjourPeers_iOS` joins the `PeerCable` of a run on the cable to the other
  Interims Bonjour finds, and `InterimBundle` finds the PROMs (`InstalledPROMs`: those of Xerox in `proms/`, those that a run names with `roms` in `roms/`), the runs and their restricted resources in the app.
- `Interim/Assets.xcassets`: the app's icon, `AppIcon`, one 1024 by 1024 PNG that Xcode scales to each size, and
  the icon of the run list's bar, `TitleIcon`, both painted by `./build-icons.sh`.
- `Interim/LooseAlto.png`: the Alto of the rooms and Interim on a white page, 768 by 1024 pixels, painted by
  `./build-splash.sh`, which `LooseAltoScreen.storyboard` fits in the page, white around it, while the app launches.
  iOS may keep the launch screen and the asset catalog of an earlier build after an update, so the image is a file of
  its own, out of the catalog, and a change of the drawing gives new names to the image and to the storyboard. iOS
  allows a launch screen 25 MB in memory, at four bytes a pixel.
- `InterimTests/`: XCTest tests, run inside the app.
