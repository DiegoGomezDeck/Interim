#include "DiabloLights.hpp"

#include "microcode/Task.hpp"


DiabloLights::DiabloLights(const DiskActivity* activity, const TaskActivity* tasks) :
  _activity(activity),
  _tasks(tasks),
  _isLoaded(false)
{
}

void DiabloLights::load() {
  _isLoaded = true;
}

bool DiabloLights::isLoaded() const {
  return _isLoaded;
}

bool DiabloLights::isReading() const {
  return _activity->wordsRead() > 0 && _tasks->cycles(Task::KWD) > 0 && !isWriting();
}

bool DiabloLights::isWriting() const {
  return _activity->wordsWritten() > 0;
}

bool DiabloLights::isSeeking() const {
  return _activity->cylinderChanges() > 0;
}

int DiabloLights::cylinder() const {
  return _activity->cylinder();
}

int DiabloLights::head() const {
  return _activity->head();
}

int DiabloLights::sector() const {
  return _activity->sector();
}
