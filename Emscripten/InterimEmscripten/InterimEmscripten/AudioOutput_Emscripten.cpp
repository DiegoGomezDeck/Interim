#include "AudioOutput_Emscripten.hpp"

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>

#include <string>

using emscripten::EM_VAL;
using emscripten::val;


static const int         MONO       = 1;
static const int         NO_INPUT   = 0;
static const char* const GESTURES[] = { "pointerdown", "keydown" };

extern "C" const float* AudioOutput_Emscripten_render(AudioOutput_Emscripten* output, int frames);

extern "C" EMSCRIPTEN_KEEPALIVE const float* AudioOutput_Emscripten_render(AudioOutput_Emscripten* output, int frames) {
  return output->render(frames);
}

EM_JS_DEPS(AudioOutput_Emscripten, "$Emval");

EM_JS(EM_VAL, AudioOutput_Emscripten_renderer, (AudioOutput_Emscripten* output), {
  return Emval.toHandle(event => {
    const channel = event.outputBuffer.getChannelData(0);
    const block   = _AudioOutput_Emscripten_render(output, channel.length) / Float32Array.BYTES_PER_ELEMENT;
    channel.set(HEAPF32.subarray(block, block + channel.length));
  });
});

EM_JS(EM_VAL, AudioOutput_Emscripten_resumer, (EM_VAL context), {
  const audio = Emval.toValue(context);
  return Emval.toHandle(() => audio.resume().catch(() => {}));
});

AudioOutput_Emscripten::AudioOutput_Emscripten(int altos) :
  _context(val::global("AudioContext").new_()),
  _speakers(altos, _context["sampleRate"].as<int>()),
  _hardwareSound(altos, _context["sampleRate"].as<int>()),
  _mixer({ &_speakers, &_hardwareSound }),
  _block((size_t) BLOCK_FRAMES),
  _processor(_context.call<val>("createScriptProcessor", BLOCK_FRAMES, NO_INPUT, MONO)),
  _resume(val::take_ownership(AudioOutput_Emscripten_resumer(_context.as_handle())))
{
  _processor.set("onaudioprocess", val::take_ownership(AudioOutput_Emscripten_renderer(this)));
  _processor.call<val>("connect", _context["destination"]);
  listenForGestures("addEventListener");
}

AudioOutput_Emscripten::~AudioOutput_Emscripten() {
  listenForGestures("removeEventListener");
  _processor.set("onaudioprocess", val::null());
  _processor.call<void>("disconnect");
  _context.call<val>("close");
}

void AudioOutput_Emscripten::listenForGestures(const char* method) const {
  for (const char* gesture : GESTURES) {
    val::global("document").call<void>(method, std::string(gesture), _resume);
  }
}

AudioSink* AudioOutput_Emscripten::speakerOf(int alto) const {
  return _speakers.speakerOf(alto);
}

RoomHardwareSound* AudioOutput_Emscripten::hardwareSound() {
  return &_hardwareSound;
}

void AudioOutput_Emscripten::focus(int alto) {
  _speakers.focus(alto);
  _hardwareSound.focus(alto);
}

const float* AudioOutput_Emscripten::render(int frames) {
  _block.resize((size_t) frames);
  for (float& level : _block) {
    level = _mixer.nextLevel();
  }
  return _block.data();
}
