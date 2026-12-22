#ifndef PressCommands_hpp
#define PressCommands_hpp


class PressCommands {
public:
  static constexpr int SHOW_SHORT             = 0;
  static constexpr int SKIP_SHORT             = 040;
  static constexpr int SHOW_AND_SKIP          = 0100;
  static constexpr int SPACE_X_SHORT          = 0140;
  static constexpr int FONT                   = 0160;
  static constexpr int SKIP_CONTROL_IMMEDIATE = 0353;
  static constexpr int ONLY_ON_COPY           = 0355;
  static constexpr int SET_X                  = 0356;
  static constexpr int SET_Y                  = 0357;
  static constexpr int SHOW                   = 0360;
  static constexpr int SKIP                   = 0361;
  static constexpr int SKIP_CONTROL           = 0362;
  static constexpr int SHOW_IMMEDIATE         = 0363;
  static constexpr int SPACE_X                = 0364;
  static constexpr int SPACE_Y                = 0365;
  static constexpr int RESET_SPACE            = 0366;
  static constexpr int SPACE                  = 0367;
  static constexpr int BRIGHTNESS             = 0370;
  static constexpr int HUE                    = 0371;
  static constexpr int SATURATION             = 0372;
  static constexpr int SHOW_OBJECT            = 0373;
  static constexpr int SHOW_DOTS              = 0374;
  static constexpr int SHOW_DOTS_OPAQUE       = 0375;
  static constexpr int RECTANGLE              = 0376;
  static constexpr int NOP                    = 0377;

};


#endif
