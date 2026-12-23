#include "doctest.h"

#include "fakes/ReferenceSnapshot.hpp"

#include <string>


TEST_CASE("Every port opens the snapshot the native one saved, in the room it carries, with its state and its pack, and runs on from it as from its own") {
  const RoomSnapshot native = ReferenceSnapshot::savedByNative();
  const RoomSnapshot here   = ReferenceSnapshot::savedHere();
  CHECK(native.roomFileOr(RoomFile("rooms/today.json", "{}")).json() == ReferenceSnapshot::file().json());
  CHECK(ReferenceSnapshot::goneOnFrom(native) == ReferenceSnapshot::goneOnFrom(here));
}

TEST_CASE("Every port opens with the PROMs it has a snapshot saved before it carried its own") {
  CHECK_FALSE(ReferenceSnapshot::savedByNative().hasPROMs());
  CHECK(ReferenceSnapshot::savedHere().hasPROMs());
}

TEST_CASE("Every port saves the same bytes for the same Alto after the same cycles, so each opens what any other saves") {
  CHECK(ReferenceSnapshot::contentOf(ReferenceSnapshot::savedHere()) == ReferenceSnapshot::CONTENT);
}
