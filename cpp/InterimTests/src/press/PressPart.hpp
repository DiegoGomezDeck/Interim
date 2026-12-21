#ifndef PressPart_hpp
#define PressPart_hpp


struct PressPart {
  static constexpr int PAGE           = 0;
  static constexpr int FONT_DIRECTORY = 1;

  int type;
  int start;
  int records;
  int padding;
};


#endif
