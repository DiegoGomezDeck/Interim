#include "doctest.h"

#include "microassembler/mu/MuSymbols.hpp"

#include <stdexcept>
#include <string>


static std::string refusalOf(const std::string& declaration) {
  try {
    MuSymbols().define(declaration);
  }
  catch (const std::invalid_argument& refusal) {
    return refusal.what();
  }
  return "defined";
}

TEST_CASE("MuSymbols keeps the three words of a symbol: what it is in a clause or as a destination, what it is as a source, and its attributes") {
  MuSymbols symbols;
  symbols.define("$MD$L026006,014005,124100");
  const MuSymbol* const md = symbols.find("MD");
  REQUIRE(md != nullptr);
  CHECK(md->meaning().type() == MuSymbolType::F2_DESTINATION);
  CHECK(md->meaning().value() == 6);
  CHECK(md->asSource().type() == MuSymbolType::BUS_SOURCE);
  CHECK(md->asSource().value() == 5);
  CHECK(md->needs() == MuSymbol::BUS);
  CHECK(md->defines() == MuSymbol::BUS);
  CHECK(!md->definesALUOfTheBus());
  CHECK(symbols.find("MAR") == nullptr);
}

TEST_CASE("MuSymbols names registers, which take L and give the bus") {
  MuSymbols symbols;
  symbols.define("$MASK$R41");
  const MuSymbol* const mask = symbols.find("MASK");
  REQUIRE(mask != nullptr);
  CHECK(mask->meaning().type() == MuSymbolType::R_DESTINATION);
  CHECK(mask->asSource().type() == MuSymbolType::R_SOURCE);
  CHECK(mask->asSource().value() == 041);
  CHECK(mask->needs() == MuSymbol::L);
  CHECK(mask->defines() == MuSymbol::BUS);
}

TEST_CASE("MuSymbols puts a constant in the first free place, unless a place before it has its value, and the place 0 has the constant 0") {
  MuSymbols symbols;
  symbols.define("$ONES$M5:177777");
  symbols.define("$ZERO$0");
  symbols.define("$ONE$1");
  symbols.define("$TEN$10");
  symbols.define("$EIGHT$10");
  CHECK(symbols.find("ONES")->asSource().value() == 5);
  CHECK(symbols.find("ONES")->asSource().type() == MuSymbolType::MASK_CONSTANT);
  CHECK(symbols.find("ZERO")->asSource().value() == 0);
  CHECK(symbols.find("ONE")->asSource().value() == 1);
  CHECK(symbols.find("TEN")->asSource().value() == 2);
  CHECK(symbols.find("EIGHT")->asSource().value() == 2);
  symbols.define("$A$3");
  symbols.define("$B$4");
  symbols.define("$C$5");
  CHECK(symbols.find("C")->asSource().value() == 6);
  CHECK(symbols.constants().count() == 7);
  CHECK(symbols.constants().memory()[5] == 0177777);
  CHECK(symbols.constants().memory()[6] == 5);
  CHECK(symbols.constants().memory()[7] == 0177777);
}

TEST_CASE("MuSymbols puts the constant of a mask where the bus source is the one it goes with") {
  MuSymbols symbols;
  symbols.define("$M17$M7:17");
  symbols.define("$M7$M7:7");
  symbols.define("$X17$M7:17");
  CHECK(symbols.find("M17")->asSource().value() == 7);
  CHECK(symbols.find("M7")->asSource().value() == 017);
  CHECK(symbols.find("X17")->asSource().value() == 7);
}

TEST_CASE("MuSymbols takes the last definition of a name, as some of Xerox's programs define one twice") {
  MuSymbols symbols;
  symbols.define("$AC0$R3");
  symbols.define("$AC0$R4");
  CHECK(symbols.find("AC0")->asSource().value() == 4);
}

TEST_CASE("MuSymbols refuses a declaration that it does not understand") {
  CHECK(refusalOf("$ONE") == "a declaration is $name$definition");
  CHECK(refusalOf("$ONE$") == "a declaration is $name$definition");
  CHECK(refusalOf("$EIGHT$8") == "8 is not an octal number");
  CHECK(refusalOf("$BIG$200000") == "200000 does not fit in a word");
  CHECK(refusalOf("$X$R100") == "no register 100");
  CHECK(refusalOf("$TASK$L016002,0") == "a symbol has three words");
  CHECK(refusalOf("$M17$M7") == "a mask constant is $name$Mn:v");
  CHECK(refusalOf("$M17$M3:17") == "a mask constant goes with a bus source from 4 to 7");
}

TEST_CASE("MuSymbols has room for 256 constants") {
  MuSymbols symbols;
  for (int constant = 1; constant < 256; constant++) {
    const std::string octal = std::to_string(constant / 64) + std::to_string(constant / 8 % 8) + std::to_string(constant % 8);
    symbols.define("$K" + octal + "$" + octal);
  }
  CHECK(symbols.constants().count() == 256);
  CHECK_THROWS_WITH(symbols.define("$MORE$400"), "no room for one more constant");
}
