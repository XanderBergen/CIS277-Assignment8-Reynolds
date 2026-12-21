# Assignment 8: Campus Help Desk Dispatch with a Max-Heap

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Design

### Initial Plan

I will adapt the iterative sift-down function from the heapsort lesson to work with RoomLoad records. I will create a comparison function that prioritizes higher request counts, followed by the alphabetical location names, and finally the smaller room IDs.
To build the max-heap I will start at the last parent and work backwards toward the root, using sift-down to restore the heap priority. When dispatching a room, I will save the root, replace it with the last record, remove the last element, and sift down from the root.
All swaps will move complete records to keep room information together. This will allow the heap to be built in O(n) time, and each room will be dispatched in O(log n) time without rebuilding the heap.

### Modifications to Initial Plan
