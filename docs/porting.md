# Porting Interim

How to bring Interim to a new computer or toolkit. It says only what a port has already checked, so it is short: today, one Alto in one window, as
the [Java desktop](../java/InterimJavaDesktop) does.

- [What you get and what you write](#what-you-get-and-what-you-write)
- [Open an Alto](#open-an-alto)
- [Show it](#show-it)
- [Keyboard and mouse](#keyboard-and-mouse)
- [Sound](#sound)
- [What you may keep](#what-you-may-keep)
- [Traps](#traps)

## What you get and what you write

The emulator, the runs and the session of an Alto are shared: `cpp/Interim`, `cpp/InterimShared` and `cpp/InterimHost`. A port subclasses these:

| Class | What the port writes |
|---|---|
| `InterimMachine` | How to show a frame, the speed, the activity, a halt, the power and a printed sheet |
| `MillisClock` | The time in milliseconds |
| `DiskPack` | Reading and writing the words of a disk image; `DiabloPackLayout` and `TridentPackLayout` say where each word is |
| `PackOpener` | Opening a Diablo image, a Trident image and a blank Trident pack, and keeping them while the session lives |
| `PROMImages` | Reading the ROM files |
| `RoomLock` | The lock of your platform |

## Open an Alto

In this order:

1. Create your `InterimMachine` with its clock.
2. `RunAssembly::sessionOf(run, proms, machine)` builds the Alto that the run describes.
3. `RunAssembly::loadPacksOf(run, folder, opener, session)` puts each disk that the run names into its drive, Diablo or Trident. Your `PackOpener` opens the files. A Trident image may be compressed with gzip under its own name: look at its first two bytes, 0x1F and 0x8B.
4. `RunAssembly::plugDevicesOf(run, session)` plugs the sound and the printer.
5. `RunAssembly::holdBootKeysOf(run, session)` holds down the keys with which the run boots.
6. `RunAssembly::startFromScratch(run, session)` leaves the Alto off when it waits for its power button.

## Show it

The view needs `session.screen()`, so it can only be made once the session exists. Your machine takes its view later, and then:

1. Create the view and hand it to your machine.
2. Call `machine.showWhatItStartsWith(session)`. It calls `showPower`, and `showSheet` for each sheet already printed.
3. About 60 times a second, call `input.handOverMotion()` and then `session.step()`. The step runs the Alto up to the present and calls your `showFrame`.

`InterimMachine` does not call `showPower` when your button turns the Alto off or on: do it after `session.powerOff()` or `session.powerOn()`.

## Keyboard and mouse

`RoomInput` turns the events of your toolkit into those of the Alto. It gives them to the Alto that a `RoomFocus` says; with a single Alto, that is a `SingleMachineFocus`:

1. Create a `SingleMachineFocus` with your session and the audio sink of [Sound](#sound).
2. Create the `RoomInput` with that focus and your `RoomLock`.
3. Give it the keys by their HID usage, by position on the keyboard and not by letter, with `keyDown` and `keyUp`. When they return false, the key is not for the Alto.
4. Give it the distance the mouse moved with `mouseMoved`.
5. Give it the buttons with `buttonDown` and `buttonUp`: 0 is the main button, 1 the middle one and 2 the secondary one. The main one with Option held is the yellow button of the Alto, until it is released, though Option goes up first. Other numbers do nothing, so you can pass those of your toolkit, shifted to start at 0.
6. When the window loses the focus, call `releaseAll`.

## Sound

1. Open a sound device only when `run.hasSound()`, unless you want the sound of the hardware too. If there is none, or it does not open, use a `NoAudioSink` and tell the user why: the Alto runs the same, silent.
2. Create a `ResamplingAudioSink` with the frames per second of your device, and give it to the `SingleMachineFocus` or the `RoomFocus`, not to the session: the focus connects it to the Alto that is heard. In a room, to hear them all, create a `RoomSpeakers` instead, connect each session to its `speakerOf(alto)`, and give the `RoomFocus` or the `RunningRoom` no speaker.
3. Call `nextLevel()` once for each frame of the device. The device sets the pace, on its own thread, in blocks.
4. The Alto writes its samples from the thread that steps the session, so put `writeSample` and the rendering of each block behind one lock. `LockedAudioSink` does it in C++; Babel does not convert it, so in Java you write yours.
5. A level is the sample of the Alto less 0100000, divided by 32768. In a device of signed 16-bit samples, multiply it by 32768 and you have the exact sample.

For the sound of the hardware, its fans, disks, HyType and Dover, create a `RoomHardwareSound` with the number of Altos and the same rate, connect each session to its `noisesOf(alto)` with `connectNoises`, and give your device the levels of a `SoundMixer` over the two. `LockedHardwareSound` is its lock in C++. Tell both which Alto has the focus, as it sounds a little louder.

When the Alto writes no more, `nextLevel()` repeats its last sample. When the Alto falls behind or gets ahead, `ResamplingAudioSink` catches up by itself.

## What you may keep

What `showSpeed` and `showActivity` receive is valid during the call. To show it later, copy the numbers or make an `ActivityReport`, which is a copy.

`showSpeed` comes once a second, so it may write text. `showFrame` and `showActivity` come in every frame: in a language with a garbage collector, make no objects there.

## Traps

- A `RoomFocus` of several Altos starts with none focused: until `focus` is called, everything typed goes nowhere, and no error says so.
- Without `handOverMotion()`, the mouse does not move.
- If the session steps in another thread than the one of the events, the step has to take the same `RoomLock` as `RoomInput`. In the Java desktop both run in the event thread.
- `mouseMoved` and `handOverMotion` have to run in the same thread: they take no lock between them.
