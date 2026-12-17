# Probabilistic Interpretation of Google's PageRank Algorithm

A C++ implementation of Google's PageRank algorithm using graph theory, Discrete-Time Markov Chains (DTMC), and iterative probability redistribution.

## Overview

This project models webpage navigation as a Discrete-Time Markov Chain, where webpages represent states and hyperlinks represent directed transitions.

It computes webpage importance using an iterative PageRank algorithm with a damping factor, handling dangling nodes and redistributing probability mass until convergence.

## Key Features

- **Graph Representation:** Models webpage connections using adjacency lists.
- **Markov Chain Modeling:** Represents navigation through hyperlink transition probabilities.
- **Iterative Ranking:** Computes PageRank scores through repeated probability updates.
- **Dangling Node Handling:** Redistributes probability from webpages without outgoing links uniformly across all nodes.
- **Teleportation:** Incorporates a damping factor of 0.85.
- **Convergence Detection:** Uses maximum absolute error with a tolerance of 1e-5.

## Algorithm

The PageRank calculation follows:

\[
PR(v) = \frac{1-\alpha}{N}
+ \frac{\alpha}{N}\sum_{u\in D}PR(u)
+ \alpha\sum_{u\rightarrow v}\frac{PR(u)}{L(u)}
\]

where:

- \(PR(v)\): PageRank of webpage v.
- \(N\): Total number of webpages.
- \(\alpha\): Damping factor (0.85).
- \(L(u)\): Number of outgoing links from webpage u.
- \(D\): Set of dangling nodes (webpages with no outgoing links).

The algorithm redistributes probability from dangling nodes uniformly across all webpages and iteratively updates PageRank scores until the convergence tolerance is satisfied.

## Project Structure

```text
probabilistic-pagerank-cpp/
├── src/
│   └── pagerank.cpp
├── examples/
│   └── sample_graph.txt
├── README.md
├── .gitignore
└── LICENSE
```

## Input Format

Each input line represents a directed hyperlink:

```text
source destination
```

Example:

```text
1 2
1 3
2 3
3 1
4 3
```

## Compilation and Execution

Compile:

```bash
g++ -std=c++17 -O2 src/pagerank.cpp -o pagerank
```

Run:

```bash
./pagerank < examples/sample_graph.txt
```

## Parameters

| Parameter | Value |
|---|---|
| Damping factor | 0.85 |
| Convergence tolerance | 1e-5 |
| Initial PageRank | 1/N |

## Concepts Demonstrated

- Graph Algorithms and Data Structures
- Discrete-Time Markov Chains
- Probability and Transition Models
- Iterative Numerical Computation
- Probability Distribution Convergence
- Dangling Node Handling

## Technology Stack

**C++ | STL | Graph Theory | Markov Chains | Linear Algebra**

## License

This project is licensed under the MIT License.
