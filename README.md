# Data Structures & Algorithms (DSA) Interview Prep

Study material for the coding / DSA rounds of Software Engineer interviews, organised by **pattern** rather than by a long list of unrelated problems.

Content targets both mid-level (SDE II) and senior (SDE III / Staff) bars. Senior-leaning material is marked with **[Senior]**. All code is **C++17**, written the way you would write it in an interview (`class Solution`, STL only).

**Status:** 16 of 37 topics written. Topics marked *Planned* are linked as soon as they are written.

## What is a DSA round?

A 45 to 60 minute interview where you solve one or two algorithmic problems in a shared editor, talking through your thinking as you go. You are evaluated on:

| Signal | What the interviewer looks for |
| --- | --- |
| Problem understanding | Clarifying questions, constraints, edge cases, a worked example before coding |
| Approach | Starting from brute force, then reaching the optimal idea and saying *why* it works |
| Pattern recognition | Mapping an unseen problem to a known technique quickly |
| Coding | Clean, correct, compilable code with sensible names and no hand-waving |
| Complexity analysis | Correct time and space, and what would change them |
| Testing | Dry-running your own code, catching your own bugs, naming edge cases |
| Communication | Thinking out loud, taking hints, discussing trade-offs and follow-ups |

## Why patterns, not problems

There are thousands of practice problems but only a few dozen underlying techniques. An interview problem is almost always a known pattern in a new costume. Each doc in this repo teaches one pattern, shows how to **recognise** it from the problem statement, gives a reusable **C++ template**, and then solves the **problems that actually get asked** for that pattern.

## How to use this repo

