# Amazon OA practice

These are the 12 problems from our practice sessions. The chapters use original explanations and worked examples. Links inside each chapter point to the matching exercise or a public equivalent. The list is a study record and makes no claim about which questions appear in a live assessment.

Read the question and try the example first. If you get stuck, follow the diagrams through the key decision, then try implementing it before looking at section 9.

| Question | Pattern | C++17 |
|---|---|---|
| [Q01. Lexicographically Largest Identifier](01-Largest-Identifier/README.md) | Greedy · recursive ranges | [Code](01-Largest-Identifier/solution.cpp) |
| [Q02. Lexicographically Smallest Negated Permutation](02-Lexicographically-Smallest-Negated-Permutation/README.md) | Greedy · parity · two pointers | [Code](02-Lexicographically-Smallest-Negated-Permutation/solution.cpp) |
| [Q03. Find Security Level](03-Find-Security-Level/README.md) | Prefix sums · modular arithmetic · sliding window | [Code](03-Find-Security-Level/solution.cpp) |
| [Q04. Maximum Balanced Shipments](04-Maximum-Balanced-Shipments/README.md) | Greedy · earliest finish · full-coverage follow-up | [Code](04-Maximum-Balanced-Shipments/solution.cpp) |
| [Q05. Maximize Machine Strength](05-Maximize-Machine-Strength/README.md) | Greedy · two smallest values | [Code](05-Maximize-Machine-Strength/solution.cpp) |
| [Q06. Maximum Sum With Row Restrictions](06-Maximum-Sum-With-Row-Restrictions/README.md) | Two bounded min-heaps | [Code](06-Maximum-Sum-With-Row-Restrictions/solution.cpp) |
| [Q07. Total System Vulnerability](07-Total-System-Vulnerability/README.md) | Monotonic stack · contribution counting | [Code](07-Total-System-Vulnerability/solution.cpp) |
| [Q08. Maximum Coins From K Consecutive Bags](08-Maximum-Coins/README.md) | Sparse intervals · prefix sums · binary search | [Code](08-Maximum-Coins/solution.cpp) |
| [Q09. Smallest Base Segment](09-Smallest-Base-Segment/README.md) | Binary search on the answer · frequencies | [Code](09-Smallest-Base-Segment/solution.cpp) |
| [Q10. Minimum Grid Inconvenience](10-Minimum-Grid-Inconvenience/README.md) | Multi-source BFS · binary search · bounding box | [Code](10-Minimum-Grid-Inconvenience/solution.cpp) |
| [Q11. House Robber II](11-House-Robber-II/README.md) | Dynamic programming · circular adjacency | [Code](11-House-Robber-II/solution.cpp) |
| [Q12. Maximize Shipment Order](12-Maximize-Shipment-Order/README.md) | Lexicographic order · fixed-length window | [Code](12-Maximize-Shipment-Order/solution.cpp) |

## A few distinctions worth revisiting

- **Q3 and Q8** both use prefix sums. In Q3 equal keys count eligible starts. In Q8 two prefix queries return a weighted range total.
- **Q4** covers both optional and mandatory shipment coverage. The linked LeetCode question allows leftovers.
- **Q9 and Q10** both search for the smallest feasible answer. Explain why increasing the trial value never makes feasibility harder.
- **Q12** assumes a permutation and one mandatory ascending sort.
