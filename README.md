# Analysis and Synthesis of Algorithms

Projects for the **Analysis and Synthesis of Algorithms (ASA)** course at Instituto Superior Técnico, 2022/2023.

Both projects are written in **C++** and come with a report that analyses each solution's complexity in theory and then checks it against measured running times.

## Course Objectives

- Build intermediate knowledge of algorithms and complexity
- Learn techniques for the analysis and synthesis of algorithms and data structures
- Understand the fundamentals of algorithm design and analysis
- Analyse how algorithms and data structures behave when implemented in practice
- See how algorithms are applied across Computer Science

## Project 1: Tiling a Staircase

**Problem:** an area on an `n × m` grid is bounded by a staircase-shaped path. Count how many different ways it can be fully covered with square tiles of any size (1×1, 2×2, …).

**Input:** `n`, `m`, then one value per row giving the column where the staircase passes.

```
4        ← rows
5        ← columns
0        ← staircase, row by row
2
3
5
```
**Output:** `4`

**Solution:** a recursive search. It finds the top-right free cell, tries every square that fits there (from the largest down), marks it as covered and recurses on what's left. **Memoization** stores the number of tilings for every sub-area already solved, so repeated shapes are counted only once.

**Complexity:** exponential in the size of the grid. Memoization keeps the growth well below the naive bound, as the measurements show:

<p align="center">
  <img src="docs/project1-runtime.png" alt="Project 1 running time" width="520">
</p>
<p align="center"><em>Running time (s) for square grids with a uniform staircase, sizes 8 to 17.</em></p>

## Project 2: Maximising Rail Trade

**Problem:** regions are connected by a planar graph (built with a Delaunay triangulation), where each edge's weight is the trade between two neighbouring regions. Find the maximum total trade that can move to rail while building as few rail links as possible, without any redundant links.

**Solution:** a **maximum spanning forest** with **Kruskal's algorithm**. Edges are sorted by weight in decreasing order, and each edge is added if it joins two different trees, checked with a **union-find** structure (union by rank). The answer is the total weight of the chosen edges.

**Input:** number of vertices, number of edges, then one edge per line (`u v weight`).

```
6
6
1 2 1
2 3 5
3 1 3
4 5 4
4 6 3
6 5 2
```
**Output:** `15`

**Complexity:** `O(E log E)`, dominated by sorting the edges. The measured times on graphs of up to 1 million vertices grow linearly with `E log E`:

<p align="center">
  <img src="docs/project2-runtime.png" alt="Project 2 running time" width="520">
</p>
<p align="center"><em>Running time (s) against E × log(E).</em></p>

## Build and Run

```bash
g++ -O3 -std=c++11 -o project1 Project1/project1.cpp
./project1 < input.txt
```

Project 2 is compiled and run the same way. `delaunay2graph.cpp` is the course's test generator: it places random points, triangulates them and prints the resulting graph as input.

## Repository Structure

```
Project1/
├── project1.cpp                       # Tiling counter
├── enunciado1.pdf                     # Project statement (Portuguese)
└── asa_projeto1_al048 relatorio.pdf   # Report: complexity analysis and experiments
Project2/
├── project2.cpp                       # Maximum spanning forest (Kruskal)
├── delaunay2graph.cpp                 # Test graph generator (provided by the course)
├── delaunator.hpp                     # Delaunay triangulation library used by the generator
├── enunciado2.pdf                     # Project statement (Portuguese)
└── asa_projeto2_al048 relatorio.pdf   # Report: complexity analysis and experiments
```

## Authors

Group AL048
- João Fidalgo
- Tomás Cruz
