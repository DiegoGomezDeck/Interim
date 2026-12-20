#include "ROSLineSync.hpp"

#include "dover/TTLROSAdapter.hpp"

#include <stddef.h>


ROSLineSync::ROSLineSync() :
  _adapter(NULL)
{
}

void ROSLineSync::connect(TTLROSAdapter* adapter) {
  _adapter = adapter;
}

void ROSLineSync::fire(long long skew) {
  _adapter->lineSync();
}
