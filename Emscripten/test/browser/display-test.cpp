#include "PostedDisplay_Emscripten.hpp"
#include "TestReport.hpp"
#include "fakes/AltoScreenFake.hpp"

#include <emscripten/em_js.h>
#include <emscripten/val.h>

#include <string>

using emscripten::val;


static const int THIRD = 2;

EM_JS(void, offerOneFrameBuffer, (), {
  window.interimFrames       = [];
  window.interimBuffers      = 1;
  Module.takeAltoFrameBuffer = function(machine, bytes) { return window.interimBuffers-- > 0 ? new ArrayBuffer(bytes) : null; };
  Module.onAltoFrame         = function(machine, buffer, width, height) {
    window.interimFrames.push({ machine: machine, bytes: new Uint8Array(buffer), size: width + "x" + height });
  };
});

static val frames() {
  return val::global("interimFrames");
}

static std::string pointAt(const val& frame, int point) {
  std::string shades;
  for (int byte = 0; byte < 4; byte++) {
    shades += std::to_string(frame["bytes"][4 * point + byte].as<int>()) + " ";
  }
  return shades;
}

static void checkShow() {
  const unsigned short     leftmost = 0100000;
  AltoScreenFake           screen;
  PostedDisplay_Emscripten display(THIRD, &screen);
  screen.draw(1, 0, leftmost);
  display.show();
  const val         frame = frames()[0];
  const std::string size  = frame["size"].as<std::string>();
  const std::string lit   = pointAt(frame, screen.width());
  const std::string unlit = pointAt(frame, screen.width() + 1);
  TestReport::check("PostedDisplay_Emscripten posts a frame of the size of the screen's points", size == "20x3", size);
  TestReport::check("PostedDisplay_Emscripten says whose Alto of the room the frame is, the third", frame["machine"].as<int>() == THIRD, std::to_string(frame["machine"].as<int>()));
  TestReport::check("PostedDisplay_Emscripten posts a 1 bit as a black point", lit == "0 0 0 255 ", lit);
  TestReport::check("PostedDisplay_Emscripten posts a 0 bit as a white point", unlit == "255 255 255 255 ", unlit);
  display.show();
  const int posted = frames()["length"].as<int>();
  TestReport::check("PostedDisplay_Emscripten skips a frame while the page has given back no buffer", posted == 1, std::to_string(posted));
}

int main() {
  offerOneFrameBuffer();
  checkShow();
  TestReport::done();
  return 0;
}
