# Social Network Analyzer (C++)

A console-based Social Network Analyzer built from scratch in C++ without using the Standard Template Library (STL). It models users, friendships, posts, and trending hashtags using custom-built graph, linked list, queue, and hash table data structures.

## Features

- **User & Network Management:** Add or remove users (stored in sorted order by ID) and create or remove bidirectional friendships.
- **Search & Ranking:**
  - Linear search and binary search by user ID, plus search by username.
  - Mutual friend discovery using two-pointer sorted linked-list intersection.
  - Top-$K$ most influential users ranked via custom Merge Sort.
- **Graph Traversals & Analytics:**
  - **BFS & DFS Traversals** using custom circular queues and array-based stacks.
  - **Shortest Connection Path** and degrees of separation between any two users.
  - **Community Detection** using recursive DFS to identify connected components.
  - **Distance-$K$ Reachability** and **Friend Suggestions** based on mutual connections at distance 2.
- **Posts & Trending Hashtags:**
  - Per-user post creation, viewing, and deletion using singly linked lists.
  - Automatic case-insensitive `#hashtag` extraction indexed in a **chained hash table** (modulo 101) with real-time frequency tracking and Merge Sort trending leaderboard.
- **Preloaded Sample Dataset:** Initializes with 16 sample users across 3 distinct communities so all analytics can be tested immediately.

## Data Structures & Algorithms Used

| Component | Implementation |
| :--- | :--- |
| **Social Graph** | Adjacency list using sorted singly linked lists |
| **User Directory** | Sorted array supporting $O(\log V)$ binary search |
| **Hashtag Index** | Chained Hash Table (`SIZE = 101`, polynomial rolling hash) |
| **Graph Traversal** | Iterative DFS (custom stack), Recursive DFS, and BFS (custom circular queue) |
| **Sorting** | Custom Merge Sort for user influence and hashtag frequency |

## How to Compile and Run

### Using g++ (Windows / Linux / macOS)
```bash
g++ main.cpp -o social_network_analyzer
./social_network_analyzer