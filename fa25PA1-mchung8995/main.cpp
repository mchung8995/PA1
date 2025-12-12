#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
#include "linkedlist.h"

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

ostream& operator<<(ostream& os, const Robot& r) {
    os << "Robot(" << r.name << ", id=" << r.id << ", Battery=" << r.battery
       << ", drain=" << r.drain << (r.paused ? ", paused" : "") << ")";
    return os;
}

static int nextId = 1;
static int score  = 0;
static int quantum = 1;

static LinkedList<Robot>leftRing;
//These lists are used to split/merge the operations
static LinkedList<Robot>rightRing;

// ---------------- Menu Actions ----------------
void addRobot(LinkedList<Robot>& ring) {
    //Asks user for for a name and battery value for a robot and adds it to the ring
    string name;
    int battery;

    cout << "Robot Name: ";
    cin >> name;
    cout << "Battery: ";
    cin >> battery;

    ring.append(Robot(nextId++, name, battery, quantum));
    //Appends the robot to the circular list
    score += 2;
    cout << "Robot " << name << " added successfully.\n";
}

void runOneTurn(LinkedList<Robot>& ring) {
    //The robot heads turn, if paused it will skip to the next robot,
    //if not battery will -=drain and if robot is at <=0 battery it will remove it
    if (ring.size() == 0) {
        cout << "Ring is empty.\n";
        return;
    }

    bool allPaused = true;
    //Checks if all robots are paused
    int n = ring.size();
    for (int i=0;i<n;++i) {
        Robot& head = ring.front();
        if (!head.paused) {
            allPaused = false;
            break;
        }
        ring.rotate();
        }
    if (allPaused) {
        cout << "All robots are paused. Skip.\n";
        return;
    }

    while (ring.front().paused)
        //If the current head is paused it will move until it finds
            //the next active head
        ring.rotate();

    Robot cur = ring.front();
    //Takes the current robots turn
    cur.battery -= cur.drain;
    score += 1;

    if (cur.battery <= 0) {
        ring.set_front(cur);
        cout << "Robot " << cur.name << " (id=" << cur.id << ") ran out of battery and has been removed.\n";
        ring.pop_front();
        score += 3;
    } else {
        ring.set_front(cur);
        ring.rotate();
    }
}


void runNTurns(LinkedList<Robot>& ring) {
    //Repeats runNTurns n times until the ring becomes empty
    int n;
    cout << "How many turns?\n";
    cin >> n;

    if (n<=0) {
        cout << "Invalid number of turns.\n";
        return;
    }

    for (int i=0;i<n && ring.size();++i)
        runOneTurn(ring);
}

void pauseResume(LinkedList<Robot>& ring) {
    //Loops once around the ring looking for a matching id, and controls its pause/resume state
    if (ring.size() == 0) {
        cout << "Ring is empty.\n";
        return;
    }

    int id;
    cout << "Enter ID: ";
    cin >> id;

    bool found = false;
    int n = ring.size();

    for (int i=0;i<n;++i) {
        if (ring.front().id == id) {
            ring.front().paused = !ring.front().paused;
            cout << "Robot " << id << (ring.front().paused ? "paused.\n" : " resumed.\n");
            found = true;
            break;
        }
        ring.rotate();
    }
    if (!found)
        cout << "No turns found.\n";

}

void showRing(LinkedList<Robot>& ring) {
    //Shows all robots in order
    ring.display();
}

void splitRing(LinkedList<Robot>& ring) {
    //Splits the main ring into two smaller rings the left and right
    //Once the main ring splits it is now empty
    leftRing.clear();
    rightRing.clear();

    if (ring.size() == 0) {
        cout << "Ring is empty.\n";
        return;
    }

    ring.splitIntoTwo(leftRing, rightRing);
    score += 5;

    cout << "Left Ring: ";
    leftRing.display();
    cout << "Right Ring: ";
    rightRing.display();
    cout << "(Main ring is now empty)\n";
}

void mergeRings(LinkedList<Robot>& ring) {
    //Merges the left and right ring back into the main ring
    if (leftRing.size() == 0 && rightRing.size() == 0) {
        cout << "Ring is empty.\n";
        return;
    }

    ring.mergeWith(leftRing);
    ring.mergeWith(rightRing);
    cout << "Both sides of the ring has merged into Main Ring.\n";
    showRing(ring);
}

void statsReport(LinkedList<Robot>& ring) {
    //Calculates the numbers of robots, the average battery, and how many are paused
    //Uses rotate() to move through the list one time and then returns to start
    int n = ring.size();

    if (n == 0) {
        cout << "Stats: count=0, avgBattery=0, paused=0\n";
        return;
    }

    int totalBattery = 0;
    int pausedCount = 0;

    for (int i=0;i<n;++i) {
        totalBattery += ring.front().battery;
        if (ring.front().paused)
            ++pausedCount;
        ring.rotate();
    }

    double avg = static_cast<double>(totalBattery) / n;

    cout << "Stats: count=" << n << " , avgBattery=" << avg << " , paused=" << pausedCount << endl;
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
