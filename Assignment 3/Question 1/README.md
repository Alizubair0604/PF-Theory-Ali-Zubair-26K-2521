# Question 1: Conway's Game of Life

## Overview & Logic
Reads `N`, `G`, and the initial grid from an input file passed via command-line arguments (`argc == 2`), uses two dynamically allocated `int **` grids (`curr` and `next`) so updates do not interfere within the same generation, applies the 4 Game of Life rules with bounds checking, and frees all allocated memory before exiting.

## Handwritten Flowchart & Brainstorming
![Flowchart](Flow chart.jpeg)

## Outputs
- **Output 1:** ![Output 1](Output 1.png)
- **Output 2:** ![Output 2](Output 2.png)