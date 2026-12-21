#include "RoomDispatch.h"

#include <cstddef>
#include <iomanip>
#include <iostream>

using Rooms = std::vector<RoomLoad>;

namespace
{
    // Print complete records in the same style as Assignment 7.
    void printRooms(const Rooms& rooms)
    {
        if (rooms.empty())
        {
            std::cout << "Empty vector\n";
            return;
        }

        for (std::size_t i = 0; i < rooms.size(); ++i)
        {
            if (i > 0)
                std::cout << ", ";
            std::cout << '(' << rooms[i].room.id << ", "
                << std::quoted(rooms[i].room.location) << ", "
                << rooms[i].openRequests << ')';
        }
        std::cout << '\n';
    }

    bool sameRoom(const RoomLoad& first, const RoomLoad& second)
    {
        return first.room.id == second.room.id &&
            first.room.location == second.room.location &&
            first.openRequests == second.openRequests;
    }

    // Check the remaining records and heap using their predicted ranks.
    bool checkHeap(const Rooms& heap, const Rooms& expected, std::size_t taken)
    {
        if (heap.size() != expected.size() - taken)
            return false;

        std::vector<std::size_t> ranks;
        std::vector<bool> seen(expected.size(), false);

        for (const RoomLoad& room : heap)
        {
            std::size_t rank = taken;
            while (rank < expected.size() && !sameRoom(room, expected[rank]))
                ++rank;

            // Reject unexpected, changed, already dispatched or duplicate records.
            if (rank == expected.size() || seen[rank])
                return false;

            seen[rank] = true;
            ranks.push_back(rank);
        }

        // A smaller rank means a higher dispatch priority.
        for (std::size_t child = 1; child < ranks.size(); ++child)
        {
            if (ranks[child] < ranks[(child - 1) / 2])
                return false;
        }
        return true;
    }

    bool check(const char* label, Rooms input, const Rooms& expected)
    {
        std::cout << "\nTest: " << label << '\n';
        std::cout << "Input:    ";
        printRooms(input);
        std::cout << "Expected: ";
        printRooms(expected);
        std::cout.flush();

        buildRoomHeap(input);
        bool heapValid = checkHeap(input, expected, 0);
        Rooms actual;

        for (std::size_t i = 0; i < expected.size(); ++i)
        {
            auto room = takeBusiest(input);
            if (!room.has_value())
                break;

            actual.push_back(*room);
            if (!checkHeap(input, expected, i + 1))
                heapValid = false;
        }

        std::cout << "Actual:   ";
        printRooms(actual);
        std::cout << "Heap valid after build and each dispatch: "
            << (heapValid ? "YES" : "NO") << '\n';

        bool correctOrder = actual.size() == expected.size();
        for (std::size_t i = 0; correctOrder && i < expected.size(); ++i)
        {
            if (!sameRoom(actual[i], expected[i]))
                correctOrder = false;
        }

        const bool emptyResult = input.empty() &&
            !takeBusiest(input).has_value() && input.empty();
        std::cout << "Empty heap returns nullopt: "
            << (emptyResult ? "YES" : "NO") << '\n';

        if (!correctOrder || !heapValid || !emptyResult)
        {
            std::cerr << "FAIL: " << label << '\n';
            return false;
        }

        std::cout << "PASS: " << label << '\n';
        return true;
    }
}

int main()
{
    const Rooms input = {
        { { 31, "Library" }, 5 },{ { 8, "library" }, 5 },
        { { 10, "Library" }, 5 },{ { 5, "Advising" }, 1 },
        { { 70, "Tutoring" }, 9 },{ { 2, "Library" }, 5 },
        { { 24, "Computer Lab" }, 5 }
    };

    // Predicted dispatch order before running the test.
    const Rooms expected = {
        { { 70, "Tutoring" }, 9 },{ { 24, "Computer Lab" }, 5 },
        { { 2, "Library" }, 5 },{ { 10, "Library" }, 5 },
        { { 31, "Library" }, 5 },{ { 8, "library" }, 5 },
        { { 5, "Advising" }, 1 }
    };

    int failed = 0;
    failed += !check("Tied requests and dispatch priority", input, expected);

    std::cout << "\nStudent tests: " << 1 - failed << "/1 passed.\n";
    return failed == 0 ? 0 : 1;
}
