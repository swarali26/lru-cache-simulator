# LRU Cache Simulator (C++)

## Overview
This project implements an **LRU (Least Recently Used) Cache** using C++ with O(1) time complexity for both `get` and `put` operations.

## Features
- O(1) get and put operations
- Uses **unordered_map + doubly linked list**
- Simulates real-world cache scenarios:
  - Temporal locality
  - Cache thrashing
  - Sequential access
- Displays cache state and hit/miss statistics

## Tech Stack
- C++
- STL (list, unordered_map)

## How to Run
```bash
g++ -std=c++17 -O2 -Wall main.cpp -o lru_sim.exe
.\lru_sim.exe
