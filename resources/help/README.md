# Help texts

How to do the demo of each room (`rooms/`) and each run (`runs/`), from start to end. Each text has the name of its JSON
file. `using-interim.html` is the general help of the apps: the keyboard, the mouse, the fingers and the rest that every room
shares. The lobby shows it, and the panel of every room, under Using Interim. `about.html` is the museum, the page on the
Alto and what was made with it that the lobby opens. `encyclopedia.html` is the list of the entries of the Encyclopedia, and `encyclopedia/` has them (see
"The Encyclopedia"). `about-interim.html` is what the icon of the lobby opens: what Interim is, its version, its licence and
the doors to the rest. `shared/` has the sections that several texts
include. We write them, so they are in git.

A text has two parts, in this order, which the panel of a room shows apart:

```
<section class="description">
  <p>…</p>
  <details data-include="history-bravo"></details>
</section>
<details data-include="disks"></details>
<ol>…</ol>
```

- **Description**, in the `<section class="description">` that every text starts with: what the demo is, who is in the room, what will happen, the link to its entry of
  the Encyclopedia and to the recipe of its disks, and, folded, its history and the rest to read.
- **Help**, all that follows: how to use it. The disks, the steps, what to do once it runs and the traps of each.

A text is a fragment of HTML with every tag closed. `HelpText` (`cpp/InterimHost/help/`) turns it into what the web page and
the iOS app show.

| Markup | Meaning |
|---|---|
| `<li data-machine="1">` | A step on the second Alto of the room. The host puts the Alto's label before the step's `<h3>`. A run has only machine 0, and need not say it |
| `<li data-machine="1" data-turn="Sign in.">` | The first step of a turn of a room, and the sentence that says what that Alto does then. See "The turns of a room" |
| `<li data-skipped="time-server">` | A step already done in the snapshots listed, by the names of their files without `.snapshot`. See "The help of a snapshot" |
| `<li data-only="griffin-three-altos">` | A step written only for the snapshots listed: a start from scratch does not have it |
| `<li data-machine="1" data-turn-left="Draw.">` | The first step of a turn only from a snapshot, as the one that opens it from scratch is already done |
| `<code class="type">Ftp</code>` | A button that types the text and RETURN on the Alto of the step. In Smalltalk-72 the text ends with a backquote, Shift+LF, which runs the line, and then the button types no RETURN |
| `<code>Hello.bravo</code>` | A text that no button types |
| `<p class="see">` | What must be on the screen before the next step |
| `<samp>`, `<kbd>` | A text on the Alto's screen, a key |
| `<b class="red">`, `<b class="yellow">`, `<b class="blue">` | A mouse button |
| `<details data-include="bravo"></details>` | `shared/bravo.html`, folded |
| `<figure data-include="st76-pane"></figure>` | `shared/st76-pane.html`, always open |
| `<div data-include="keyboard"></div>` | `shared/keyboard.html`, the Alto's keyboard with the key of today for each one: in the general help and in that of `keytest` |
| `class="onlyWeb"`, `class="onlyIOS"` | What only one of the apps shows (`interim.css`) |
| `<a class="demo" href="room.html?room=runs/keytest.json" target="_blank">` | Opens a demo: the web in another tab, the iOS app in place of the room, after asking |
| `<a class="entry" href="encyclopedia.html?entry=pygmalion">` | Opens an entry of the Encyclopedia, or its list without `?entry`. In the help of a room or a run it takes `target="_blank"`: the web opens it in another tab, the iOS app over the room, which keeps running |
| `<a class="door" href="#credits">` | Leads to another part of the lobby, only in `about-interim.html`: `museum.html`, `#lobbyHelp` or `#credits` |
| `<a href="https://..." target="_blank" rel="noopener">` | Opens a site: the web in another tab, the iOS app in the browser. Only https |

Description starts with the `description` of the JSON, the short sentence of the card in the lobby, so the text does not repeat it. Help starts with `disks`,
how to fetch the disks, and the sections that the steps need, and goes straight to the steps. A demo that needs a disk no script fetches
includes a section that says how to make it, as `ivy-pack` does.

Interim is also a museum of the Alto's software: every description ends with the history of what it shows, one or more of
`shared/history-*.html`, folded. Each is a few sentences and its links: Wikipedia first, then who made it, a video of the time or
the manual. Say only what the sources linked say.

