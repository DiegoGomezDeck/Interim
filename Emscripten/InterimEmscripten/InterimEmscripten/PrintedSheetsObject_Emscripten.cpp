#include "PrintedSheetsObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val PrintedSheetsObject_Emscripten::of(const std::vector<PrintedSheets>& places) {
  val list = val::array();
  for (const PrintedSheets& sheets : places) {
    list.call<void>("push", of(sheets));
  }
  return list;
}

val PrintedSheetsObject_Emscripten::of(const PrintedSheets& sheets) {
  val pile = val::array();
  for (const PageRect& sheet : sheets.piled(PrintedSheets::MOST_PILED)) {
    pile.call<void>("push", RectObject_Emscripten::of(sheet));
  }
  val object = val::object();
  object.set("machine", sheets.machine());
  object.set("mark", RectObject_Emscripten::of(sheets.mark()));
  object.set("fold", PrintedSheets::FOLD);
  object.set("digits", PrintedSheets::DIGITS);
  object.set("box", sheets.hasBox() ? RectObject_Emscripten::of(sheets.box()) : val::null());
  object.set("pile", pile);
  object.set("button", RectObject_Emscripten::of(sheets.button()));
  return object;
}
