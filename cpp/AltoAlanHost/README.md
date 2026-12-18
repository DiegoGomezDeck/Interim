# AltoAlanHost

Native C++ every host shares: the web page (`Emscripten/`), the iPad app and a Java host to come. It runs an `AltoII`
at real time, measures its speed, takes its screen to RGBA pixels, its sound to an audio output's levels and its
activity to a panel, with no browser, UIKit or Java API: what is particular to a platform stays in its host
(`Emscripten/AltoAlanEmscripten/AltoAlanEmscripten/` for the browser).
Babel converts only `cpp/AltoAlan`, so it never sees this folder.

- Screen: `AltoScreen` (interface), `FrameBufferScreen` (its Adapter over the core's `FrameBuffer`), `ScreenRGBA`.
- Running: `AltoIIRunner` (the cycles of a frame; halts at what is not emulated yet), `RealTimePacer` (the cycles a
  real Alto runs in the time since the previous frame).
- Runs: `SystemName` and `AltoSystem` (`AltoISystem`, `AltoIIXMSystem`: the Alto a run names, with its PROMs, system
  type and main memory), `ControlRAMSize` (`1K` or `3K`, as a run names it).
- Speed: `Speed`, `SpeedMeter`, `SpeedText`.
- Sound: `StampedSample`, `AudioSampleQueue`, `PlaybackClock`, `ResamplingAudioSink`.
- Activity: `AltoIIActivity`, `DiabloLights`, `ActivityJSON`.

Used by `cpp/AltoAlanTests` (its tests are in `src/host/`) and by the Emscripten host. The folder is flat, and so is its
include root (`-I cpp/AltoAlanHost`): `#include "AltoIIRunner.hpp"`.
