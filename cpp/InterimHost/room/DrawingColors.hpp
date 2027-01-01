#ifndef DrawingColors_hpp
#define DrawingColors_hpp


class DrawingColors {
public:
  static constexpr int INK      = 0x121417;
  static constexpr int WHITE    = 0xffffff;
  static constexpr int CREAM    = 0xefe6cf;
  static constexpr int SHADE    = 0xd9ceb1;
  static constexpr int CHARCOAL = 0x2b2d31;
  static constexpr int KEY      = 0xfbf9f2;
  static constexpr int PACK     = 0xe9e9e6;
  static constexpr int GREY     = 0x8b9095;
  static constexpr int METAL    = 0xb3b7bb;
  static constexpr int RIM      = 0x8d8a83;
  static constexpr int PLATE    = 0x6d6a66;
  static constexpr int LINE     = 0x5a6069;
  static constexpr int BLUE     = 0x4a6fb8;
  static constexpr int YELLOW   = 0xe8c53a;
  static constexpr int ORANGE   = 0xe58a2e;
  static constexpr int GREEN    = 0x6fd36a;
  static constexpr int RED      = 0xd8573c;
  static constexpr int LIGHT    = 0x50555d;
  static constexpr int INCOMING = 0x8ab4ff;
  static constexpr int OUTGOING = 0xffb020;
  static constexpr int CLASHING = 0xff5a4d;

  static int unlit(int color);

};


#endif
