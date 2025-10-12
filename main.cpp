#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
#include "LinkedList.h"

using namespace std;

// Robot type lives here, not in the container
struct Robot {
    int id;
    string name;
    int battery;
    int drain;
    bool paused;
    Robot(int pid, string n, int b, int d)
        : id(pid), name(n), battery(b), drain(d), paused(false) {}
};

static int nextId = 1;
static int clocks = 0;
static int robotCounter = 0;
static int score  = 0;
static int quantum = 1;

// ---------------- Menu Actions ----------------
void addRobot(LinkedList<Robot>& ring) {
    
    // Example call once append is ready:
    string name; int battery;
    cout << "Robot name: "; cin >> name;
    cout << "Battery: "; cin >> battery;
    ring.append(Robot(nextId++, name, battery, quantum));
    score += 2;
    robotCounter++;
    cout << "Clock: " << clocks << "\n" << "Robots: " << robotCounter << "\n"
         << "Score: " << score << "\n";

}

void runOneTurn(LinkedList<Robot>& ring) {
    if (ring.empty()) {
            cout << "No robots in the ring!\n";
            return;
            }
    if (ring.front().paused) {
        cout << ring.front().name << " is paused, skipping turn.\n";
        ring.rotate();
}

    cout << ring.front().name << " Did Something Cool. Battery now: "
         << (--ring.front().battery) << "\n";
        if (ring.empty()) {
            cout << "No robots in the ring!\n";
            return;
            }
        if (ring.front().battery == 0) {
            cout << ring.front().name << " is DEAD\n";
            ring.pop_front();
            robotCounter--;
            score += 5;
        }
        clocks++;
        cout << "Clock: " << clocks << "\n" << "Robots: " << robotCounter << "\n"
             << "Score: " << score << "\n";

}


void runNTurns(LinkedList<Robot>& ring) {
    int n;
    cout << "Number of Turns: ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid Input";
        return;
    }
    do {
        if (ring.empty()) {
            cout << "No robots in the ring!\n";
            return;
            }

    cout << ring.front().name << " Did Something Cool. Battery now: "
         << (--ring.front().battery) << "\n";

        if (ring.front().battery == 0) {
            cout << ring.front().name << " is DEAD\n";
            ring.pop_front();
            robotCounter--;
            score += 5;
        }

        if (ring.front().paused) {
            cout << ring.front().name << " is paused, skipping turn.\n";
            ring.rotate();
        }

        clocks++;
        cout << "Clock: " << clocks << "\n" << "Robots: " << robotCounter << "\n"
             << "Score: " << score << "\n";
            n--;
    } while(n > 0);

}

void pauseResume(LinkedList<Robot>& ring) {
    if (ring.empty()) {
        cout << "Ring is Empty";
        return;
    }

    int searchID;
    cout << "Enter Robot ID You Want to Pause/Resume: ";
    cin >> searchID;

    Node<Robot>* curr = ring.getHead();

    bool found = false;

    do{
        if (curr->data.id == searchID) {
            curr->data.paused = !curr->data.paused;
            cout << curr->data.name << " is now "
                 << (curr->data.paused ? "paused.\n" : "resumed.\n");
            found = true;
            break;
        }
        curr = curr->next;
    } while (curr != ring.getHead());

    if (!found) {
        cout << "Robot Id is not currently in the Ring";
    }

    
}



void showRing(LinkedList<Robot>& ring) {
    ring.display();
}

void splitRing(LinkedList<Robot>& ring) {
    if (ring.empty()) {
        cout << "Ring is Empty";
        return;
    }

    LinkedList<Robot> firstHalf, secondHalf;

    ring.splitIntoTwo(firstHalf, secondHalf);

    cout << "First Half: \n";
    firstHalf.display();
    
    cout << "Second Half: \n";
    secondHalf.display();
}

void mergeRings(LinkedList<Robot>& ring) {
    if (ring.empty()) {
        cout << "Ring is empty\n";
        return;
    }

    // creating temp ring to merge
    LinkedList<Robot> tempRing;
    // add test robots
    tempRing.append(Robot(999, "Bot1", 5, 1));
    tempRing.append(Robot(999, "Bot2", 5, 1));
    tempRing.append(Robot(999, "Bot3", 5, 1));


    ring.mergeWith(tempRing);

    cout << "Merged ring:\n";
    ring.display();
}


void statsReport(LinkedList<Robot>& ring) {
    cout << "Robots remaining: " << robotCounter << "\nAverage battery: "<< ring.averageBattery()
    << "\nTotal turns taken: " << clocks;
}

// ---------------- Main ----------------
int main() {
    LinkedList<Robot> ring;

    unordered_map<int, function<void()>> cmd;
    cmd[1] = [&]{ addRobot(ring); };
    cmd[2] = [&]{ runOneTurn(ring); };
    cmd[3] = [&]{ runNTurns(ring); };
    cmd[4] = [&]{ pauseResume(ring); };
    cmd[5] = [&]{ showRing(ring); };
    cmd[6] = [&]{ splitRing(ring); };
    cmd[7] = [&]{ mergeRings(ring); };
    cmd[8] = [&]{ statsReport(ring); };

    while (true) {
        cout << "\n=== Robot Relay Ring ===\n";
        cout << "Robots: " << ring.size() << "   Score: " << score << "   Quantum: " << quantum << "\n";
        cout << "1) Add robot\n";
        cout << "2) Run 1 turn\n";
        cout << "3) Run N turns\n";
        cout << "4) Pause/Resume robot\n";
        cout << "5) Display ring\n";
        cout << "6) Split ring into two\n";
        cout << "7) Merge rings\n";
        cout << "8) Stats report\n";
        cout << "0) Exit\n";
        cout << "Choose: ";

        int choice;
        if (!(cin >> choice)) break;
        if (choice == 0) { cout << "Goodbye!\n"; break; }

        auto it = cmd.find(choice);
        if (it != cmd.end()) it->second();
        else cout << "Invalid choice. Try again.\n";
    }
}
