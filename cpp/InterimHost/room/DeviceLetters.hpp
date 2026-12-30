#ifndef DeviceLetters_hpp
#define DeviceLetters_hpp

#include <string>


class DeviceLetters {
private:
  static constexpr double SMALLEST          = 8;
  static constexpr double WIDTH_OF_A_LETTER = 0.56;
  static constexpr double SIDES_OF_A_NAME   = 10;

  double _size;

public:
  explicit DeviceLetters(double size);

  static DeviceLetters fitting(const std::string& name, double width, double largest);

  double size() const;

  double widthOf(const std::string& name) const;

  double height() const;

};


#endif