A history also says when its programs were made, in `<ul class="years">`, each line with what its years rest on: written in the
program (its banner or its title), the date of its file (the creation date, which the Alto keeps when it copies a file, so it is
that of this version and the first one can be older) or the date of its manual. Leave out a year with none of them, and the dates of
the packs that a script of ours makes: 1 January 1980.

`about.html`, the museum, has the look of the Encyclopedia (`encyclopedia.css`). Its sections list in `<ul class="inventions">` what was invented on the Alto, one piece each: its
name in an `<h3>` with a link to the source, who, when and, where a run shows it, its demo. If something came before, the piece says so. A demo link opens a run, not a room,
as the iOS app only opens those. A piece can have, before its text, a picture of `resources/screenshots/`, `src="screenshots/bravo.png"` with its size and an `alt`; "Bundle runs"
copies to the iOS app the ones it names. `<ul class="legacy">` lists what came of it later, on other computers, one line each with a link to its source.

`shared/version.html` is the version of both apps, that of the iOS project. `tools/stamp-version.sh` adds to it, in the page and in the
bundle, the day and the commit of the build, and `changed` when the files built were not those of the commit.

A drawing of a help is an SVG of ours, never a screenshot. The museum and the entries of the Encyclopedia do have pictures.

The commands of an Alto that no step types show by themselves, under More commands, at the end of its help (`MoreCommands`), so a text does not list them again: it includes
`card-commands`, and its list only explains the programs that need it, with no button. The buttons are for the numbered steps.

In a room with a cable, the `commands` of each Alto in the room's JSON are what the steps type on it (`class="type"`), in their
order, and its `help` says what it does in the demo. A new step needs its command there.

## The turns of a room

A turn is what one Alto does before you go to another one. The panel of a room shows its turns, each a button with the name of its Alto and the
sentence of its `data-turn`; the steps are in the card of that Alto, with a button for the next turn (`HelpTurns`). So:

- The first step has a `data-turn`, and so does each step on another Alto than the step before, and no other. The steps between are of the same Alto.
- The sentence has a few words and no markup, as "Install it and start it." The name of the Alto is on its button, so the sentence does not say it.
- Turns and steps are only to start the demo, with the commands that most people do not know. What is private to one Alto is written once, in its steps.
- Once it runs, do not list the moves of a game or how to write a letter step by step. After the `</ol>` one or two short paragraphs say it, under a title such as
  `<h3>Now write to Adele</h3>`: the keys, the mouse buttons and the traps, these folded in a `<details>` if they are long. They say on which Alto, as they show in the panel
  of the room, and have no `class="type"`: only a step knows its Alto.

A run has one Alto and no turns: the panel shows its whole text, and the card of the Alto its first numbered steps that are not folded (`MainSteps`), with the commands that they do not type under them. So the `<ol>` with the steps of the demo goes first.

## The help of a snapshot

A demo can start from a snapshot of its own (`snapshots`, in its JSON) or from one of the user. The text is one, and its marks say what is left (`StepsLeft`):

- From scratch, all the steps but those of `data-only`.
- From a snapshot of the demo, the steps that do not list it in `data-skipped`. The others are folded under them, in The other steps of the demo, only to read: their
  commands have no button, and More commands does not offer them. The card of an Alto leaves out its `help`, which tells the start from scratch.
- From a snapshot that no `data-skipped` lists, as one of the user, the whole text is folded, under How to do it from scratch.

`data-skipped` and `data-only` go first in the `<li>`, before `data-machine`. The steps that are left are numbered again from 1, so a text names no step by its number. A new
snapshot needs its marks, its `name`, up to 24 characters, which goes under the title of its Altos, and its line in the table of `HelpTextsTest`. Its `help` in the JSON says
where it is, and not the steps: they follow it, with their buttons.

## The Encyclopedia

A help says how to do a demo, and its history says in a few sentences where the program comes from. The Encyclopedia tells the
long story of a program, to read with or without an Alto at hand: what it was, what was new in it, what came of it, how it was lost and found.
Not every program has one: only those that brought something new, had descendants or have a story of their own.

