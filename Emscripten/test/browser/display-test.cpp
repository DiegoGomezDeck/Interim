#include "Display_Emscripten.hpp"
#include "TestReport.hpp"
#include "fakes/AltoScreenFake.hpp"

#include <emscripten/val.h>

#include <string>

using emscripten::val;


static const char* const CANVAS_ID = "altoScreen";

static void createCanvas() {
  val document = val::global("document");
  val canvas   = document.call<val>("createElement", std::string("canvas"));
  canvas.set("id", std::string(CANVAS_ID));
  document["body"].call<void>("appendChild", canvas);
}

static val canvas() {
  return val::global("document").call<val>("getElementById", std::string(CANVAS_ID));
}

static std::string pointAt(int x, int y) {
  val context = canvas().call<val>("getContext", std::string("2d"));
  val data    = context.call<val>("getImageData", x, y, 1, 1)["data"];
  return std::to_string(data[0].as<int>()) + "," + std::to_string(data[1].as<int>()) + "," +
         std::to_string(data[2].as<int>()) + "," + std::to_string(data[3].as<int>());
}

static void checkCanvasSize() {
  AltoScreenFake     screen;
  Display_Emscripten display(CANVAS_ID, &screen);
  const std::string  size = std::to_string(canvas()["width"].as<int>()) + "x" + std::to_string(canvas()["height"].as<int>());
  TestReport::check("Display_Emscripten sizes its canvas to the screen's points", size == "20x3", size);
}

static void checkShow() {
  const unsigned short leftmost = 0100000;
  const std::string    black    = "0,0,0,255";
  const std::string    white    = "255,255,255,255";
  AltoScreenFake       screen;
  Display_Emscripten   display(CANVAS_ID, &screen);
  screen.draw(1, 0, leftmost);
  display.show();
  const std::string lit   = pointAt(0, 1);
  const std::string unlit = pointAt(1, 1);
  TestReport::check("Display_Emscripten shows a 1 bit as a black point of its canvas", lit == black, lit);
  TestReport::check("Display_Emscripten shows a 0 bit as a white point of its canvas", unlit == white, unlit);
}

int main() {
  createCanvas();
  checkCanvasSize();
  checkShow();
  TestReport::done();
  return 0;
}
