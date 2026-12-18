# NADRA Citizen Record Search System

A C++ based system to store and search NADRA citizen records by CNIC for *100,000 (1 Lakh) citizens*. This project compares 3 data structures to find the fastest way to search in large data.

## Problem Statement
NADRA has to search among 100,000 citizens by CNIC. If we check one by one, it will be very slow. We implemented 3 data structures from scratch and compared their search and insert time for 100,000 records.

## Data Structures for 100,000 Records

### 1. Linked List
- Insert: O(1)
- Search: O(N) - For 100k records, worst case 100,000 checks
- Result: Slowest for search

### 2. Sorted Array
- Capacity: 100,000
- Insert: O(N) - Need to shift elements
- Search: O(log N) - Binary Search, only ~17 checks for 100k records
- Result: Very fast search

### 3. Binary Search Tree (BST)
- Insert: O(log N) - ~17 steps for 100k records
- Search: O(log N) - ~17 steps for 100k records
- Result: Best overall for 100k data

## Project Structure

- citizen.h - Citizen record with Name, CNIC, City, Gender, Age
- linkedlist.h - Linked List code
- sortedarray.h - Sorted Array code for 100,000 records
- bst.h - BST code

## How to Run
main.cpp will be added soon. It will generate 100,000 records and test all three structures.

## My Learning
I learned that for large data like 1 Lakh, BST is better than Linked List because it does not check every record.

## Author
Faiza Ansar
Data Structures Course Project - NADRA Citizen Record Search System