The list has a part for each kind of entry, under an `<h2 class="kind">`: Programs, Hardware and People. The entry of a piece of hardware is also linked at the end of its part of `using-interim.html`, the one that touching it opens. `people.html` is one page for the people whom our texts
name, in `<ul class="people">`: an `<li>` each, with an id, the name in an `<h3>` and two or three sentences on what they did, with a link to where it is told or can
be tried. What we are not sure of is asked, or marked as a guess of ours (“here we speculate”), after the facts and apart from them. Who has a story that goes across several programs has an entry too, listed after it (`kay.html`): what a program's entry
tells is linked, not told again, and its pictures can be those of the demos, in `screenshots/`.

An entry is `encyclopedia/<name>.html`, a fragment as the other texts, in the look of `encyclopedia.css`, which the web and the iOS app
share. To write one:

1. Write the text, with a `<h1>`, sections, and the demo of what it tells. It includes no shared section. The web repeats in the header the demo link of its `.hero`, if it has one.
2. Put its pictures in `encyclopedia/pictures/`, PNG or JPEG, and show each with
   `<img src="encyclopedia/pictures/x.png" width="998" height="746" alt="..."/>`: its size, so that the text does not jump, and what it shows. Under it, say where it comes from.
3. Add it to `encyclopedia.html`, the list.
4. Say `"entry": "<name>"` in the JSON of each run and room it is about, so that their cards lead to it, and link it in their descriptions.
5. Leave in the history the years, what of the program is ours and a couple of sentences: the story is told once, in the entry.

Say only what a source says, and link it. A quote is word for word, with its page. `HelpTextsTest` checks that the list, the entries, the
pictures, the cards and the helps agree.

The pictures of Pygmalion are of Interim's screen (`6-minus-1`, `6-times-120`, `720`, `double-taught`, `double-of-21`) and of the pages 44, 89, 100, 177 and 209 of
David Canfield Smith's thesis, [Pygmalion: A Creative Programming Environment](https://books.google.com/books?id=58U-AAAAIAAJ), of 1975.

Those of Gypsy are of Interim's screen (`gypsy-out-of-place`, `gypsy-cut`, `gypsy-pasted`, `gypsy-word`), of a sheet of its printer (`gypsy-sheet`) and of page 3
of its manual (`gypsy-manual-3`), [Gypsy: The Ginn Typescript System](https://archive.org/details/bitsavers_xeroxaltomnTypescriptSystemApr75_537724), of April 1975.

Those of Bravo are of Interim's screen: `bravo-manual`, `bravo-letter`, `bravo-edit` and `bravo-replay` of the run `bravo`, `bravo-memo-screen` of the room
`network-bravo-print`, with a memo of ours, `bravo-memo-sheet` of the Dover of that room, and `bravo-x-ruler` of `bravox`.

Those of Smalltalk are of Interim's screen: `smalltalk-72-spiral` and `smalltalk-72-box` of the run `animation`, `smalltalk-76-dragon`, `jobs-outlined-rectangle`
and `jobs-outlined-text` of `xmsmall`, `smalltalk-balloon` and `smalltalk-elf` of `st76`, whose disk has the two drawings, and `smalltalk-80-spiral` of `st80-maststlk`.

## When something new lands

The general texts are part of the change that makes them old. Look at them when it brings:

| What is new | Where it is told |
|---|---|
| A control, a gesture or something that the apps do | `using-interim.html`, under the class of the app that has it |
| A program that shows something first made, or grown, on the Alto | `about.html`, in one piece of its section, with its source, its demo and its picture |
| A program with a long story to tell | An entry of the Encyclopedia, once it is written |
| A name that our texts did not have | Its lines in `encyclopedia/people.html` |
| A program that is not as it was kept | Its history. `about.html` says it of all of them |
| A demo of a program that has a recipe in [`recoveries`](../../recoveries/README.md) | A link to the recipe in its description, at the end of its history or, when others share the history, above it. The recipe names the demo |
| A pack | `Origins.cpp`. `Credits.cpp` changes only with a new site |
| A part of the lobby that `about-interim.html` should lead to | `about-interim.html` |

The general texts give no counts and no lists of demos, which grow old with each new one: the lobby shows them. `HelpTextsTest` fails when the
general help leaves out a button of the web pages, or names a control that neither app has.
