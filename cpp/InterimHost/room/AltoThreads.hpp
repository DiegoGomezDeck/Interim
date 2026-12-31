#ifndef AltoThreads_hpp
#define AltoThreads_hpp

#include "ethernet/EthernetStations.hpp"
#include "ethernet/EthernetTurns.hpp"
#include "room/TurnBell.hpp"

#include <atomic>
#include <exception>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>


class AltoThreads : public EthernetTurns {
private:
  EthernetStations*        _stations;
  int                      _cycles;
  std::atomic<int>         _toTake;
  std::atomic<int>         _toEnd;
  std::atomic<bool>        _over;
  std::mutex               _failing;
  std::exception_ptr       _failure;
  TurnBell                 _turnStarts;
  TurnBell                 _turnEnds;
  std::vector<std::thread> _helpers;

  void help();

  void takeWhatIsLeft();

  void takeTurn(int station);

  void rethrowFailure();

public:
  AltoThreads(int threads, const std::function<void()>& prepareHelper);

  AltoThreads(const AltoThreads&) = delete;

  AltoThreads& operator=(const AltoThreads&) = delete;

  ~AltoThreads();

  static int countFor(int altos);

  int size() const;

  void take(EthernetStations* stations, int cycles) override;

};


#endif
