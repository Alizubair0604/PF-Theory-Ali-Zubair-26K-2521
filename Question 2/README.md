# Question 2: 3D FFT / Volume Spectrum

## Overview & Logic
Reads `N` and `N^3` values from `grid3d.txt`, maps the 1D buffer into 3D pointer structures (`Vol3D`), computes the 2D FFT across slices, transposes the volume (`trans[z][y][x] = orig[x][y][z]`), computes the 2D FFT again, prints the `z = 0` magnitude spectrum, and frees allocated memory[cite: 4].

## Handwritten Flowchart & Brainstorming
![Flowchart](Flowchart.jpg)

## Handwritten Pseudocode
![Pseudocode](pseudocode.jpg)

## Outputs
- **Output 1:** ![Output 1](Output 1.png)
- **Output 2:** ![Output 2](Output 2.png)