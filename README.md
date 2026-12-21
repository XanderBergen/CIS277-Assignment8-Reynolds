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

No major changes were made to the initial plan. To avoid unnecessary copies, I used std::move() when saving the root and promoting the last record. I also added checks for empty and single-room heaps. The original priority comparison, bottom-up heap construction, and iterative sift-down approaches remain the same.

## How to Compile and Run

Use a C++23-capable compiler and Python 3. Open a terminal in the root of the repository.

Compile the demo and student tests:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDispatch.cpp -o dispatch
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDispatch.cpp -o student_tests
```

### Linux/macOS

```bash
./dispatch
./student_tests
python3 validate.py
```

### Windows PowerShell (GCC)

```powershell
.\dispatch.exe
.\student_tests.exe
python validate.py
```

## Tests and Results

### Student Test Predictions

I created a test with seven rooms with varying request counts, duplicate location names, and differences in capitalization. The expected dispatch order by room ID is 70, 24, 2, 10, 31, 8, 5. I expect rooms to be dispatched by descending request count, then case-sensitive location order, and finally ascending room ID. I also expect the remaining vector to maintain a valid max-heap after each dispatch, and return std::nullopt after all rooms have been removed.

### Student Test Results

Each record is represented as an (ID, Location, Open Requests) tuple.

| Test | Expected Output | Actual Output | Result |
|---|---|---|---|
| Tied requests and dispatch priority | (70, Tutoring, 9), (24, Computer Lab, 5), (2, Library, 5), (10, Library, 5), (31, Library, 5), (8, library, 5), (5, Advising, 1) | | |
| Heap valid after build and each dispatch | YES | | |
| Empty heap returns nullopt | YES | | |

### Program Execution Results

| Program | Expected Result | Actual Result | Exit Code |
|---|---|---|---|
| Dispatch Demo | (10, Library, 9), (11, Cafeteria, 7), (52, Media Center, 6) | | |
| Student Tests | 1/1 tests passed | | |
| Public Validator | 9/9 checks passed | | |
