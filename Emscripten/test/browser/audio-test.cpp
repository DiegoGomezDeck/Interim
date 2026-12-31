#include "AudioOutput_Emscripten.hpp"
#include "TestReport.hpp"
#include "timing/AltoTiming.hpp"

#include <emscripten/em_js.h>
#include <emscripten/val.h>

#include <cmath>
#include <string>

using emscripten::val;


static const int            ONE_ALTO               = 1;
static const unsigned short HALF_UP                = 0140000;
static const unsigned short HALF_DOWN              = 0040000;
static const long long      TEN_MILLISECOND_CYCLES = AltoTiming::CYCLES_PER_SECOND / 100;

EM_JS(void, recordAudioNodes, (), {
  window.interimAudio = { processors: [], connections: [], resumes: 0, closes: 0 };
  const createScriptProcessor = AudioContext.prototype.createScriptProcessor;
  AudioContext.prototype.createScriptProcessor = function(...parameters) {
    const processor = createScriptProcessor.apply(this, parameters);
    window.interimAudio.processors.push(processor);
    return processor;
  };
  const connect = AudioNode.prototype.connect;
  AudioNode.prototype.connect = function(destination, ...rest) {
    window.interimAudio.connections.push(destination === this.context.destination ? 'destination' : 'node');
    return connect.call(this, destination, ...rest);
  };
  const resume = AudioContext.prototype.resume;
  AudioContext.prototype.resume = function() {
    window.interimAudio.resumes++;
    return resume.call(this);
  };
  const close = AudioContext.prototype.close;
  AudioContext.prototype.close = function() {
    window.interimAudio.closes++;
    return close.call(this);
  };
});

static val recorded() {
  return val::global("interimAudio");
}

static val lastProcessor() {
  val processors = recorded()["processors"];
  return processors[processors["length"].as<int>() - 1];
}

static val process(val processor) {
  val context = processor["context"];
  val buffer  = context.call<val>("createBuffer", 1, processor["bufferSize"], context["sampleRate"]);
  val event   = val::object();
  event.set("outputBuffer", buffer);
  processor["onaudioprocess"](event);
  return buffer.call<val>("getChannelData", 0);
}

static int framesAtLevel(val channel, float level) {
  int frames = 0;
  for (int frame = 0; frame < channel["length"].as<int>(); frame++) {
    frames += channel[frame].as<float>() == level ? 1 : 0;
  }
  return frames;
}

static void checkProcessor() {
  AudioOutput_Emscripten output(ONE_ALTO);
  val                    processor = lastProcessor();
  const int              frames    = processor["bufferSize"].as<int>();
  const std::string      connected = recorded()["connections"].call<std::string>("join", std::string(","));
  TestReport::check("AudioOutput_Emscripten plays through a ScriptProcessorNode of 2048 frames", frames == AudioOutput_Emscripten::BLOCK_FRAMES, std::to_string(frames));
  TestReport::check("AudioOutput_Emscripten connects its ScriptProcessorNode to its AudioContext's destination", connected == "destination", connected);
}

static void checkSilence() {
  AudioOutput_Emscripten output(ONE_ALTO);
  val                    channel = process(lastProcessor());
  const int              silent  = framesAtLevel(channel, 0.0f);
  TestReport::check("AudioOutput_Emscripten plays silence before the Alto writes a sample", silent == AudioOutput_Emscripten::BLOCK_FRAMES, std::to_string(silent));
}

static void checkSamples() {
  AudioOutput_Emscripten output(ONE_ALTO);
  output.speakerOf(0)->writeSample(0, HALF_UP);
  output.speakerOf(0)->writeSample(TEN_MILLISECOND_CYCLES, HALF_DOWN);
  val       processor  = lastProcessor();
  const int rate       = processor["context"]["sampleRate"].as<int>();
  const int held       = (int) std::ceil((double) (TEN_MILLISECOND_CYCLES * rate) / AltoTiming::CYCLES_PER_SECOND);
  val       channel    = process(processor);
  const int up         = framesAtLevel(channel, 0.5f);
  const int down       = framesAtLevel(channel, -0.5f);
  TestReport::check("AudioOutput_Emscripten plays each sample written to the speaker of its Alto from its cycle at its AudioContext's rate, " + std::to_string(rate) + " Hz: the first, 10 ms before the second, for " + std::to_string(held) + " frames", up == held, std::to_string(up));
  TestReport::check("AudioOutput_Emscripten repeats the last sample to the end of the block", down == AudioOutput_Emscripten::BLOCK_FRAMES - held, std::to_string(down));
}

static void checkHardwareSound() {
  AudioOutput_Emscripten output(ONE_ALTO);
  output.hardwareSound()->noisesOf(0)->writeNoise(0, HardwareNoise::RUNNING, 0);
  val       processor = lastProcessor();
  const int silent    = framesAtLevel(process(processor), 0.0f);
  output.hardwareSound()->switchTo(false);
  const int silentWhenOff = framesAtLevel(process(processor), 0.0f);
  TestReport::check("AudioOutput_Emscripten plays the sound of the hardware of its Altos with the samples of its speakers", silent < AudioOutput_Emscripten::BLOCK_FRAMES / 2, std::to_string(silent));
  TestReport::check("AudioOutput_Emscripten plays nothing of the hardware once it is switched off", silentWhenOff == AudioOutput_Emscripten::BLOCK_FRAMES, std::to_string(silentWhenOff));
}

static void checkResumeOn(const std::string& type) {
  AudioOutput_Emscripten output(ONE_ALTO);
  const int              before = recorded()["resumes"].as<int>();
  val::global("document").call<bool>("dispatchEvent", val::global("Event").new_(type));
  const int resumes = recorded()["resumes"].as<int>() - before;
  TestReport::check("AudioOutput_Emscripten resumes its AudioContext on a " + type + " in the page, as browsers start sound only after a user gesture", resumes == 1, std::to_string(resumes));
}

static void checkClose() {
  const int closesBefore = recorded()["closes"].as<int>();
  val       processor    = val::null();
  {
    AudioOutput_Emscripten output(ONE_ALTO);
    processor = lastProcessor();
  }
  const int closes = recorded()["closes"].as<int>() - closesBefore;
  TestReport::check("AudioOutput_Emscripten closes its AudioContext when it is deleted", closes == 1, std::to_string(closes));
  TestReport::check("AudioOutput_Emscripten no longer plays when it is deleted", processor["onaudioprocess"].isNull(), "onaudioprocess");
  const int before = recorded()["resumes"].as<int>();
  val::global("document").call<bool>("dispatchEvent", val::global("Event").new_(std::string("keydown")));
  const int resumes = recorded()["resumes"].as<int>() - before;
  TestReport::check("AudioOutput_Emscripten stops listening for gestures when it is deleted", resumes == 0, std::to_string(resumes));
}

int main() {
  recordAudioNodes();
  checkProcessor();
  checkSilence();
  checkSamples();
  checkHardwareSound();
  checkResumeOn("pointerdown");
  checkResumeOn("keydown");
  checkClose();
  TestReport::done();
  return 0;
}
