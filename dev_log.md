# Developer Log – Programming Assignment 1

## Entry 1
**What I tried:**  
Tried updating my linkedlist file to work on my main.cpp

**What broke:**  
Nothing was updating in my main file and nothing i was implementing was working

**Why it happened:**  
The include header file had the wrong pathname

**Fix:**  
corrected the pathname

**Proof it works:**  
Now my implementations in linkedlist are usable in main.cpp


## Entry 2

**What I tried:**  
Tried implementing the run one turn and run N turn methods

**What broke:**  
No matter if the robot survived it still switched to the next robot to take their turn before the last robot used all its battery

**Why it happened:**  
I had put my rotate call in another else code block outside the if battery = 0 so it only rotated if the robot survived

**Fix:**  
deleted else block because the pop method was already "rotating" the ring

**Proof it works:**  
Choose: 3
Number of Turns: 10
first Did Something Cool. Battery now: 2
Clock: 1
Robots: 4
Score: 8
first Did Something Cool. Battery now: 1
Clock: 2
Robots: 4
Score: 8
first Did Something Cool. Battery now: 0
first is DEAD
Clock: 3
Robots: 3
Score: 13
second Did Something Cool. Battery now: 2
Clock: 4
Robots: 3
Score: 13
second Did Something Cool. Battery now: 1
Clock: 5
Robots: 3
Score: 13
second Did Something Cool. Battery now: 0
second is DEAD
Clock: 6
Robots: 2
Score: 18
third Did Something Cool. Battery now: 1
Clock: 7
Robots: 2
Score: 18
---

## Entry 3
(same structure)

