# Data Structures (数据结构) — C Implementations

Hands-on C source files accompanying the [Data Structures Study Notebook](../../books-and-notes/data-structures/学习笔记本.md) and [Practice Problems & Solutions](../../exercises/data-structures/题目与答案汇总.md).

## Directory Overview

### 1. Linear Lists & Linked Lists ([`LinkList/`](./LinkList/))
| File | Description |
| :--- | :--- |
| [`node_demo.c`](./LinkList/node_demo.c) | Linked list node structure (`struct` + `malloc`/`free`) basics |
| [`linklist_insert.c`](./LinkList/linklist_insert.c) | Linked list node insertion |
| [`linklist_search.c`](./LinkList/linklist_search.c) | Searching in a linked list |
| [`seqlist_search.c`](./LinkList/seqlist_search.c) | Searching in a sequential list |
| [`seqlist_delete.c`](./LinkList/seqlist_delete.c) | Deleting elements from a sequential list |
| [`seqlist_delete_x.c`](./LinkList/seqlist_delete_x.c) | Deleting all occurrences of value `x` from a sequential list |
| [`Elemdelete.c`](./LinkList/Elemdelete.c) | Sequential list element deletion exercise |
| [`seqlist_merge.c`](./LinkList/seqlist_merge.c) | Merging two ordered sequential lists |
| [`fixed_point.c`](./LinkList/fixed_point.c) | Fixed-point search exercise |
| [`min_subsequence_sum.c`](./LinkList/min_subsequence_sum.c) | Minimum contiguous subsequence sum |
| [`maopaopaixu.c`](./LinkList/maopaopaixu.c) | Bubble sort practice |

### 2. Stacks & Queues ([`StackAndQueue/`](./StackAndQueue/))
| File | Description |
| :--- | :--- |
| [`01_stack_queue_demo.c`](./StackAndQueue/01_stack_queue_demo.c) | Basic sequential stack and queue operations demo |
| [`ch4homework.c`](./StackAndQueue/ch4homework.c) | Stack/Queue chapter homework implementation |

### 3. Strings & Compressed Matrices ([`String/`](./String/))
- _Reserved for upcoming string & matrix compression implementations._

### 4. Trees & Binary Trees ([`Tree/`](./Tree/))
| File | Description |
| :--- | :--- |
| [`01_tree_demo.c`](./Tree/01_tree_demo.c) | Binary tree node structure demo |
| [`02_tree_traversal.c`](./Tree/02_tree_traversal.c) | Preorder, inorder, and postorder traversal comparison |
| [`03_tree_level_order.c`](./Tree/03_tree_level_order.c) | Level-order (BFS) binary tree traversal |
| [`04_tree_preorder.c`](./Tree/04_tree_preorder.c) | Recursive preorder traversal |
| [`05_tree_inorder.c`](./Tree/05_tree_inorder.c) | Recursive inorder traversal |
| [`06_tree_postorder.c`](./Tree/06_tree_postorder.c) | Recursive postorder traversal |

### 5. Searching ([`search/`](./search/))
| File | Description |
| :--- | :--- |
| [`sequential_search.c`](./search/sequential_search.c) | Sequential search on a static search table |

### 6. Full Code Compilation
- [`所有代码.docx`](./所有代码.docx) — Consolidated Data Structures code reference document

## How to Compile & Run

Using `gcc` (MinGW on Windows, or standard GCC/Clang on macOS/Linux):

```bash
gcc Tree/02_tree_traversal.c -o tree_traversal
./tree_traversal
```
