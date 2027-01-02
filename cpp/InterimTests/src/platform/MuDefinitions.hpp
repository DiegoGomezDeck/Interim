#ifndef MuDefinitions_hpp
#define MuDefinitions_hpp

#include <string>


class MuDefinitions {
public:
  static std::string text() {
    return "$L$L040001,036001,144200;\n"
           "$T$L052001,054001,124040;\n"
           "$M$R40;\n"
           "$X$R5;\n"
           "$Y$R6;\n"
           "$S$R41;\n"
           "$0$L0,12000,100;\n"
           "$5$5;\n"
           "$MAR$L020001,0,144000;\n"
           "$XMAR$L072000,0,144000;\n"
           "$MD$L026006,014005,124100;\n"
           "$DISP$L0,014007,000120;\n"
           "$M7$M7:7;\n"
           "$SINK$L044000,0,124000;\n"
           "$NOP$L042000,0,0;\n"
           "$TASK$L016002,0,0;\n"
           "$SH=0$L024003,0,0;\n"
           "$LLSH1$L0,022004,000200;\n"
           "$LMRSH1$L0,062005,000200;\n"
           "$DNS$L030012,0,060000;\n"
           "$ACDEST$L030013,032013,060100;\n"
           "$RSNF$L0,070016,000100;\n"
           "$DATA$L0,066010,000100;\n"
           "$+T$L0,050007,000002;\n"
           "$-T$L0,050010,000002;\n"
           "$+T+1$L0,050012,000002;\n"
           "$AND NOT T$L0,050015,000002;\n"
           "$ELSEWHERE$L004124,0,0;\n";
  }

};


#endif
