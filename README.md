# Criminal Investigation Graph — C

Academic project - University of Strasbourg, Structures & Algorithms II (2024).

## Description
C application modelling relationships between entities in a criminal 
investigation using a graph data structure.

Nodes represent entities (persons, objects, addresses, cities).
Edges represent typed relationships (family, professional, acquaintance).

## Features
- Graph construction with adjacency lists
- Relationship classification (family, professional, acquaintance)
- Path finding between entities (chemin2)
- Knowledge inference between persons (direct, probable, possible)
- BFS traversal to display relationship degrees
- Full memory management validated with Valgrind

## Data structures
Linked lists, graphs (adjacency list representation)

## Build
gcc finale.c -o enquete

## Skills
C, Graph theory, BFS, Dynamic memory allocation, Valgrind
