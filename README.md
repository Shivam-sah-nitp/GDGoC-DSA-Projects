# GDGOC DSA & DAA Induction Assignment — Library & University Management

This repository contains C++17 solutions for the three DSA & DAA induction problems, along with verification logs confirming all provided test cases pass.

## Files

* `BookWaitlistManagementStructure.cpp` — Problem 1: `BookWaitlist`

* `MinimumExamHallsAllocation.cpp` — Problem 2: `get_minimum_exam_halls`

* `CoursePrerequisiteDeadlockVerification.cpp` — Problem 3: `CourseCatalog`

* `test_outputs.txt` — Compilation and execution logs for all test cases

## Problem 1: Book Waitlist Management Structure

### Data Structures

* An outer hash map (`unordered_map<string, Waitlist>`) mapping each unique `isbn` to its own waitlist.

* Inside each `Waitlist`:

  * A custom **doubly linked list** with sentinel `head` and `tail` nodes to preserve strict first-come, first-served (FCFS) order without empty-list or single-node edge cases.

  * A hash map (`unordered_map<string, Node*>`) mapping each `student_id` directly to its node pointer in the list.

  * A destructor (`~Waitlist()`) that walks from `head` to `nullptr` to free all heap-allocated nodes.

### Algorithmic Approach

* **`joinWaitlist(isbn, student_id)`**: Checks if the student is already waiting; if not, inserts a new node right before `tail` and stores its pointer in `curr_students`.

* **`cancelReservation(isbn, student_id)`**: Checks if the ISBN and student exist; if found, unlinks the node using its `prev`/`next` pointers, erases the map entry, and deletes the node.

* **`issueNextBook(isbn)`**: If the ISBN is missing or its waitlist is empty, returns `"EMPTY"`. Otherwise, unlinks the node right after `head`, removes its map entry, deletes the node, and returns the student ID.

### Complexity Analysis

* **Time Complexity:** $O(1)$ **average** for `joinWaitlist`, `cancelReservation`, and `issueNextBook`.

* **Space Complexity:** $O(B + R)$, where $B$ is the number of distinct books with initialized waitlists and $R$ is the total number of active reservations.

## Problem 2: Minimum Exam Halls Allocation

### Data Structures

* A dynamic array of event pairs (`vector<pair<int, int>>`), pre-allocated with `events.reserve(2 * N)`.

### Algorithmic Approach (Sweep Line)

* Each exam interval `[start, end)` is split into two events: `(start, +1)` when an exam starts and `(end, -1)` when it ends.

* All events are sorted ascending by time.

* Because `std::pair` compares the second element on ties, `(T, -1)` is automatically sorted **before** `(T, +1)`. This ensures that an exam ending at time `T` releases its hall before an exam starting at time `T` claims one, handling back-to-back reuse cleanly.

* A single pass tracks `curr_ongoing_exams` and records the maximum value as `min_halls_needed`.

### Complexity Analysis

* **Time Complexity:** $O(N \log N)$, dominated by sorting $2N$ events.

* **Space Complexity:** $O(N)$ to store the $2N$ event pairs.

## Problem 3: Course Prerequisite Deadlock Verification

### Data Structures

* Inside `CourseCatalog`:

  * A directed adjacency list (`vector<vector<int>> graph(n)`) representing prerequisite dependencies (`prerequisite -> course`).

  * An `indegree` array (`vector<int>(n, 0)`) storing how many prerequisites remain for each course.

  * A FIFO `queue<int>` holding courses whose prerequisites are all satisfied (`indegree == 0`).

### Algorithmic Approach (Kahn's Algorithm / BFS Topological Sort)

* For every pair `[course, prerequisite]`, add a directed edge `prerequisite -> course` (`edge[1] -> edge[0]`) and increment `indegree[course]`.

* Enqueue all courses with `indegree == 0`.

* Repeatedly pop a course, increment `courses_covered`, and decrement the `indegree` of each dependent course, enqueueing it when its `indegree` hits `0`.

* If `courses_covered == n`, all courses can be completed with no circular deadlock (`true` / `1`); otherwise a cycle exists (`false` / `0`).

### Complexity Analysis

* **Time Complexity:** $O(V + E)$, where $V = n$ (number of courses) and $E$ is the number of prerequisite pairs.

* **Space Complexity:** $O(V + E)$ for the adjacency list, `indegree` array, and BFS queue.

## How to Compile and Run

```
g++ -std=c++17 -Wall -Wextra BookWaitlistManagementStructure.cpp -o book_waitlist && ./book_waitlist
g++ -std=c++17 -Wall -Wextra MinimumExamHallsAllocation.cpp -o exam_halls && ./exam_halls
g++ -std=c++17 -Wall -Wextra CoursePrerequisiteDeadlockVerification.cpp -o course_catalog && ./course_catalog

```
