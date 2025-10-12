# Programming Assignment 1 – Robot Relay Ring
# Author : [Mark Guggenheim]
## Overview
- Circular Linked List implementation
- Robot Relay Ring (round-robin scheduler)
- Split a Circular Linked List problem

## What I Implemented
- [x] Append
- [x] Pop front
- [x] Rotate
- [x] Display
- [x] Split
- [x] Merge
- [x] Run turns

## How the Circular List Works
Explain how the circular link (`tail->next == head`) is maintained.
The circular linked list is maintained throughout the program by maintaining the tail->next = head format. Using this method we can ensure that after the last robot used the first robot can be used automatically. This is especially used in the rotate implementation and use cases.

## Why Circular Linked List Fits a Relay
(Write 2–3 sentences about fairness, turns, and scheduling)
The circular linked list fits the relay because it ensures that every robot gets a turn while also perserving the correct order in call. It supports the continuos nature of the relay in that it doesnt have to restart or reset after running the program through multiple situations. 

## Comparison
- Head only list vs Tail pointer vs Circular list
- Operation costs (append, delete, traverse)
    For operation costs head only, tail pointer, and circular list they mainly differ in 

## Split Problem
Explain with examples:
- Even list (e.g., 4 robots → 2 & 2)
- Odd list (e.g., 5 robots → 3 & 2)

I ran into the glaring issue of dividing the list when faced with odd and even number of data stored. I learned and implement the use of two pointers being fast and slow. I researched this technique and found that there were other algorithms that use this same method. I used the pointers to find the midpoint of the list and then I just assigned new heads and tails to the list after splitting it from the midpoint and made sure to assign circular habits.

## Reflection
- Hardest bug I faced
- How I fixed it
- What I learned

The hardest bug I faced when coding this assingment was when i tried to create the mergeWith function in LinkedList.h. I was struggling with how I could access the two lists that i had split in the previous function as they were created after compiling the code so i was unable to access them. To fix this I created a new temporary robot list to demonstrate how the mergeWith funciton worked. I learned that directly linking nodes from another lists can cause segmentation faults if that list gets deleted.




