# Programming Assignment 1 – Robot Relay Ring
# Author : [Name]
## Overview
- Circular Linked List implementation
- Robot Relay Ring (round-robin scheduler)
- Split a Circular Linked List problem

## What I Implemented
- [x] Append
- [ ] Pop front
- [ ] Rotate
- [ ] Display
- [ ] Split
- [ ] Merge
- [ ] Run turns

## How the Circular List Works
Explain how the circular link (`tail->next == head`) is maintained.

In a regular singly linked list the last node points to a nullptr but in a circular linked list
the last node points back to the first node so the tail->next is the last node pointing back to the head
which is the first node.

## Why Circular Linked List Fits a Relay
(Write 2–3 sentences about fairness, turns, and scheduling)

A circular linked list fits a relay because each robot gets a fair and equal turn because it travels in
a repeating cycle. Once the last robot ends their turn the pointer loop goes back to the first robot making sure 
no robots turn is skipped and will continue until it ends. It is a good implementation on any turn based games.

## Comparison
- Head only list vs Tail pointer vs Circular list
- - Operation costs (append, delete, traverse)

A head only list is simple but is slow at appending new data. When you add a tail pointer it improves the
efficiency to add insertions. A circular list takes the benefits of both by making it a continuous loop. When it
is head only it has to go through the whole list O(n) to append when you add a tail it becomes O(1) because you
are just adding the new element to the end of the list each time a circular list keeps the benefits of both 
so to append or to delete it is going to always be O(1) but will traverse O(n) times because it is in a endless loop

## Split Problem
Explain with examples:
- Even list (e.g., 4 robots → 2 & 2)

When a list has an even amount example Main: [Robot1, Robot2, Robot3, Robot4] and is split
it will split evenly in order List 1: [Robot1, Robot2] List 2: [Robot3, Robot4] and then Main:[]
the main list will become empty

- Odd list (e.g., 5 robots → 3 & 2)

In an odd list Main: [Robot1, Robot2, Robot3, Robot4, Robot5] the list will be split List 1:[Robot1, Robot2, Robot3]
and List 2: [Robot3, Robot4] because the first list will be ceil(n/2) and the second list will be floor(n/2) 

## Reflection
- Hardest bug I faced

The hardest bug I faced was maintaining the circular link during the operations pop_front() and splitIntoTwo(),
the list would keep losing the circular connection causing infinite loops or crashes. I also would autopilot sometimes
and misname certain pointers causing undefined variables.

- How I fixed it

It was becasue I was not constantly updating the tail-> pointer after modifying the head. So I went through each list
operation to make spot the issues and making sure that the circular structure was still maintain after each 
insertion, deletion annd split. I added a temp print statement and debugging to make sure that each tail->next and 
pointed to head everytime. I also went through just checking each error and figuring out in the terminal or when I 
would build the project where I can locate the issue and fix it.

- What I learned

This project taught me the importance of maintaining data structure invariant and testing pointer based logic. Such as
debugging linked structures that required more logic and reasoning rather than just being simple syntax errors. I also
learned that it is important to check code as you go and verifying each function like append, rotate, and pop_front 
before adding them to larger parts of code to help with tidiness and management within the code.

