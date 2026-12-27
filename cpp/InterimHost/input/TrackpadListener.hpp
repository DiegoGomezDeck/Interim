#ifndef TrackpadListener_hpp
#define TrackpadListener_hpp


class TrackpadListener {
public:
  virtual ~TrackpadListener() {
  }

  virtual void trackpadMoved(int dx, int dy) = 0;

  virtual void trackpadTapped(int fingers) = 0;

};


#endif
