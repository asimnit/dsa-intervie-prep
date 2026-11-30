# Data Structures & Algorithms (DSA) Interview Prep

Study material for the coding / DSA rounds of Software Engineer interviews, organised by **pattern** rather than by a long list of unrelated problems.

Content targets both mid-level (SDE II) and senior (SDE III / Staff) bars. Senior-leaning material is marked with **[Senior]**. All code is **C++17**, written the way you would write it in an interview (`class Solution`, STL only).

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

There are thousands of practice problems but only about two dozen underlying techniques. An interview problem is almost always a known pattern in a new costume. Each doc in this repo teaches one pattern, shows how to **recognise** it from the problem statement, gives a reusable **C++ template**, and then solves the **problems that actually get asked** for that pattern.

## How to use this repo

1. Read [1.3 How to approach a coding round](phase-1-foundations/1.3-how-to-approach-a-coding-round.md) first. It contains the pattern-recognition flowchart for the whole repo.
2. Work through the phases in order, or pick a track from [Study Schedules](#study-schedules).
3. For every problem inside a doc: read only the **Problem** and **Example**, attempt it yourself with a 25 minute timer, *then* read the solution.
4. Re-solve each problem from a blank editor a few days later. Recognition comes from repetition.
5. Tick the checkboxes below as you go.

## What every pattern doc contains

| Section | What it gives you |
| --- | --- |
| 1. The idea | Intuition and an everyday analogy |
| 2. When to use it | Signals in the problem statement that point to this pattern |
| 3. How it works | A worked example with diagrams and a dry-run table |
| 4. C++ templates | Reusable skeletons, one per variant |
| 5. Complexity | Time and space per variant, with the reason |
| 6. Variations | Sub-patterns and a decision flowchart |
| 7. Interview problems with solutions | Six real problems, easy to hard: brute force, key insight, approach, dry run, full C++ solution, complexity, follow-ups |
| 8. Common pitfalls | The bugs people actually write |
| 9. Interview questions with model answers | Conceptual and follow-up questions |
| 10. More practice | Extra problems with one-line hints |
| 11. One-page summary | Revision table for the night before |

---

## Topic Catalog

Tick boxes as topics are completed.

### Phase 1 - Foundations

| # | Topic | Key points | Done |
| --- | --- | --- | --- |
| 1.1 | [Complexity analysis](phase-1-foundations/1.1-complexity-analysis.md) | Big-O, amortized cost, recursion cost, reading constraints to guess the target complexity | [ ] |
| 1.2 | [C++ STL for interviews](phase-1-foundations/1.2-cpp-stl-for-interviews.md) | containers and their costs, iterators, algorithms, comparators, overflow and other C++ traps | [ ] |
| 1.3 | [How to approach a coding round](phase-1-foundations/1.3-how-to-approach-a-coding-round.md) | the 6-step framework, time budget, pattern-recognition flowchart, what to say out loud | [ ] |

**Interview questions:** What is the amortized cost of `push_back`? When is `unordered_map` O(n)? With n up to 10^5, which complexities are acceptable?

### Phase 2 - Arrays & Strings

| # | Pattern | Key points | Problems solved | Done |
| --- | --- | --- | --- | --- |
| 2.1 | [Two pointers](phase-2-arrays-and-strings/2.1-two-pointers.md) | opposite ends, read/write pointers, three pointers | Two Sum II, 3Sum, Container With Most Water, Trapping Rain Water | [ ] |
| 2.2 | [Sliding window](phase-2-arrays-and-strings/2.2-sliding-window.md) | fixed window, longest / shortest valid window, at-most-K counting | Longest Substring Without Repeating Characters, Minimum Window Substring | [ ] |
| 2.3 | [Prefix sum](phase-2-arrays-and-strings/2.3-prefix-sum.md) | range queries, prefix sum + hash map, 2D prefix, difference array | Subarray Sum Equals K, Product of Array Except Self | [ ] |
| 2.4 | [Hashing](phase-2-arrays-and-strings/2.4-hashing.md) | `unordered_map` internals, complement lookup, frequency count, grouping, design | Two Sum, Group Anagrams, Longest Consecutive Sequence, LRU Cache | [ ] |
| 2.5 | [Binary search](phase-2-arrays-and-strings/2.5-binary-search.md) | lower / upper bound template, rotated arrays, binary search on the answer | Search in Rotated Sorted Array, Koko Eating Bananas, Median of Two Sorted Arrays | [ ] |
| 2.6 | [Sorting & intervals](phase-2-arrays-and-strings/2.6-sorting-and-intervals.md) | `sort` and comparators, quickselect, merge intervals, sweep line | Merge Intervals, Meeting Rooms II, Kth Largest Element | [ ] |

**Interview questions:** Why does the two-pointer scan never miss the answer? When does a sliding window *not* work (negative numbers)? How do you avoid an infinite loop in binary search?

### Phase 3 - Linear Data Structures

| # | Pattern | Key points | Problems solved | Done |
| --- | --- | --- | --- | --- |
| 3.1 | [Linked list](phase-3-linear-data-structures/3.1-linked-list.md) | dummy head, in-place reversal, fast and slow pointers | Reverse Linked List, Linked List Cycle, Reorder List, Reverse Nodes in k-Group | [ ] |
| 3.2 | [Stack & monotonic stack](phase-3-linear-data-structures/3.2-stack-and-monotonic-stack.md) | matching and nesting, expression evaluation, next greater element | Valid Parentheses, Daily Temperatures, Largest Rectangle in Histogram | [ ] |
| 3.3 | [Queue & deque](phase-3-linear-data-structures/3.3-queue-and-deque.md) | queue from stacks, circular buffer, monotonic deque | Sliding Window Maximum, Shortest Subarray with Sum at Least K | [ ] |
| 3.4 | [Heap & top-K](phase-3-linear-data-structures/3.4-heap-and-top-k.md) | binary heap, `priority_queue`, size-K heap, K-way merge, two heaps | K Closest Points, Top K Frequent, Find Median from Data Stream | [ ] |

**Interview questions:** Prove Floyd's cycle detection finds the cycle start. Why is a monotonic stack O(n) despite the inner loop? Why a min-heap for the K *largest* elements?

### Phase 4 - Trees & Graphs

| # | Pattern | Key points | Problems solved | Done |
| --- | --- | --- | --- | --- |
| 4.1 | [Binary tree traversals](phase-4-trees-and-graphs/4.1-binary-tree-traversals.md) | DFS orders, level-order BFS, "return info up" recursion, LCA | Level Order Traversal, Diameter, Lowest Common Ancestor, Maximum Path Sum | [ ] |
| 4.2 | [Binary search tree](phase-4-trees-and-graphs/4.2-binary-search-tree.md) | BST invariant, inorder = sorted, insert / delete, `map` and `set` | Validate BST, Kth Smallest, Delete Node in a BST | [ ] |
| 4.3 | [Trie](phase-4-trees-and-graphs/4.3-trie.md) | prefix tree, wildcard search, trie + backtracking, bitwise trie | Implement Trie, Add and Search Words, Word Search II | [ ] |
| 4.4 | [Graph BFS & DFS](phase-4-trees-and-graphs/4.4-graph-bfs-dfs.md) | representations, grids as graphs, multi-source BFS, cycle detection, bipartite | Number of Islands, Rotting Oranges, Word Ladder | [ ] |
| 4.5 | [Topological sort](phase-4-trees-and-graphs/4.5-topological-sort.md) | Kahn's algorithm, DFS postorder, cycle detection in a DAG | Course Schedule I and II, Alien Dictionary | [ ] |
| 4.6 | [Union-Find](phase-4-trees-and-graphs/4.6-union-find.md) | path compression, union by rank, dynamic connectivity | Redundant Connection, Accounts Merge | [ ] |
| 4.7 | **[Senior]** [Shortest paths & MST](phase-4-trees-and-graphs/4.7-shortest-paths-and-mst.md) | Dijkstra, Bellman-Ford, Floyd-Warshall, 0-1 BFS, Kruskal, Prim | Network Delay Time, Cheapest Flights Within K Stops, Min Cost to Connect All Points | [ ] |

**Interview questions:** BFS or DFS, and why? Why must you mark a node visited when you enqueue it? Why does Dijkstra fail with negative edges? Union-Find or DFS for connectivity?

### Phase 5 - Recursion, Dynamic Programming & Greedy

| # | Pattern | Key points | Problems solved | Done |
| --- | --- | --- | --- | --- |
| 5.1 | [Recursion & backtracking](phase-5-recursion-dp-and-greedy/5.1-recursion-and-backtracking.md) | choose / explore / un-choose, subsets vs. permutations, duplicates, pruning | Subsets, Permutations, Combination Sum, N-Queens | [ ] |
| 5.2 | [DP I: the method and 1D DP](phase-5-recursion-dp-and-greedy/5.2-dp-1d.md) | state, recurrence, memoization vs. tabulation, take-or-skip, LIS | House Robber, Word Break, Longest Increasing Subsequence | [ ] |
| 5.3 | [DP II: grids and strings](phase-5-recursion-dp-and-greedy/5.3-dp-2d-grids-and-strings.md) | grid paths, LCS family, edit distance, palindromes, interval DP | Longest Common Subsequence, Edit Distance | [ ] |
| 5.4 | [DP III: knapsack](phase-5-recursion-dp-and-greedy/5.4-dp-knapsack.md) | 0/1 vs. unbounded, subset sum, combinations vs. permutations, state machines | Partition Equal Subset Sum, Coin Change I and II, Target Sum | [ ] |
| 5.5 | [Greedy](phase-5-recursion-dp-and-greedy/5.5-greedy.md) | greedy-choice property, exchange argument, greedy vs. DP | Jump Game, Gas Station, Candy | [ ] |
| 5.6 | [Bit manipulation](phase-5-recursion-dp-and-greedy/5.6-bit-manipulation.md) | XOR tricks, `x & (x - 1)`, bitmask as a set | Single Number, Counting Bits, Sum of Two Integers | [ ] |

**Interview questions:** How do you know a problem is DP and not greedy? Why does the 0/1 knapsack inner loop run backwards? Top-down or bottom-up, and when? How do you avoid duplicate subsets?

---

## Pattern cheat sheet

The fastest way to find the right doc from a phrase in the problem statement.

| If the problem says... | Think | Doc |
| --- | --- | --- |
| "sorted array", "pair / triplet with sum", "in-place" | Two pointers | [2.1](phase-2-arrays-and-strings/2.1-two-pointers.md) |
| "longest / shortest **contiguous** subarray or substring with ..." | Sliding window | [2.2](phase-2-arrays-and-strings/2.2-sliding-window.md) |
| "sum of a range", "subarray sum equals K", negatives allowed | Prefix sum (+ hash map) | [2.3](phase-2-arrays-and-strings/2.3-prefix-sum.md) |
| "have we seen this before", "count occurrences", "group by" | Hashing | [2.4](phase-2-arrays-and-strings/2.4-hashing.md) |
| "sorted", "O(log n)", "minimum value such that ... is possible" | Binary search | [2.5](phase-2-arrays-and-strings/2.5-binary-search.md) |
| "intervals", "overlap", "meetings", "Kth largest" | Sorting & intervals | [2.6](phase-2-arrays-and-strings/2.6-sorting-and-intervals.md) |
| "linked list", "cycle", "middle", "reverse" | Linked list | [3.1](phase-3-linear-data-structures/3.1-linked-list.md) |
| "matching brackets", "next greater / smaller element" | Stack / monotonic stack | [3.2](phase-3-linear-data-structures/3.2-stack-and-monotonic-stack.md) |
| "maximum of every window of size K" | Monotonic deque | [3.3](phase-3-linear-data-structures/3.3-queue-and-deque.md) |
| "top K", "K closest", "median of a stream", "merge K sorted" | Heap | [3.4](phase-3-linear-data-structures/3.4-heap-and-top-k.md) |
| "binary tree", "depth", "path", "ancestor" | Tree DFS / BFS | [4.1](phase-4-trees-and-graphs/4.1-binary-tree-traversals.md) |
| "BST", "sorted order", "floor / ceiling of a key" | BST, `map` / `set` | [4.2](phase-4-trees-and-graphs/4.2-binary-search-tree.md) |
| "prefix", "dictionary of words", "autocomplete" | Trie | [4.3](phase-4-trees-and-graphs/4.3-trie.md) |
| "grid", "islands", "connected", "fewest steps" | Graph BFS / DFS | [4.4](phase-4-trees-and-graphs/4.4-graph-bfs-dfs.md) |
| "prerequisites", "dependencies", "valid order" | Topological sort | [4.5](phase-4-trees-and-graphs/4.5-topological-sort.md) |
| "groups merge over time", "are X and Y connected", "redundant edge" | Union-Find | [4.6](phase-4-trees-and-graphs/4.6-union-find.md) |
| "weighted graph", "cheapest / fastest path", "connect all points" | Shortest paths / MST | [4.7](phase-4-trees-and-graphs/4.7-shortest-paths-and-mst.md) |
| "all combinations / permutations / subsets", "generate every ..." | Backtracking | [5.1](phase-5-recursion-dp-and-greedy/5.1-recursion-and-backtracking.md) |
| "number of ways", "minimum cost", "can you reach", choices overlap | Dynamic programming | [5.2](phase-5-recursion-dp-and-greedy/5.2-dp-1d.md), [5.3](phase-5-recursion-dp-and-greedy/5.3-dp-2d-grids-and-strings.md), [5.4](phase-5-recursion-dp-and-greedy/5.4-dp-knapsack.md) |
| "maximum / minimum" where a local best choice is provably safe | Greedy | [5.5](phase-5-recursion-dp-and-greedy/5.5-greedy.md) |
| "appears once", "without extra space", "power of two", XOR | Bit manipulation | [5.6](phase-5-recursion-dp-and-greedy/5.6-bit-manipulation.md) |

---

## Study Schedules

### 6-Week Standard Track (~1.5 hrs/day)

| Week | Focus | Deliverable |
| --- | --- | --- |
| 1 | Phase 1 + 2.1 to 2.3 | Complexity cheat sheet; two-pointer, window and prefix-sum templates from memory |
| 2 | 2.4 to 2.6 + Phase 3 | Binary search template; monotonic stack and heap problems re-solved cold |
| 3 | 4.1 to 4.4 | Tree recursion recipe; BFS / DFS on a grid without notes |
| 4 | 4.5 to 4.7 + 5.1 | Topological sort, Union-Find and Dijkstra templates; backtracking template |
| 5 | 5.2 to 5.4 | State and recurrence written out for every DP problem before coding |
| 6 | 5.5, 5.6 + revision | Timed mixed sets (2 problems in 60 min), one-page summaries |

### 2-Week Crash Track (~3 hrs/day)

| Days | Focus |
| --- | --- |
| 1 | 1.1, 1.3 (skim 1.2 as a reference) |
| 2 to 4 | 2.1, 2.2, 2.4, 2.5 |
| 5 to 6 | 3.1, 3.2, 3.4 |
| 7 to 9 | 4.1, 4.4, 4.5 |
| 10 to 12 | 5.1, 5.2, 5.4 |
| 13 to 14 | Timed mixed sets, review the one-page summaries |

### 8-Week Senior Track

Weeks 1 to 6 as Standard, plus:

| Week | Focus |
| --- | --- |
| 7 | All hard problems in section 7 of each doc, re-solved with a 35 minute timer; **[Senior]** questions in section 9 |
| 8 | Mock interviews; for each solved problem, practise the follow-ups (scale it, stream it, make it concurrent, reduce the memory) |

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

---

## Progress Summary

| Phase | Topics | Done |
| --- | --- | --- |
| 1. Foundations | 3 | 0 |
| 2. Arrays & Strings | 6 | 0 |
| 3. Linear Data Structures | 4 | 0 |
| 4. Trees & Graphs | 7 | 0 |
| 5. Recursion, DP & Greedy | 6 | 0 |
| **Total** | **26** | **0** |
