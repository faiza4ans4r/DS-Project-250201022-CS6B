# NADRA Citizen Record Search System

A C++ based system to store and search NADRA citizen records by CNIC for 100,000 (1 Lakh) citizens. This project compares 3 data structures to find the fastest way to search in large data.

## Problem Statement
NADRA has to search among 100,000 citizens by CNIC. If we check one by one, it will be very slow. We implemented 3 data structures from scratch and compared their search, insert time, and memory usage for 100,000 records.

## Dataset
Synthetic dataset with up to 100,000 records. Each record has CNIC (string), name (string), city (string), age (integer) and gender (string). CNIC is used as the search key.

## Data Structures for 100,000 Records

### 1. Linked List
- **Insert:** O(1)
- **Search:** O(N) - For 100k records, worst case 100,000 checks
- **Result:** Slowest for search

### 2. Sorted Array
- **Capacity:** 120,000
- **Insert:** O(N) - Need to shift elements
- **Search:** O(log N) - Binary Search, only ~17 checks for 100k records
- **Result:** Very fast search

### 3. Binary Search Tree (BST)
- **Insert:** O(log N) - ~17 steps for 100k records
- **Search:** O(log N) - ~17 steps for 100k records
- **Result:** Best overall for 100k data

## Project Structure
- **src/**
    - citizen.h - Citizen record with Name, CNIC, City, Gender, Age
    - linkedlist.h - Linked List code
    - sortedarray.h - Sorted Array code for 120,000 records
    - bst.h - BST code
- **benchmarks/**
    - benchmark.cpp - Benchmark code to measure Insert, Search and Memory
    - results.csv - Final results with Memory_MB column
- **data_scripts/**
    - citizens.txt - Sample citizen data
- **report/**
    - 250201022-FaizaAnsar-CS06B-DS_Project.docx - Full project report with analysis
      
## How to Build and Run

**Compile:**
g++ benchmarks/benchmark.cpp -o benchmark.exe

**Run:**
./benchmark.exe

**Compiler:** g++ (MinGW), **OS:** Windows 11

## Final Results (Benchmark)

**Device:** Dell XPS 13 9310 2-in-1, Intel i7-1165G7 @ 2.80GHz, 16.0 GB RAM, Windows 11 Home 25H2
**Compiler:** g++ (MinGW)
**Test Method:** For each N, first inserted N records, then searched 10,000 times using the middle CNIC. Time in milliseconds (ms) using `chrono`. Memory in Megabytes (MB).

| N | Structure | Insert (ms) | Search 10000 times (ms) | Memory (MB) |
|---|---|---|---|---|
| 10000 | Linked List | 42 | 1031 | 0.99 |
| 10000 | Sorted Array | 3456 | 4 | 11.44 |
| 10000 | BST | 42 | 6 | 1.02 |
| 25000 | Linked List | 96 | 2629 | 2.47 |
| 25000 | Sorted Array | 21446 | 4 | 11.44 |
| 25000 | BST | 106 | 7 | 2.57 |
| 50000 | Linked List | 184 | 4225 | 4.95 |
| 50000 | Sorted Array | 162 | 4 | 11.44 |
| 50000 | BST | 213 | 4 | 5.14 |
| 100000 | Linked List | 367 | 10739 | 9.91 |
| 100000 | Sorted Array | 323 | 5 | 11.44 |
| 100000 | BST | 437 | 7 | 10.29 |

**Note:** For N=50000 and N=100000, input was already in sorted order, so Sorted Array Insert was faster. For a fully fair comparison, all sizes should be re-run with shuffled data.

**Mixed Operations Test (N=10000):** When Insert + Search were done together on all 3 structures (5000 inserts + 5000 searches), total time was **946 ms**.

## Edge Cases Handled
1. Duplicate CNIC - Not inserted again, duplicate is rejected.
2. Searching for non-existing CNIC - Returns "Not Found", does not crash.
3. Empty structure search - Returns "Not Found" safely.
4. Full Array - When Sorted Array reaches 120000, no more insert is allowed.
5. BST skewed tree - If data is inserted in sorted order, tree can become skewed, handled by testing with shuffled CNICs.

## Conclusion
BST is the best overall structure because it is fast for both Insert (437 ms) and Search (7 ms) for 100k records, and uses reasonable memory (10.29 MB). Sorted Array is fastest for Search (5 ms) but uses fixed memory (11.44 MB). Linked List is slowest for Search (10739 ms) but uses least memory (9.91 MB).

## My Learning
I learned that for large data like 1 Lakh, BST is better than Linked List because it does not check every record. I also learned how to measure time and memory using benchmarking.


## Author
Faiza Ansar
Roll No: 250201022 | Batch: CS-06B
Data Structures Course Project - NADRA Citizen Record Search System
Release Tag: v1.0-final