1. Start with Phase 1. Topic 1.3 contains the pattern-recognition flowchart for the whole repo; until it is written, use the [Pattern cheat sheet](#pattern-cheat-sheet).
2. Pick a track from [Study Schedules](#study-schedules). Every topic has a priority:
   - **P0** - asked constantly; learn these first.
   - **P1** - common; needed for a confident pass.
   - **P2** - less frequent, but expected at strong companies.
   - **Senior** - the SDE III / Staff bar.
3. For every problem inside a doc: read only the **Problem** and **Example**, attempt it with a timer (25 minutes, 35 for Hard), *then* read the solution.
4. Re-solve each problem from a blank editor after 3 days and again after 2 weeks. Recognition comes from repetition.
5. Finish each phase with its [Checkpoint](#checkpoints): fresh problems with the pattern hidden.
6. Tick topics off in the [Progress tracker](#progress-tracker) by editing `[ ]` to `[x]`.

## What every pattern doc contains

| Section | What it gives you |
| --- | --- |
| 1. The idea | Intuition and an everyday analogy |
| 2. When to use it | Signals in the problem statement that point to this pattern, and when not to use it |
| 3. How it works | A worked example with diagrams and a dry-run table |
| 4. C++ templates | Reusable skeletons, one per variant |
| 5. Complexity | Time and space per variant, with the reason |
| 6. Variations | Sub-patterns and a decision flowchart |
| 7. Interview problems with solutions | Six real problems, easy to hard. Each solution is collapsed so you can attempt the problem first: brute force, key insight, approach, dry run, full C++ solution, complexity, follow-ups |
| 8. Common pitfalls | The bugs people actually write |
| 9. Interview questions with model answers | Conceptual and follow-up questions |
| 10. More practice | Extra problems with one-line hints |
| 11. One-page summary | Revision table for the night before |

Concept docs 1.1 to 1.3 skip the problem sections and focus on reference tables, worked examples and interview questions.

## Conventions

- C++17, LeetCode style `class Solution { public: ... };`, standard library only, `using namespace std;` assumed.
- `ListNode` and `TreeNode` are the standard LeetCode definitions.
- Problems are cited by LeetCode number. A `*` marks a LeetCode premium problem; free versions exist on LintCode.
- Diagrams live in each phase's `images/` folder, named `<topic-slug>-<what>.svg`.

---

## Topic Catalog

### Phase 1 - Foundations

| # | Topic | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 1.1 | [Complexity analysis](phase-1-foundations/1.1-complexity-analysis.md) | P0 | Big-O / Theta, amortized cost, recursion cost (recursion tree, Master theorem), call-stack space, reading constraints to pick the target complexity | Concept doc | Ready |
| 1.2 | C++ STL for interviews | P1 | container costs, iterator invalidation, comparators and strict weak ordering, `lower_bound`, `priority_queue` comparators, custom hash for `pair`, `int` vs `long long`, `size_t` underflow | Concept doc | Planned |
| 1.3 | How to approach a coding round | P0 | the 6-step framework, time budget for 45 and 60 minutes, pattern-recognition flowchart, what to say out loud, testing your own code, using hints, getting unstuck | Concept doc | Planned |
| 1.4 | Recursion & divide and conquer | P1 | base case, trusting the recursive call, recursion trees, merge sort, quicksort partition, combine step | Fibonacci Number (509), Pow(x, n) (50), K-th Symbol in Grammar (779), Sort an Array (912), Different Ways to Add Parentheses (241), Construct Quad Tree (427) | Planned |

**Interview questions:** What is the amortized cost of `push_back`? When is `unordered_map` O(n)? With n up to 10^5, which complexities are acceptable? Why is merge sort O(n log n) in every case while quicksort is not?

### Phase 2 - Arrays & Strings

| # | Pattern | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 2.1 | [Two pointers](phase-2-arrays-and-strings/2.1-two-pointers.md) | P0 | opposite ends, read / write pointers, three pointers (Dutch flag) | Valid Palindrome (125), Remove Duplicates from Sorted Array (26), Two Sum II (167), 3Sum (15), Container With Most Water (11), Trapping Rain Water (42) | Ready |
| 2.2 | [Sliding window](phase-2-arrays-and-strings/2.2-sliding-window.md) | P0 | fixed window, longest / shortest valid window, frequency maps, at-most-K counting | Maximum Average Subarray I (643), Best Time to Buy and Sell Stock (121), Longest Substring Without Repeating Characters (3), Longest Repeating Character Replacement (424), Permutation in String (567), Minimum Window Substring (76) | Ready |
| 2.3 | [Prefix sum](phase-2-arrays-and-strings/2.3-prefix-sum.md) | P0 | range queries, prefix sum + hash map, 2D prefix, difference array | Range Sum Query - Immutable (303), Find Pivot Index (724), Subarray Sum Equals K (560), Product of Array Except Self (238), Range Sum Query 2D - Immutable (304), Car Pooling (1094) | Ready |
| 2.4 | [Hashing](phase-2-arrays-and-strings/2.4-hashing.md) | P0 | `unordered_map` internals, complement lookup, frequency counting, grouping keys, hash map + linked list | Two Sum (1), Valid Anagram (242), Group Anagrams (49), Longest Consecutive Sequence (128), Valid Sudoku (36), LRU Cache (146) | Ready |
| 2.5 | [Binary search](phase-2-arrays-and-strings/2.5-binary-search.md) | P0 | lower / upper bound template, rotated arrays, binary search on the answer, partitioning two arrays | Binary Search (704), Search Insert Position (35), Find First and Last Position (34), Search in Rotated Sorted Array (33), Koko Eating Bananas (875), Median of Two Sorted Arrays (4) | Ready |
| 2.6 | [Sorting & intervals](phase-2-arrays-and-strings/2.6-sorting-and-intervals.md) | P0 | `sort` and comparators, stable sort, counting / bucket sort, quickselect, merge intervals, sweep line | Meeting Rooms (252*), Merge Intervals (56), Insert Interval (57), Non-overlapping Intervals (435), Meeting Rooms II (253*), Kth Largest Element in an Array (215) | Ready |
| 2.7 | Matrix traversal | P1 | row / column index maths, layer-by-layer spiral, in-place rotation, in-place markers, simulation | Toeplitz Matrix (766), Spiral Matrix (54), Rotate Image (48), Set Matrix Zeroes (73), Search a 2D Matrix II (240), Game of Life (289) | Planned |
| 2.8 | Cyclic sort & in-place array tricks | P2 | values in range 1..n, cyclic placement, index-as-hash marking, Boyer-Moore voting, next permutation | Missing Number (268), Majority Element (169), Find All Numbers Disappeared in an Array (448), Find the Duplicate Number (287), Next Permutation (31), First Missing Positive (41) | Planned |
| 2.9 | String techniques | P1 | expand around centre, reverse-in-place tricks, parsing with overflow checks, `string` costs, building output efficiently | Longest Common Prefix (14), Reverse Words in a String (151), Longest Palindromic Substring (5), Palindromic Substrings (647), String to Integer (atoi) (8), Text Justification (68) | Planned |

**Interview questions:** Why does the two-pointer scan never miss the answer? When does a sliding window *not* work (negative numbers)? How do you avoid an infinite loop in binary search? Why is cyclic sort O(n) despite the inner loop? How do you rotate a matrix in place?

### Phase 3 - Linear Data Structures

| # | Pattern | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 3.1 | [Linked list](phase-3-linear-data-structures/3.1-linked-list.md) | P0 | dummy head, in-place reversal, fast and slow pointers, splitting and merging lists | Reverse Linked List (206), Merge Two Sorted Lists (21), Linked List Cycle II (142), Remove Nth Node From End of List (19), Reorder List (143), Reverse Nodes in k-Group (25) | Ready |
| 3.2 | [Stack & monotonic stack](phase-3-linear-data-structures/3.2-stack-and-monotonic-stack.md) | P0 | matching and nesting, expression evaluation, min stack, next greater / smaller element | Valid Parentheses (20), Min Stack (155), Evaluate Reverse Polish Notation (150), Daily Temperatures (739), Decode String (394), Largest Rectangle in Histogram (84) | Ready |
| 3.3 | [Queue & deque](phase-3-linear-data-structures/3.3-queue-and-deque.md) | P1 | queue from stacks, circular buffer, monotonic deque, deque-optimised DP | Implement Queue using Stacks (232), Number of Recent Calls (933), Design Circular Queue (622), Jump Game VI (1696), Sliding Window Maximum (239), Shortest Subarray with Sum at Least K (862) | Ready |
| 3.4 | [Heap & top-K](phase-3-linear-data-structures/3.4-heap-and-top-k.md) | P0 | binary heap, `priority_queue`, size-K heap, K-way merge, two heaps | Kth Largest Element in a Stream (703), Last Stone Weight (1046), K Closest Points to Origin (973), Top K Frequent Elements (347), Merge k Sorted Lists (23), Find Median from Data Stream (295) | Ready |

**Interview questions:** Prove Floyd's cycle detection finds the cycle start. Why is a monotonic stack O(n) despite the inner loop? Why a min-heap for the K *largest* elements? Heap or quickselect for top-K, and when?

### Phase 4 - Trees & Graphs

| # | Pattern | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 4.1 | [Binary tree traversals](phase-4-trees-and-graphs/4.1-binary-tree-traversals.md) | P0 | DFS orders, level-order BFS, "return info up" recursion, LCA, building a tree from traversals, serialisation | Maximum Depth of Binary Tree (104), Diameter of Binary Tree (543), Binary Tree Level Order Traversal (102), Lowest Common Ancestor of a Binary Tree (236), Construct Binary Tree from Preorder and Inorder Traversal (105), Binary Tree Maximum Path Sum (124) | Ready |
| 4.2 | Binary search tree | P1 | BST invariant, inorder = sorted, search / insert / delete, `map` and `set` as balanced BSTs | Search in a Binary Search Tree (700), Convert Sorted Array to BST (108), Validate BST (98), Kth Smallest Element in a BST (230), Lowest Common Ancestor of a BST (235), Delete Node in a BST (450) | Planned |
| 4.3 | Trie | P1 | prefix tree, wildcard search, trie + backtracking, bitwise trie | Implement Trie (208), Replace Words (648), Design Add and Search Words (211), Search Suggestions System (1268), Maximum XOR of Two Numbers (421), Word Search II (212) | Planned |
| 4.4 | [Graph BFS & DFS](phase-4-trees-and-graphs/4.4-graph-bfs-dfs.md) | P0 | representations, grids as graphs, multi-source BFS, cycle detection, bipartite check | Flood Fill (733), Number of Islands (200), Rotting Oranges (994), Clone Graph (133), Is Graph Bipartite? (785), Word Ladder (127) | Ready |
| 4.5 | [Topological sort](phase-4-trees-and-graphs/4.5-topological-sort.md) | P0 | in-degree, Kahn's algorithm, DFS postorder, three-colour cycle detection | Find the Town Judge (997), Course Schedule (207), Course Schedule II (210), Find Eventual Safe States (802), Minimum Height Trees (310), Alien Dictionary (269*) | Ready |
| 4.6 | Union-Find | P1 | path compression, union by size / rank, dynamic connectivity, grouping by equivalence | Find if Path Exists in Graph (1971), Number of Provinces (547), Redundant Connection (684), Accounts Merge (721), Satisfiability of Equality Equations (990), Remove Max Number of Edges to Keep Graph Fully Traversable (1579) | Planned |
| 4.7 | Shortest paths & MST | P1 | Dijkstra, 0-1 BFS, Kruskal, Prim; **[Senior]** Bellman-Ford, Floyd-Warshall, negative edges | Network Delay Time (743), Find the City With the Smallest Number of Neighbors (1334), Cheapest Flights Within K Stops (787), Min Cost to Connect All Points (1584), Path With Minimum Effort (1631), Minimum Cost to Make at Least One Valid Path in a Grid (1368) | Planned |

**Interview questions:** BFS or DFS, and why? Why must you mark a node visited when you enqueue it? Why does Dijkstra fail with negative edges? Union-Find or DFS for connectivity? When is a trie better than a hash set of words?

### Phase 5 - Recursion, Dynamic Programming & Greedy

| # | Pattern | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 5.1 | [Recursion & backtracking](phase-5-recursion-dp-and-greedy/5.1-recursion-and-backtracking.md) | P0 | choose / explore / un-choose, subsets vs. permutations, duplicates, pruning, grid backtracking | Subsets (78), Permutations (46), Combination Sum (39), Subsets II (90), Word Search (79), N-Queens (51) | Ready |
| 5.2 | [DP I: the method and 1D DP](phase-5-recursion-dp-and-greedy/5.2-dp-method-and-1d-dp.md) | P0 | state, recurrence, memoization vs. tabulation, take-or-skip, Kadane, LIS in O(n log n) | Climbing Stairs (70), House Robber (198), Maximum Subarray (53), Decode Ways (91), Word Break (139), Longest Increasing Subsequence (300) | Ready |
| 5.3 | DP II: grids and strings | P1 | grid paths, LCS family, edit distance, palindromic subsequences, pattern matching | Pascal's Triangle (118), Unique Paths (62), Longest Common Subsequence (1143), Longest Palindromic Subsequence (516), Edit Distance (72), Regular Expression Matching (10) | Planned |
| 5.4 | DP III: knapsack | P0 | 0/1 vs. unbounded, subset sum, combinations vs. permutations, loop direction and loop order | Partition Equal Subset Sum (416), Coin Change (322), Coin Change II (518), Target Sum (494), Combination Sum IV (377), Ones and Zeroes (474) | Planned |
| 5.5 | Greedy | P1 | greedy-choice property, exchange argument, greedy vs. DP, two-pass greedy | Assign Cookies (455), Best Time to Buy and Sell Stock II (122), Jump Game (55), Jump Game II (45), Gas Station (134), Candy (135) | Planned |
| 5.6 | Bit manipulation | P2 | two's complement, XOR tricks, `x & (x - 1)`, masks as sets, `__builtin_popcount` | Single Number (136), Number of 1 Bits (191), Counting Bits (338), Reverse Bits (190), Sum of Two Integers (371), Single Number II (137) | Planned |
| 5.7 | DP IV: state machines and intervals | P2 | per-day states (hold / sold / cooldown), interval DP over `[i, j]`, choosing the last operation, game DP | Best Time to Buy and Sell Stock with Cooldown (309), Best Time to Buy and Sell Stock with Transaction Fee (714), Minimum Score Triangulation of Polygon (1039), Best Time to Buy and Sell Stock III (123), Burst Balloons (312), Minimum Cost to Cut a Stick (1547) | Planned |

**Interview questions:** How do you know a problem is DP and not greedy? Why does the 0/1 knapsack inner loop run backwards? Top-down or bottom-up, and when? How do you avoid duplicate subsets? How do you model a cooldown in the DP state?

### Phase 6 - Math & Data Structure Design

| # | Pattern | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 6.1 | Math & number theory | P2 | GCD, sieve, modular arithmetic and `1e9 + 7`, fast power, overflow-safe arithmetic, big-number strings, random sampling (Fisher-Yates, reservoir, weighted pick), basic geometry | Happy Number (202), Greatest Common Divisor of Strings (1071), Count Primes (204), Multiply Strings (43), Random Pick with Weight (528), Max Points on a Line (149) | Planned |
| 6.2 | Data structure design | P1 | choosing a structure per operation, hash map + list / vector combos, versioned data, iterators, O(1) LFU | Design HashMap (706), Insert Delete GetRandom O(1) (380), Time Based Key-Value Store (981), Design Twitter (355), Flatten Nested List Iterator (341), LFU Cache (460) | Planned |

**Interview questions:** Why does Fisher-Yates give a uniform shuffle? How do you delete from an array-backed set in O(1)? How does an LFU cache keep every operation O(1)? How do you avoid overflow when computing `a * b % m`?

### Phase 7 - Advanced Topics [Senior]

| # | Pattern | Priority | Key concepts | Section 7 problems (LeetCode #) | Status |
| --- | --- | --- | --- | --- | --- |
| 7.1 | Segment tree & Fenwick tree | Senior | point update + range query, lazy propagation, coordinate compression, counting inversions, sweep line with ordered structures | Range Sum Query - Mutable (307), Count of Smaller Numbers After Self (315), Reverse Pairs (493), Create Sorted Array through Instructions (1649), My Calendar III (732), The Skyline Problem (218) | Planned |
| 7.2 | String algorithms | Senior | KMP prefix function, Z-function, rolling hash (Rabin-Karp), binary search + hashing | Find the Index of the First Occurrence in a String (28), Repeated DNA Sequences (187), Repeated String Match (686), Longest Happy Prefix (1392), Shortest Palindrome (214), Longest Duplicate Substring (1044) | Planned |
| 7.3 | Advanced graphs | Senior | weighted relations, state-space BFS, Eulerian paths (Hierholzer), bridges and articulation points (Tarjan), SCCs, binary lifting | Evaluate Division (399), Bus Routes (815), Sliding Puzzle (773), Reconstruct Itinerary (332), Critical Connections in a Network (1192), Find Critical and Pseudo-Critical Edges in MST (1489) | Planned |
| 7.4 | Advanced DP | Senior | tree DP, rerooting, bitmask DP, digit DP, meet in the middle | House Robber III (337), Partition to K Equal Sum Subsets (698), Binary Tree Cameras (968), Sum of Distances in Tree (834), Shortest Path Visiting All Nodes (847), Number of Digit One (233) | Planned |

**Interview questions:** Fenwick tree or segment tree, and when? Why does KMP never move the text pointer backwards? What makes an edge a bridge? For which values of n is bitmask DP feasible?

---

## Pattern cheat sheet

The fastest way to find the right doc from a phrase in the problem statement.

| If the problem says... | Think | Doc |
| --- | --- | --- |
| "split in half", "combine answers of subproblems" | Divide and conquer | 1.4 |
| "sorted array", "pair / triplet with sum", "in-place" | Two pointers | [2.1](phase-2-arrays-and-strings/2.1-two-pointers.md) |
| "longest / shortest **contiguous** subarray or substring with ..." | Sliding window | [2.2](phase-2-arrays-and-strings/2.2-sliding-window.md) |
| "sum of a range", "subarray sum equals K", negatives allowed | Prefix sum (+ hash map) | [2.3](phase-2-arrays-and-strings/2.3-prefix-sum.md) |
| "have we seen this before", "count occurrences", "group by" | Hashing | [2.4](phase-2-arrays-and-strings/2.4-hashing.md) |
| "sorted", "O(log n)", "minimum value such that ... is possible" | Binary search | [2.5](phase-2-arrays-and-strings/2.5-binary-search.md) |
| "intervals", "overlap", "meetings", "Kth largest" | Sorting & intervals | [2.6](phase-2-arrays-and-strings/2.6-sorting-and-intervals.md) |
| "matrix", "spiral", "rotate in place", "simulate the board" | Matrix traversal | 2.7 |
| "numbers in range 1..n", "missing / duplicate", "O(1) extra space" | Cyclic sort | 2.8 |
| "palindromic substring", "parse", "reverse the words" | String techniques | 2.9 |
| "linked list", "cycle", "middle", "reverse" | Linked list | [3.1](phase-3-linear-data-structures/3.1-linked-list.md) |
| "matching brackets", "next greater / smaller element" | Stack / monotonic stack | [3.2](phase-3-linear-data-structures/3.2-stack-and-monotonic-stack.md) |
| "maximum of every window of size K" | Monotonic deque | [3.3](phase-3-linear-data-structures/3.3-queue-and-deque.md) |
| "top K", "K closest", "median of a stream", "merge K sorted" | Heap | 3.4 |
| "binary tree", "depth", "path", "ancestor" | Tree DFS / BFS | 4.1 |
| "BST", "sorted order", "floor / ceiling of a key" | BST, `map` / `set` | 4.2 |
| "prefix", "dictionary of words", "autocomplete" | Trie | 4.3 |
| "grid", "islands", "connected", "fewest steps" | Graph BFS / DFS | [4.4](phase-4-trees-and-graphs/4.4-graph-bfs-dfs.md) |
| "prerequisites", "dependencies", "valid order" | Topological sort | 4.5 |
| "groups merge over time", "are X and Y connected", "redundant edge" | Union-Find | 4.6 |
| "weighted graph", "cheapest / fastest path", "connect all points" | Shortest paths / MST | 4.7 |
| "all combinations / permutations / subsets", "generate every ..." | Backtracking | [5.1](phase-5-recursion-dp-and-greedy/5.1-recursion-and-backtracking.md) |
| "number of ways", "minimum cost", "can you reach", choices overlap | Dynamic programming | 5.2, 5.3, 5.4 |
| "maximum / minimum" where a local best choice is provably safe | Greedy | 5.5 |
| "appears once", "without extra space", "power of two", XOR | Bit manipulation | 5.6 |
| "buy and sell with cooldown / fee / at most K transactions" | State machine DP | 5.7 |
| "burst / merge / cut", the order of operations on a range matters | Interval DP | 5.7 |
| "prime", "gcd", "modulo 10^9 + 7", "random pick", "shuffle" | Math & number theory | 6.1 |
| "design a class", "O(1) per operation", "iterator" | Data structure design | 6.2 |
| "range query with updates", "count smaller elements to the right" | Segment / Fenwick tree | 7.1 |
| "find the pattern in the text", "repeated / duplicate substring" | String algorithms | 7.2 |
| "critical edge", "use every edge once", "states of a puzzle" | Advanced graphs | 7.3 |
| "n <= 20, choose a subset", "answer per node depends on its subtree", "count numbers <= N with a digit property" | Advanced DP | 7.4 |

---

## Checkpoints

Do each checkpoint at the end of its phase. These problems are **not** solved in any doc, and the pattern is deliberately hidden. Solve them in timed sets of two problems in 60 minutes, then open the answer key.

### Checkpoint 2 - Arrays & Strings

Squares of a Sorted Array (977), Set Mismatch (645), Fruit Into Baskets (904), Subarray Sums Divisible by K (974), Find Minimum in Rotated Sorted Array (153), Minimum Number of Arrows to Burst Balloons (452), Spiral Matrix II (59), Zigzag Conversion (6)

<details>
<summary>Answer key</summary>

977 -> 2.1 two pointers from both ends. 645 -> 2.8 index marking. 904 -> 2.2 at-most-K window. 974 -> 2.3 prefix sum + count of remainders. 153 -> 2.5 binary search against the last element. 452 -> 2.6 sort by end, greedy. 59 -> 2.7 layer-by-layer spiral. 6 -> 2.9 simulate row by row.

</details>

### Checkpoint 3 - Linear Data Structures

Palindrome Linked List (234), Asteroid Collision (735), Online Stock Span (901), Task Scheduler (621), Kth Smallest Element in a Sorted Matrix (378), Constrained Subsequence Sum (1425)

<details>
<summary>Answer key</summary>

234 -> 3.1 find the middle, reverse the second half. 735 -> 3.2 stack. 901 -> 3.2 monotonic stack with counts. 621 -> 3.4 max-heap (or the counting formula). 378 -> 3.4 K-way merge, or 2.5 binary search on the value. 1425 -> 3.3 monotonic deque over DP values.

</details>

### Checkpoint 4 - Trees & Graphs

Same Tree (100), Two Sum IV - Input is a BST (653), Binary Tree Right Side View (199), Map Sum Pairs (677), Pacific Atlantic Water Flow (417), Number of Operations to Make Network Connected (1319), Path with Maximum Probability (1514), Longest Increasing Path in a Matrix (329)

<details>
<summary>Answer key</summary>

100 -> 4.1 parallel DFS. 653 -> 4.2 inorder + two pointers, or a hash set. 199 -> 4.1 level-order BFS. 677 -> 4.3 trie storing sums. 417 -> 4.4 multi-source BFS from each ocean. 1319 -> 4.6 Union-Find, count components. 1514 -> 4.7 Dijkstra with a max-heap. 329 -> 4.5 topological order on the implicit DAG, or DFS + memo.

</details>

### Checkpoint 5 - Recursion, DP & Greedy

Power of Two (231), Letter Combinations of a Phone Number (17), Palindrome Partitioning (131), Maximum Product Subarray (152), Interleaving String (97), Last Stone Weight II (1049), Partition Labels (763), Best Time to Buy and Sell Stock IV (188)

<details>
<summary>Answer key</summary>

231 -> 5.6 `x & (x - 1)`. 17 -> 5.1 backtracking. 131 -> 5.1 backtracking with a palindrome check. 152 -> 5.2 track both max and min. 97 -> 5.3 2D string DP. 1049 -> 5.4 subset sum closest to half. 763 -> 5.5 greedy on last occurrence. 188 -> 5.7 state machine with K transactions.

</details>

### Checkpoint 6 - Math & Design

Excel Sheet Column Number (171), Shuffle an Array (384), Design Browser History (1472), Snapshot Array (1146)

<details>
<summary>Answer key</summary>

171 -> 6.1 base-26 conversion. 384 -> 6.1 Fisher-Yates. 1472 -> 6.2 vector + cursor. 1146 -> 6.2 per-index version history + 2.5 binary search.

</details>

### Checkpoint 7 - Advanced [Senior]

Repeated Substring Pattern (459), Count of Range Sum (327), Smallest Sufficient Team (1125), Valid Arrangement of Pairs (2097)

<details>
<summary>Answer key</summary>

459 -> 7.2 prefix function. 327 -> 7.1 Fenwick tree over compressed prefix sums (or merge sort). 1125 -> 7.4 bitmask DP over skills. 2097 -> 7.3 Eulerian path with Hierholzer.

</details>

---

## Study Schedules

Budget about **4.5 hours per pattern doc** (1 hour reading, six problems at about 35 minutes each, 30 minutes of recap) and about 2 hours per concept doc. Re-solves come out of the same weekly budget.

### 3-Week Crash Track (~3 hrs/day)

P0 topics only. Solve problems 1 to 4 in each doc, and 5 to 6 only if time allows.

| Days | Focus |
| --- | --- |
| 1 | 1.1, 1.3 (skim 1.2 as a reference) |
| 2 to 7 | 2.1, 2.2, 2.3, 2.4, 2.5, 2.6 (one per day) |
| 8 to 10 | 3.1, 3.2, 3.4 |
| 11 to 13 | 4.1, 4.4, 4.5 |
| 14 | Re-solve every problem from weeks 1 and 2 that you could not finish cold |
| 15 to 17 | 5.1, 5.2, 5.4 |
| 18 to 20 | Checkpoints 2 to 5 (P0 patterns only) and one mock interview per day |
| 21 | One-page summaries of every P0 doc |

### 12-Week Standard Track (~2 hrs/day)

Phases 1 to 6: everything needed for the SDE II bar.

| Week | Focus | Deliverable |
| --- | --- | --- |
| 1 | Phase 1, 2.1 | Complexity cheat sheet; recursion and two-pointer templates from memory |
| 2 | 2.2, 2.3, 2.4 | Window, prefix-sum and hash map templates from memory |
| 3 | 2.5, 2.6, 2.7 | Binary search template without off-by-one errors |
| 4 | 2.8, 2.9, Checkpoint 2 | All Phase 2 problems re-solved cold |
| 5 | 3.1, 3.2, 3.3 | Linked list and monotonic stack problems without notes |
| 6 | 3.4, Checkpoint 3, 4.1 | Heap templates; tree "return info up" recipe |
| 7 | 4.2, 4.3, 4.4 | BFS / DFS on a grid without notes |
| 8 | 4.5, 4.6, 4.7 | Kahn, Union-Find and Dijkstra templates from memory |
| 9 | Checkpoint 4, 5.1, 5.2 | Backtracking template; state and recurrence written before every DP |
| 10 | 5.3, 5.4, 5.5 | Knapsack loop rules explained out loud |
| 11 | 5.6, 5.7, Checkpoint 5 | All DP problems re-solved cold |
| 12 | 6.1, 6.2, Checkpoint 6 | Two mock interviews; one-page summaries reviewed |

### 16-Week Senior Track (~2 hrs/day)

Weeks 1 to 12 as Standard, plus:

| Week | Focus |
| --- | --- |
| 13 | 7.1, 7.2 |
| 14 | 7.3, 7.4 |
| 15 | Checkpoint 7; every Hard problem in section 7 of each doc re-solved with a 35 minute timer; every **[Senior]** question in section 9 |
| 16 | Two mock interviews per day; for each problem, practise the follow-ups (scale it, stream it, make it concurrent, reduce the memory) |

---

## Master Question Bank

Follow-ups asked after almost any DSA problem:

1. What is the time and space complexity, and can either be improved?
2. Which edge cases did you consider (empty input, one element, duplicates, negatives, overflow)?
3. Walk me through your code on this input.
4. What if the input does not fit in memory, or arrives as a stream?
5. What if the array is already sorted? What if it is not?
6. Can you do it in place, or in one pass?
7. How would you test this function?
8. How does the solution change if this is called millions of times? (precompute, cache, a better data structure) **[Senior]**
9. How would you make it thread-safe or parallelise it? **[Senior]**

### Amazon OA practice

[Open the 12-question practice set](Amazon-OA/README.md) for step-by-step explanations, diagrams and C++17 solutions.

| Question | Pattern | C++17 |
|---|---|---|
| [Q01. Lexicographically Largest Identifier](Amazon-OA/01-Largest-Identifier/README.md) | Greedy · recursive ranges | [Code](Amazon-OA/01-Largest-Identifier/solution.cpp) |
| [Q02. Lexicographically Smallest Negated Permutation](Amazon-OA/02-Lexicographically-Smallest-Negated-Permutation/README.md) | Greedy · parity · two pointers | [Code](Amazon-OA/02-Lexicographically-Smallest-Negated-Permutation/solution.cpp) |
| [Q03. Find Security Level](Amazon-OA/03-Find-Security-Level/README.md) | Prefix sums · modular arithmetic · sliding window | [Code](Amazon-OA/03-Find-Security-Level/solution.cpp) |
| [Q04. Maximum Balanced Shipments](Amazon-OA/04-Maximum-Balanced-Shipments/README.md) | Greedy · earliest finish · full-coverage follow-up | [Code](Amazon-OA/04-Maximum-Balanced-Shipments/solution.cpp) |
| [Q05. Maximize Machine Strength](Amazon-OA/05-Maximize-Machine-Strength/README.md) | Greedy · two smallest values | [Code](Amazon-OA/05-Maximize-Machine-Strength/solution.cpp) |
| [Q06. Maximum Sum With Row Restrictions](Amazon-OA/06-Maximum-Sum-With-Row-Restrictions/README.md) | Two bounded min-heaps | [Code](Amazon-OA/06-Maximum-Sum-With-Row-Restrictions/solution.cpp) |
| [Q07. Total System Vulnerability](Amazon-OA/07-Total-System-Vulnerability/README.md) | Monotonic stack · contribution counting | [Code](Amazon-OA/07-Total-System-Vulnerability/solution.cpp) |
| [Q08. Maximum Coins From K Consecutive Bags](Amazon-OA/08-Maximum-Coins/README.md) | Sparse intervals · prefix sums · binary search | [Code](Amazon-OA/08-Maximum-Coins/solution.cpp) |
| [Q09. Smallest Base Segment](Amazon-OA/09-Smallest-Base-Segment/README.md) | Binary search on the answer · frequencies | [Code](Amazon-OA/09-Smallest-Base-Segment/solution.cpp) |
| [Q10. Minimum Grid Inconvenience](Amazon-OA/10-Minimum-Grid-Inconvenience/README.md) | Multi-source BFS · binary search · bounding box | [Code](Amazon-OA/10-Minimum-Grid-Inconvenience/solution.cpp) |
| [Q11. House Robber II](Amazon-OA/11-House-Robber-II/README.md) | Dynamic programming · circular adjacency | [Code](Amazon-OA/11-House-Robber-II/solution.cpp) |
| [Q12. Maximize Shipment Order](Amazon-OA/12-Maximize-Shipment-Order/README.md) | Lexicographic order · fixed-length window | [Code](Amazon-OA/12-Maximize-Shipment-Order/solution.cpp) |

---

## Progress tracker

### Phase 1 - Foundations

- [ ] [1.1 Complexity analysis](phase-1-foundations/1.1-complexity-analysis.md)
- [ ] 1.2 C++ STL for interviews
- [ ] 1.3 How to approach a coding round
- [ ] 1.4 Recursion & divide and conquer

### Phase 2 - Arrays & Strings

- [ ] [2.1 Two pointers](phase-2-arrays-and-strings/2.1-two-pointers.md)
- [ ] [2.2 Sliding window](phase-2-arrays-and-strings/2.2-sliding-window.md)
- [ ] [2.3 Prefix sum](phase-2-arrays-and-strings/2.3-prefix-sum.md)
- [ ] [2.4 Hashing](phase-2-arrays-and-strings/2.4-hashing.md)
- [ ] [2.5 Binary search](phase-2-arrays-and-strings/2.5-binary-search.md)
- [ ] [2.6 Sorting & intervals](phase-2-arrays-and-strings/2.6-sorting-and-intervals.md)
- [ ] 2.7 Matrix traversal
- [ ] 2.8 Cyclic sort & in-place array tricks
- [ ] 2.9 String techniques
- [ ] Checkpoint 2

### Phase 3 - Linear Data Structures

- [ ] [3.1 Linked list](phase-3-linear-data-structures/3.1-linked-list.md)
- [ ] [3.2 Stack & monotonic stack](phase-3-linear-data-structures/3.2-stack-and-monotonic-stack.md)
- [ ] [3.3 Queue & deque](phase-3-linear-data-structures/3.3-queue-and-deque.md)
- [ ] [3.4 Heap & top-K](phase-3-linear-data-structures/3.4-heap-and-top-k.md)
- [ ] Checkpoint 3

### Phase 4 - Trees & Graphs

- [ ] [4.1 Binary tree traversals](phase-4-trees-and-graphs/4.1-binary-tree-traversals.md)
- [ ] 4.2 Binary search tree
- [ ] 4.3 Trie
- [ ] [4.4 Graph BFS & DFS](phase-4-trees-and-graphs/4.4-graph-bfs-dfs.md)
- [ ] [4.5 Topological sort](phase-4-trees-and-graphs/4.5-topological-sort.md)
- [ ] 4.6 Union-Find
- [ ] 4.7 Shortest paths & MST
- [ ] Checkpoint 4

### Phase 5 - Recursion, DP & Greedy

- [ ] [5.1 Recursion & backtracking](phase-5-recursion-dp-and-greedy/5.1-recursion-and-backtracking.md)
- [ ] [5.2 DP I: the method and 1D DP](phase-5-recursion-dp-and-greedy/5.2-dp-method-and-1d-dp.md)
- [ ] 5.3 DP II: grids and strings
- [ ] 5.4 DP III: knapsack
- [ ] 5.5 Greedy
- [ ] 5.6 Bit manipulation
- [ ] 5.7 DP IV: state machines and intervals
- [ ] Checkpoint 5

### Phase 6 - Math & Data Structure Design

- [ ] 6.1 Math & number theory
- [ ] 6.2 Data structure design
- [ ] Checkpoint 6

### Phase 7 - Advanced Topics [Senior]

- [ ] 7.1 Segment tree & Fenwick tree
- [ ] 7.2 String algorithms
- [ ] 7.3 Advanced graphs
- [ ] 7.4 Advanced DP
- [ ] Checkpoint 7

| Phase | Topics | Section 7 problems |
| --- | --- | --- |
| 1. Foundations | 4 | 6 |
| 2. Arrays & Strings | 9 | 54 |
| 3. Linear Data Structures | 4 | 24 |
| 4. Trees & Graphs | 7 | 42 |
| 5. Recursion, DP & Greedy | 7 | 42 |
| 6. Math & Design | 2 | 12 |
| 7. Advanced [Senior] | 4 | 24 |
| **Total** | **37** | **204** |
