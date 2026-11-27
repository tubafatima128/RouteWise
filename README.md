# RouteWise
RouteWise – Smart Delivery and Route Optimization System  RouteWise is a C++-based Smart Delivery and Route Optimization System developed to demonstrate the practical application of Data Structures and Algorithms in a real-world courier management scenario. The project provides an integrated platform for managing customers, registering parcels.
The system uses multiple data structures to ensure efficient data organization and delivery management. Linked Lists are used to maintain customer records, parcel information, and delivery history. A Queue manages normal delivery requests according to the First-In, First-Out (FIFO) principle, while a Stack provides an undo mechanism that allows the system to reverse recent operations. A Priority Heap handles urgent deliveries by processing parcels according to their priority levels.

For efficient parcel searching, RouteWise implements a Hash Table using collision handling and linear probing. It also maintains two different tree structures: a Binary Search Tree (BST) and an AVL Tree. These structures allow the system to demonstrate ordered data storage, balanced tree operations, and performance comparisons.

Another major component of RouteWise is its city network management system, implemented using Graphs. The network represents locations as vertices and roads as weighted edges. Both Adjacency Lists and Adjacency Matrices are used to represent the network. The system supports Breadth-First Search (BFS) and Depth-First Search (DFS) for network traversal, as well as destination reachability checking.

For route optimization, RouteWise implements Dijkstra's Shortest Path Algorithm to identify the minimum-distance route between two locations. Additionally, Prim's Minimum Spanning Tree Algorithm is used to determine a minimum-cost network connecting all locations.

Key Features

Customer and parcel registration and management.

Parcel tracking using unique tracking IDs.

Normal and priority-based urgent delivery scheduling.

Undo operations and delivery status history.

Hash-based parcel searching.

BST and AVL tree comparison.

City network management and graph traversal.

Shortest route calculation and minimum spanning tree generation.

System statistics and record management.

RouteWise demonstrates how fundamental data structures and graph algorithms work together to solve practical delivery management and route optimization problems through an interactive, menu-driven C++ application
