
#include "RoomDispatch.h"

#include <cstddef>
#include <utility>

namespace
{
    // Compare request counts first, then location, then numeric room ID.
    // Adapted from the comparison function in Assignment 7.
    bool comesBefore(const RoomLoad& first, const RoomLoad& second)
    {
        if (first.openRequests != second.openRequests)
            return first.openRequests > second.openRequests;

        if (first.room.location != second.room.location)
            return first.room.location < second.room.location;

        return first.room.id < second.room.id;
    }

    // Restore the heap property by following a record down the heap.
    // Adapted from the Heap Sort with Seven Numbers lesson.
    void siftDown(std::vector<RoomLoad>& rooms, std::size_t root)
    {
        const std::size_t heapSize = rooms.size();

        while (root < heapSize / 2)
        {
            std::size_t child = 2 * root + 1;
            const std::size_t right = child + 1;

            // Choose the child with the higher dispatch priority.
            if (right < heapSize&& comesBefore(rooms[right], rooms[child]))
                child = right;

            // Stop if neither child has a higher priority than the parent.
            if (!comesBefore(rooms[child], rooms[root]))
                return;

            // Swap complete records and follow the record that moved down.
            std::swap(rooms[root], rooms[child]);
            root = child;
        }
    }
}

void buildRoomHeap(std::vector<RoomLoad>& rooms)
{
    // Work backwards from the last parent to the root.
    for (std::size_t p = rooms.size() / 2; p > 0; --p)
        siftDown(rooms, p - 1);
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap)
{
    if (heap.empty())
        return std::nullopt;

    // Save the highest-priority record for return.
    RoomLoad busiest = std::move(heap.front());

    // Promote the last record if more than one room remains.
    if (heap.size() > 1)
        heap.front() = std::move(heap.back());

    // Remove the last element and repair the remaining heap.
    heap.pop_back();
    siftDown(heap, 0);

    return busiest;
}
