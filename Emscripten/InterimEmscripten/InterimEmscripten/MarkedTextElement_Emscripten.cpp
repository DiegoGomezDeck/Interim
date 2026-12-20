#include "MarkedTextElement_Emscripten.hpp"

#include "panels/MarkedText.hpp"

#include <vector>

using emscripten::val;


void MarkedTextElement_Emscripten::show(val element, const std::string& text) {
  const std::vector<MarkedRun> runs = MarkedText::runsOf(text);
  element.set("textContent", std::string());
  for (size_t index = 0; index < runs.size(); index++) {
    element.call<void>("append", nodeOf(runs[index]));
  }
}

val MarkedTextElement_Emscripten::nodeOf(const MarkedRun& run) {
  const val document = val::global("document");
  if (!run.isCode()) {
    return document.call<val>("createTextNode", run.text());
  }
  val code = document.call<val>("createElement", std::string("code"));
  code.set("textContent", run.text());
  return code;
}
