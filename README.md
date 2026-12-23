# NADRA Citizen Record Search System

A C++ based system to store and search NADRA citizen records by CNIC for 100,000 (1 Lakh) citizens. This project compares 3 data structures to find the fastest way to search in large data.

## Problem Statement
NADRA has to search among 100,000 citizens by CNIC. If we check one by one, it will be very slow. We implemented 3 data structures from scratch and compared their search, insert time, and memory usage for 100,000 records.

## Data Structures for 100,000 Records

### 1. Linked List
- **Insert:** O(1)
- **Search:** O(N) - For 100k records, worst case 100,000 checks
- **Result:** Slowest for search

### 2. Sorted Array
- **Capacity:** 100,000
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
    - sortedarray.h - Sorted Array code for 100,000 records
    - bst.h - BST code
    - main.cpp - Main program to generate 100,000 records and test all structures
- **benchmarks/**
    - benchmark.cpp - Benchmark code to measure Insert, Search and Memory
    - results.csv - Final results with Memory_MB column
- **data_scripts/**
    - citizens.txt - Sample citizen data
- **report/**
    - report.md - Full project report with analysis

## Final Results (Benchmark)

| N | Structure | Insert (ms) | Search 10000 times (ms) | Memory (MB) |
|---|---|---|---|---|
| 10000 | Linked List | 40 | 974 | 0.99 |
| 10000 | Sorted Array | 3641 | 4 | 11.44 |
| 10000 | BST | 42 | 5 | 1.02 |
| 50000 | Linked List | 187 | 4777 | 4.95 |
| 50000 | Sorted Array | 172 | 5 | 11.44 |
| 50000 | BST | 213 | 4 | 5.14 |
| 100000 | Linked List | 370 | 11068 | 9.91 |
| 100000 | Sorted Array | 349 | 6 | 11.44 |
| 100000 | BST | 456 | 9 | 10.29 |

## Conclusion
BST is the best overall structure because it is fast for both Insert and Search, and uses reasonable memory. Sorted Array is fastest for Search but uses fixed memory. Linked List is slowest for Search.

## My Learning
I learned that for large data like 1 Lakh, BST is better than Linked List because it does not check every record. I also learned how to measure time and memory using benchmarking.

## Author
Faiza Ansar
Data Structures Course Project - NADRA Citizen Record Search System
