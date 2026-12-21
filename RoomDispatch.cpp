#include "RoomDispatch.h"

// Add private comparison and iterative sift-down helpers here.
// Choose by request count, then location, then room ID.

void buildRoomHeap(std::vector<RoomLoad>& rooms) {
    // TODO: work from the last parent back to the root.
    (void)rooms;
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap) {
    // TODO: remove and return the root, then repair the remaining heap.
    (void)heap;
    return std::nullopt;
}
