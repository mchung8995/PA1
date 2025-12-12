# Developer Log – Programming Assignment 1

## Entry 1
**What I tried:**  
I started by implementing the basic structure of the linked list like append(),
display(), and rotate(). I was trying to make sure that something would first
get printed to make sure that the nodes were being added to the list properly.

**What broke:**  
The list would either display incorrectly or would print an infinite loop when 
trying to print the nodes. Also after a couple times the display would stop on incorrect
points and rotations would not go to the head.

**Why it happened:**  
The problem was because the pointers that were handling append(), I used the wrong variable
name and forgot to reassign the tail->next to point back to the head. Because of 
this the list was a singly linked list and would lose track of the loop

**Fix:**  
I fixed this by making sure that every new node would connect back to the head when
appended. I also tested the case where the list is empty and making sure that the
new point would point back to itself after messing around with the print statements
display() finally started to work properly.

**Proof it works:**  
To make sure it works I tested the print with ring.append(1,"Robot1",1,1); with 3 
robots each respectively Robot1-Robot3 and the print would come out to 
[Robot(Robot1,id=1,battery=1,drain=1)].... to robot3. I also made sure the rotate
a couple times to check whether or not the correct order was being maintained.

---

## Entry 2
**What I tried:**  
Once the list were stable I tried to integrate it into the simulation by adding
the Robot struct and setting up the ID and implementing the runOneTurn and runNTurns

**What broke:**  
The robots were running the turns correct order but when a robots battery would go to
zero the program would either crash or skip a robots turn. There was also a complier
error saying that there was no default constructor for Robot because of the dummy object
in front()

**Why it happened:**  
I forgot to connect the link after removing the head in pop_front(), leaving
the tail to point to some freed memory. It was crashing because it was coming
from an invalid link. The constructor issue happened because front() used a static
object and the Robot only had a parameterized constructor

**Fix:**  
I added a default constructor to Robot with a safe intial value so that front()
would compile. I also fixed pop_front() to make sure it was always tail->next = head
after deleting the head node. That made sure that it would be continuous and prevent
the crashes

**Proof it works:**  
The robot now takes turns consistently and once their battery hits 0 they are
deleted from the ring without breaking it.

---

## Entry 3
**What I tried:**  
I tried to implement the splitting and merging options next. I tried to make sure that
the list was splitting evenly or in fashion to the ceil(n/2) and floor(n/2) with 
the ceil getting the odd amount and also making sure that both the rings would maintain
the circular list behaviors before being merged

What broke:**  
When I first tried to implement the spltIntoTwo() the program would not display the 
correct data after splitting. One of the rings would show an incorrect node count.
During the merging the combined ring would lose its circular property because the
tail-> was not linked properly causing the loop to stop.

**Why it happened:**  
In my splitIntoTwo(), I wrote second.count = head2 instead of second.head = head2.
That overwrote the integer count with the correct pointer so it would display 
incorrect nodes. Also I didn't handle the single node or emplty list correctly 
and it caused the nullptr access when I split or merged the lists. The merge problem
occured becasued I was updating the tail->next after combining the lists

**Fix:**  
I fixed the pointer assignments and made sure to handle the edge cases for when the
list was empty or a single node. After splitting the made sure to close the new
lists by setting tail1->next=head1 and same with the second. In mergeWith() I made
sure that the last node of the second list would point back to the head of the
first list the make sure it stayed continuous.

**Proof it works:**  
When testing Robot1-Robot5 and spltting the two rings i made sure that the 
LeftRing:[Robot1 -> Robot2 -> Robot3] and RightRing:[Robot4, Robot5] would display
and when combining the list it would display [Robot1, Robot2, Robot3, Robot4, Robot5]

---


