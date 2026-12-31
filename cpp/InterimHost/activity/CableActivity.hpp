#ifndef CableActivity_hpp
#define CableActivity_hpp


class CableActivity {
private:
  bool _isSending;
  bool _isReceiving;
  bool _hasCollided;

public:
  CableActivity();

  void wordSent();

  void wordReceived();

  void collided();

  void startFrame();

  bool isSending() const;

  bool isReceiving() const;

  bool hasCollided() const;

};


#endif
