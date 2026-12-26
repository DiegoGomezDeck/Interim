# Help texts

How to do the demo of each room (`rooms/`) and each run (`runs/`), from start to end. Each text has the name of its JSON
file. `using-interim.html` is the general help of the apps: the keyboard, the mouse, the fingers and the rest that every room
shares. The lobby shows it, and the panel of every room, under Using Interim. `about.html` is the text of the lobby on the
Alto and what was made with it. `about-interim.html` is what the icon of the lobby opens: what Interim is, its version, its licence and
the doors to the rest. `shared/` has the sections that several texts
include. We write them, so they are in git.

A text is a fragment of HTML with every tag closed. `HelpText` (`cpp/InterimHost/help/`) turns it into what the web page and
the iOS app show.

| Markup | Meaning |
|---|---|
| `<li data-machine="1">` | A step on the second Alto of the room. The host puts the Alto's label before the step's `<h3>`. A run has only machine 0, and need not say it |
| `<code class="type">Ftp</code>` | A button that types the text and RETURN on the Alto of the step. In Smalltalk-72 the text ends with a backquote, Shift+LF, which runs the line |
| `<code>Hello.bravo</code>` | A text that no button types |
| `<p class="see">` | What must be on the screen before the next step |
| `<samp>`, `<kbd>` | A text on the Alto's screen, a key |
| `<b class="red">`, `<b class="yellow">`, `<b class="blue">` | A mouse button |
| `<details data-include="bravo"></details>` | `shared/bravo.html`, folded |
| `<figure data-include="st76-pane"></figure>` | `shared/st76-pane.html`, always open |
| `<div data-include="keyboard"></div>` | `shared/keyboard.html`, the Alto's keyboard with the key of today for each one: in the general help and in that of `keytest` |
| `class="onlyWeb"`, `class="onlyIOS"` | What only one of the apps shows (`interim.css`) |
| `<a class="demo" href="room.html?room=runs/keytest.json" target="_blank">` | Opens a demo: the web in another tab, the iOS app in place of the room, after asking |
| `<a class="door" href="#credits">` | Leads to another part of the lobby, only in `about-interim.html`: `#about`, `#lobbyHelp` or `#credits` |
| `<a href="https://..." target="_blank" rel="noopener">` | Opens a site: the web in another tab, the iOS app in the browser. Only https |

The page shows the `description` of the JSON above the text, so the text does not repeat it. Every text includes `disks`,
how to fetch the disks, before its steps. A demo that needs a disk no script fetches
includes a section that says how to make it, as `ivy-pack` does.

Interim is also a museum of the Alto's software: every text ends with the history of what it shows, one or more of
`shared/history-*.html`, folded. Each is a few sentences and its links: Wikipedia first, then who made it, a video of the time or
the manual. Say only what the sources linked say.

A history also says when its programs were made, in `<ul class="years">`, each line with what its years rest on: written in the
program (its banner or its title), the date of its file (the creation date, which the Alto keeps when it copies a file, so it is
that of this version and the first one can be older) or the date of its manual. Leave out a year with none of them, and the dates of
the packs that a script of ours makes: 1 January 1980.

`about.html`, the text of the lobby, lists in `<ul class="inventions">` what was invented on the Alto, one line each: who, when, a link
to the source and, where a run shows it, its demo. If something came before, the line says so. A demo link opens a run, not a room,
as the iOS app only opens those.

`shared/version.html` is the version of both apps, that of the iOS project. `tools/stamp-version.sh` adds to it, in the page and in the
bundle, the day and the commit of the build, and `changed` when the files built were not those of the commit.

A drawing is an SVG of ours, never a screenshot, which would show Xerox software.

The card of each Alto lists its commands, so a text does not list them again: it includes `card-commands`, and its list only
explains the programs that need it, with no button. The buttons are for the numbered steps.

In a room with a cable, the `commands` of each Alto in the room's JSON are what the steps type on it (`class="type"`), in their
order, and its `help` says what it does in the demo. A new step needs its command there.

## When something new lands

The general texts are part of the change that makes them old. Look at them when it brings:

| What is new | Where it is told |
|---|---|
| A control, a gesture or something that the apps do | `using-interim.html`, under the class of the app that has it |
| A program that shows something first made, or grown, on the Alto | `about.html`, in one line with its source and its demo |
| A program that is not as it was kept | Its history. `about.html` says it of all of them |
| A pack | `Origins.cpp`. `Credits.cpp` changes only with a new site |
| A part of the lobby that `about-interim.html` should lead to | `about-interim.html` |

The general texts give no counts and no lists of demos, which grow old with each new one: the lobby shows them. `HelpTextsTest` fails when the
general help leaves out a button of the web pages, or names a control that neither app has.
