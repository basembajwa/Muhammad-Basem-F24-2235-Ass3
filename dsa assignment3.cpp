// ============================================================================
// University of Haripur - Department of Information Technology
// Data Structures and Algorithms - Assignment 3
// System: Airport Check-in Counter (U = 5)
// Student Name: Basem Masood
// Roll Number: F24-2235 | Section: A
// File: Source_Code/Assignment3.cpp
// ============================================================================

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// --------------------- Personalized Student Constants -----------------------
const string STUDENT_NAME = "Basem Masood";
const string ROLL_NUMBER  = "F24-2235";
const string SECTION      = "A";
const int RR = 35;               // Last two digits of F24-2235
const int T  = RR / 10;          // Tens digit = 3
const int U  = RR % 10;          // Units digit = 5 (Airport Check-in Counter)
const int N  = 8 + (RR % 5);     // 8 + (35 % 5) = 8 records
const int MAX_RECORDS = 50;

// ------------------------- Helper Functions ---------------------------------
string makeTwoDigit(int num) {
    if (num < 10) return "0" + to_string(num);
    return to_string(num);
}

int computePriority(int k) {
    return ((k * (U + 2) + T) % 3) + 1;
}

string priorityLabel(int p) {
    if (p == 1) return "Highest";
    if (p == 2) return "Medium";
    return "Normal";
}

string getExistingSearchID() {
    int seq = (RR % N) + 1; // (35 % 8) + 1 = 4 -> 3504
    return makeTwoDigit(RR) + makeTwoDigit(seq);
}

string getMissingID() {
    return makeTwoDigit(RR) + "00"; // 3500
}

string getVipID() {
    return makeTwoDigit(RR) + "99"; // 3599
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        cout << "Invalid input. Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readLine(const string& prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
    return text;
}

// --------------------- Mandatory Program Banner -----------------------------
void displayBanner() {
    time_t now = time(nullptr);
    tm localTime{};

#ifdef _MSC_VER
    localtime_s(&localTime, &now);
#elif defined(_WIN32)
    tm* temp = localtime(&now);
    if (temp != nullptr) localTime = *temp;
#else
    localtime_r(&now, &localTime);
#endif

    char dateBuf[32];
    char timeBuf[32];
    strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", &localTime);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", &localTime);

    cout << "=========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name: " << STUDENT_NAME << "\n";
    cout << "Roll Number: " << ROLL_NUMBER << "\n";
    cout << "Date : " << dateBuf << "\n";
    cout << "Time : " << timeBuf << "\n";
    cout << "=========================================================\n";
}

// ------------------------- Data Structure Model -----------------------------
struct Passenger {
    string id;
    string name;
    string flightNo;
    string destination;
    string details;
    int priority;
};

void printCompact(const Passenger& p) {
    cout << "[" << p.id << " | " << p.name << " | P" << p.priority << "]";
}

void printDetailed(const Passenger& p) {
    cout << p.id << " | " << p.name
         << " | " << p.flightNo << " -> " << p.destination
         << " | " << p.details
         << " | P" << p.priority << " (" << priorityLabel(p.priority) << ")";
}

Passenger inputCustomPassenger() {
    Passenger p;
    p.id          = readLine("Enter Record ID: ");
    p.name        = readLine("Enter Passenger Name: ");
    p.flightNo    = readLine("Enter Flight Number (e.g., PK-302): ");
    p.destination = readLine("Enter Destination (e.g., Dubai (DXB)): ");
    p.details     = readLine("Enter Cabin / Baggage Details: ");
    do {
        p.priority = readInt("Enter Priority (1=Highest, 2=Medium, 3=Normal): ");
        if (p.priority < 1 || p.priority > 3) {
            cout << "Priority must be 1, 2, or 3.\n";
        }
    } while (p.priority < 1 || p.priority > 3);
    return p;
}

void loadPersonalizedData(Passenger data[], Passenger& vipRecord) {
    string names[8] = {
        STUDENT_NAME,
        "Ali Raza",
        "Ayesha Khan",
        "Usman Tariq",
        "Fatima Zahra",
        "Hamza Siddiqui",
        "Sana Malik",
        "Bilal Ahmed"
    };
    string flights[8] = {
        "PK-785", "PK-301", "EK-615", "QR-633",
        "PK-233", "TK-711", "PK-709", "SV-723"
    };
    string destinations[8] = {
        "London (LHR)", "Karachi (KHI)", "Dubai (DXB)", "Doha (DOH)",
        "Sharjah (SHJ)", "Istanbul (IST)", "Manchester (MAN)", "Jeddah (JED)"
    };
    string details[8] = {
        "Business, 28 kg",
        "Economy, 20 kg",
        "First / Urgent, 35 kg",
        "Business, 25 kg",
        "Economy, 18 kg",
        "First / Diplomatic, 40 kg",
        "Business, 30 kg",
        "Economy, 22 kg"
    };

    for (int i = 0; i < N; i++) {
        int k = i + 1;
        data[i].id          = makeTwoDigit(RR) + makeTwoDigit(k);
        data[i].name        = names[i];
        data[i].flightNo    = flights[i];
        data[i].destination = destinations[i];
        data[i].details     = details[i];
        data[i].priority    = computePriority(k);
    }

    vipRecord.id          = getVipID();
    vipRecord.name        = "Tariq Mehmood (VIP)";
    vipRecord.flightNo    = "EY-234";
    vipRecord.destination = "Abu Dhabi (AUH)";
    vipRecord.details     = "VIP First Class, 45 kg";
    vipRecord.priority    = 1;
}

void displayDataset(const Passenger data[], int count, const Passenger& vipRecord) {
    cout << "\n--- Personalized Parameters (Roll No: " << ROLL_NUMBER << ") ---\n";
    cout << "RR = " << RR << ", T = " << T << ", U = " << U
         << " | System: Airport Check-in Counter\n";
    cout << "N = 8 + (" << RR << " mod 5) = " << N << " records\n";
    cout << "Existing SearchID = " << getExistingSearchID()
         << " | MissingID = " << getMissingID()
         << " | VIP ID = " << getVipID() << " (Priority 1)\n\n";

    cout << "--- Generated Check-in Records ---\n";
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". ";
        printDetailed(data[i]);
        cout << "\n";
    }
    cout << "VIP: ";
    printDetailed(vipRecord);
    cout << "\n";
}

// ---------------- PART 1: Queue Using Singly Linked List --------------------
class PassengerQueue {
private:
    struct Node {
        Passenger data;
        Node* next;
        explicit Node(const Passenger& p) : data(p), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    PassengerQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    ~PassengerQueue() { clear(); }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int getSize() const {
        return count;
    }

    void enqueue(const Passenger& p) {
        Node* newNode = new Node(p);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool dequeue(Passenger& removed) {
        if (isEmpty()) {
            return false;
        }
        Node* temp = frontNode;
        removed = frontNode->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool front(Passenger& result) const {
        if (isEmpty()) return false;
        result = frontNode->data;
        return true;
    }

    bool rear(Passenger& result) const {
        if (isEmpty()) return false;
        result = rearNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue (Size 0): EMPTY\n";
            return;
        }
        cout << "Queue (Size " << count << "): FRONT -> ";
        Node* curr = frontNode;
        while (curr != nullptr) {
            printCompact(curr->data);
            if (curr->next != nullptr) cout << " -> ";
            curr = curr->next;
        }
        cout << " <- REAR\n";
    }

    void clear() {
        Passenger temp;
        while (dequeue(temp)) {}
    }
};

// -------- PART 2: Priority Queue Using Sorted Singly Linked List ------------
class PriorityQueue {
private:
    struct Node {
        Passenger data;
        Node* next;
        explicit Node(const Passenger& p) : data(p), next(nullptr) {}
    };

    Node* head;
    int count;

public:
    PriorityQueue() : head(nullptr), count(0) {}
    ~PriorityQueue() { clear(); }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Inserts in ascending priority order (1 before 2 before 3).
    // Uses '<=' so earlier arrivals stay ahead on equal priority (FIFO tie-break).
    void enqueue(const Passenger& p) {
        Node* newNode = new Node(p);
        if (head == nullptr || p.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next != nullptr && curr->next->data.priority <= p.priority) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
        count++;
    }

    bool dequeue(Passenger& served) {
        if (isEmpty()) return false;
        Node* temp = head;
        served = head->data;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Priority Queue (Size 0): EMPTY\n";
            return;
        }
        cout << "HEAD -> ";
        Node* curr = head;
        while (curr != nullptr) {
            printCompact(curr->data);
            cout << " -> ";
            curr = curr->next;
        }
        cout << "NULL\n";
    }

    void clear() {
        Passenger temp;
        while (dequeue(temp)) {}
    }
};

// -------------- PART 3: Deque Using Doubly Linked List ----------------------
class PassengerDeque {
private:
    struct Node {
        Passenger data;
        Node* prev;
        Node* next;
        explicit Node(const Passenger& p) : data(p), prev(nullptr), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    PassengerDeque() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    ~PassengerDeque() { clear(); }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void insertFront(const Passenger& p) {
        Node* newNode = new Node(p);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->prev = newNode;
            frontNode = newNode;
        }
        count++;
    }

    void insertRear(const Passenger& p) {
        Node* newNode = new Node(p);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->prev = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool deleteFront(Passenger& removed) {
        if (isEmpty()) return false;
        Node* temp = frontNode;
        removed = frontNode->data;
        if (frontNode == rearNode) {
            frontNode = rearNode = nullptr;
        } else {
            frontNode = frontNode->next;
            frontNode->prev = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool deleteRear(Passenger& removed) {
        if (isEmpty()) return false;
        Node* temp = rearNode;
        removed = rearNode->data;
        if (frontNode == rearNode) {
            frontNode = rearNode = nullptr;
        } else {
            rearNode = rearNode->prev;
            rearNode->next = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque (Size 0): EMPTY\n";
            return;
        }
        cout << "Deque (Size " << count << "): FRONT <-> ";
        Node* curr = frontNode;
        while (curr != nullptr) {
            printCompact(curr->data);
            cout << " <-> ";
            curr = curr->next;
        }
        cout << "REAR\n";
    }

    void clear() {
        Passenger temp;
        while (deleteFront(temp)) {}
    }
};

// ---------------- PART 4: Sorting & Searching Algorithms --------------------
int linearSearch(const Passenger arr[], int count, const string& targetID, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < count; i++) {
        comparisons++;
        if (arr[i].id == targetID) {
            return i;
        }
    }
    return -1;
}

void bubbleSortByID(Passenger arr[], int count, int& swapsPerformed) {
    swapsPerformed = 0;
    for (int i = 0; i < count - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                Passenger temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapsPerformed++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int binarySearch(const Passenger arr[], int count, const string& targetID, int& comparisons) {
    int low = 0;
    int high = count - 1;
    int iteration = 0;
    comparisons = 0;

    cout << "Binary Search Trace for ID \"" << targetID << "\":\n";
    while (low <= high) {
        iteration++;
        int mid = low + (high - low) / 2;
        comparisons++; // One midpoint probe per iteration

        cout << "  Iter " << iteration
             << " | low=" << low
             << " | mid=" << mid
             << " | high=" << high
             << " | arr[mid].id=" << arr[mid].id << " | ";

        if (arr[mid].id == targetID) {
            cout << "MATCH FOUND\n";
            return mid;
        } else if (arr[mid].id < targetID) {
            cout << arr[mid].id << " < " << targetID
                 << " -> move low to " << (mid + 1) << "\n";
            low = mid + 1;
        } else {
            cout << arr[mid].id << " > " << targetID
                 << " -> move high to " << (mid - 1) << "\n";
            high = mid - 1;
        }
    }
    cout << "  Loop ended (low=" << low << " > high=" << high << ") -> NOT FOUND\n";
    return -1;
}

void displayArray(const Passenger arr[], int count, const string& title) {
    cout << "\n" << title << ":\n";
    for (int i = 0; i < count; i++) {
        cout << "  [" << i << "] ";
        printDetailed(arr[i]);
        cout << "\n";
    }
}

// --------------------- Practical Demonstration Routines ---------------------
void runPart1Menu(PassengerQueue& q, const Passenger baseData[]) {
    int choice;
    do {
        cout << "\n--- PART 1: QUEUE (SINGLY LINKED LIST - FIFO) ---\n";
        cout << "1. Run Required Assignment 3 Demo\n";
        cout << "2. Enqueue Custom Passenger\n";
        cout << "3. Dequeue One Passenger\n";
        cout << "4. View Front, Rear, and Queue Size\n";
        cout << "5. Display Queue\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            q.clear();
            cout << "\n[Step 1] Enqueueing all " << N << " generated records in original order...\n";
            for (int i = 0; i < N; i++) {
                q.enqueue(baseData[i]);
            }
            q.display();

            cout << "\n[Step 2] Dequeueing the first 3 records one at a time...\n";
            Passenger removed, fRec, rRec;
            for (int step = 1; step <= 3; step++) {
                if (q.dequeue(removed)) {
                    cout << "\nDequeue #" << step << " served: ";
                    printDetailed(removed);
                    cout << "\n";
                    if (q.front(fRec) && q.rear(rRec)) {
                        cout << "  Front: "; printCompact(fRec);
                        cout << " | Rear: "; printCompact(rRec);
                        cout << " | Size: " << q.getSize() << "\n";
                    } else {
                        cout << "  Queue is now empty (Size: 0)\n";
                    }
                }
            }

            cout << "\n[Step 3] Emptying remaining records to demonstrate empty condition...\n";
            while (q.dequeue(removed)) {
                cout << "  Removed: ";
                printCompact(removed);
                cout << " | Remaining Size: " << q.getSize() << "\n";
            }
            q.display();

            cout << "\n[Step 4] Attempting dequeue on an empty queue...\n";
            if (!q.dequeue(removed)) {
                cout << "Result: UNDERFLOW! Queue is empty; cannot dequeue.\n";
            }
        } else if (choice == 2) {
            Passenger p = inputCustomPassenger();
            q.enqueue(p);
            cout << "Enqueued successfully.\n";
            q.display();
        } else if (choice == 3) {
            Passenger removed;
            if (q.dequeue(removed)) {
                cout << "Dequeued: "; printDetailed(removed); cout << "\n";
            } else {
                cout << "Queue is empty! Cannot dequeue.\n";
            }
            q.display();
        } else if (choice == 4) {
            Passenger fRec, rRec;
            if (q.front(fRec) && q.rear(rRec)) {
                cout << "Front: "; printCompact(fRec);
                cout << "\nRear:  "; printCompact(rRec);
                cout << "\nSize:  " << q.getSize() << "\n";
            } else {
                cout << "Queue is EMPTY (Size: 0).\n";
            }
        } else if (choice == 5) {
            q.display();
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

void runPart2Menu(PriorityQueue& pq, const Passenger baseData[]) {
    int choice;
    do {
        cout << "\n--- PART 2: PRIORITY QUEUE (SORTED SINGLY LINKED LIST) ---\n";
        cout << "1. Run Required Assignment 3 Demo\n";
        cout << "2. Insert Custom Passenger\n";
        cout << "3. Serve Highest-Priority Passenger\n";
        cout << "4. Display Priority Queue\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            pq.clear();
            cout << "\n[Step 1] Inserting all " << N << " records individually (displaying after each):\n";
            for (int i = 0; i < N; i++) {
                cout << "\nInsert #" << (i + 1) << ": ";
                printCompact(baseData[i]);
                cout << "\n";
                pq.enqueue(baseData[i]);
                pq.display();
                if (i == 3) {
                    cout << "  >>> (Snapshot above is the exact 4-node state for the Hand-Drawn Diagram)\n";
                }
            }

            cout << "\n[Step 2] Serving and removing all records one at a time:\n";
            Passenger servedOrder[MAX_RECORDS];
            int servedCount = 0;
            Passenger served;
            while (pq.dequeue(served)) {
                servedOrder[servedCount++] = served;
                cout << "  Served #" << servedCount << ": ";
                printDetailed(served);
                cout << "\n";
            }

            cout << "\n[Step 3] Final Serving Order:\n  ";
            for (int i = 0; i < servedCount; i++) {
                cout << servedOrder[i].id << "(P" << servedOrder[i].priority << ")";
                if (i < servedCount - 1) cout << " -> ";
            }
            cout << "\n";
            pq.display();
        } else if (choice == 2) {
            Passenger p = inputCustomPassenger();
            pq.enqueue(p);
            cout << "Inserted into priority queue.\n";
            pq.display();
        } else if (choice == 3) {
            Passenger served;
            if (pq.dequeue(served)) {
                cout << "Served: "; printDetailed(served); cout << "\n";
            } else {
                cout << "Priority queue is empty!\n";
            }
            pq.display();
        } else if (choice == 4) {
            pq.display();
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

void runPart3Menu(PassengerDeque& dq, const Passenger baseData[], const Passenger& vipRecord) {
    int choice;
    do {
        cout << "\n--- PART 3: DEQUE (DOUBLY LINKED LIST) ---\n";
        cout << "1. Run Required Assignment 3 Demo\n";
        cout << "2. Insert Front (Custom)\n";
        cout << "3. Insert Rear (Custom)\n";
        cout << "4. Delete Front\n";
        cout << "5. Delete Rear\n";
        cout << "6. Display Deque\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            dq.clear();
            cout << "\n[Step 1] Inserting all " << N << " original records at REAR:\n";
            for (int i = 0; i < N; i++) {
                cout << "insertRear(" << baseData[i].id << "):\n  ";
                dq.insertRear(baseData[i]);
                dq.display();
            }

            cout << "\n[Step 2] Inserting VIP record at FRONT:\n";
            cout << "insertFront(" << vipRecord.id << " - " << vipRecord.name << "):\n  ";
            dq.insertFront(vipRecord);
            dq.display();

            Passenger removed;
            cout << "\n[Step 3] Removing most recently arrived original record from REAR:\n";
            if (dq.deleteRear(removed)) {
                cout << "deleteRear() removed: "; printCompact(removed); cout << "\n  ";
            }
            dq.display();

            cout << "\n[Step 4] Demonstrating insertion and deletion at BOTH ends:\n";
            if (dq.deleteFront(removed)) {
                cout << "deleteFront() removed: "; printCompact(removed); cout << "\n  ";
            }
            dq.display();

            Passenger urgentRecord = {
                makeTwoDigit(RR) + "98",
                "Zainab Noor (Medical)",
                "PK-785",
                "London (LHR)",
                "Wheelchair Assistance, 15 kg",
                1
            };
            cout << "insertFront(" << urgentRecord.id << " - " << urgentRecord.name << "):\n  ";
            dq.insertFront(urgentRecord);
            dq.display();

            cout << "insertRear(" << baseData[N - 1].id << " - " << baseData[N - 1].name << "):\n  ";
            dq.insertRear(baseData[N - 1]);
            dq.display();

            if (dq.deleteRear(removed)) {
                cout << "deleteRear() removed: "; printCompact(removed); cout << "\n  ";
            }
            dq.display();

            if (dq.deleteFront(removed)) {
                cout << "deleteFront() removed: "; printCompact(removed); cout << "\n  ";
            }
            dq.display();
        } else if (choice == 2) {
            dq.insertFront(inputCustomPassenger());
            dq.display();
        } else if (choice == 3) {
            dq.insertRear(inputCustomPassenger());
            dq.display();
        } else if (choice == 4) {
            Passenger removed;
            if (dq.deleteFront(removed)) {
                cout << "Deleted from FRONT: "; printDetailed(removed); cout << "\n";
            } else {
                cout << "Deque is empty!\n";
            }
            dq.display();
        } else if (choice == 5) {
            Passenger removed;
            if (dq.deleteRear(removed)) {
                cout << "Deleted from REAR: "; printDetailed(removed); cout << "\n";
            } else {
                cout << "Deque is empty!\n";
            }
            dq.display();
        } else if (choice == 6) {
            dq.display();
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

void runPart4Menu(const Passenger baseData[]) {
    Passenger arr[MAX_RECORDS];
    int count = N;
    bool isSorted = false;

    for (int i = 0; i < N; i++) arr[i] = baseData[i];

    int choice;
    do {
        cout << "\n--- PART 4: LINEAR & BINARY SEARCHING ---\n";
        cout << "1. Run Required Assignment 3 Demo (Existing=" << getExistingSearchID()
             << ", Missing=" << getMissingID() << ")\n";
        cout << "2. Custom Linear Search\n";
        cout << "3. Sort Array Ascending by Record ID (Bubble Sort)\n";
        cout << "4. Custom Binary Search (Requires Sorted Array)\n";
        cout << "5. Add Custom Record to Array\n";
        cout << "6. Display Current Array\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            // Reset to original N records
            count = N;
            for (int i = 0; i < N; i++) arr[i] = baseData[i];
            isSorted = false;

            string existingID = getExistingSearchID();
            string missingID  = getMissingID();

            displayArray(arr, count, "Original Array of Check-in Records");

            cout << "\n--- A. Linear Search ---\n";
            int linComp1 = 0, linComp2 = 0;
            int idx1 = linearSearch(arr, count, existingID, linComp1);
            if (idx1 != -1) {
                cout << "Existing ID \"" << existingID << "\": FOUND at index " << idx1
                     << " (" << linComp1 << " comparisons) -> ";
                printCompact(arr[idx1]); cout << "\n";
            } else {
                cout << "Existing ID \"" << existingID << "\": NOT FOUND ("
                     << linComp1 << " comparisons)\n";
            }

            int idx2 = linearSearch(arr, count, missingID, linComp2);
            if (idx2 != -1) {
                cout << "Missing ID  \"" << missingID << "\": FOUND at index " << idx2
                     << " (" << linComp2 << " comparisons)\n";
            } else {
                cout << "Missing ID  \"" << missingID << "\": NOT FOUND ("
                     << linComp2 << " comparisons)\n";
            }

            cout << "\n--- B. Sort Array & Binary Search ---\n";
            int swaps = 0;
            bubbleSortByID(arr, count, swaps);
            isSorted = true;
            cout << "Bubble Sort completed in ascending order of Record ID (swaps: " << swaps << ").\n";
            displayArray(arr, count, "Sorted Array");

            cout << "\n";
            int binComp1 = 0, binComp2 = 0;
            int bIdx1 = binarySearch(arr, count, existingID, binComp1);
            if (bIdx1 != -1) {
                cout << "Result: Existing ID \"" << existingID << "\" FOUND at index "
                     << bIdx1 << " | Comparisons: " << binComp1 << "\n";
            } else {
                cout << "Result: Existing ID \"" << existingID << "\" NOT FOUND | Comparisons: "
                     << binComp1 << "\n";
            }

            cout << "\n";
            int bIdx2 = binarySearch(arr, count, missingID, binComp2);
            if (bIdx2 != -1) {
                cout << "Result: Missing ID \"" << missingID << "\" FOUND at index "
                     << bIdx2 << " | Comparisons: " << binComp2 << "\n";
            } else {
                cout << "Result: Missing ID \"" << missingID << "\" NOT FOUND | Comparisons: "
                     << binComp2 << "\n";
            }
        } else if (choice == 2) {
            string target = readLine("Enter Record ID to search (Linear): ");
            int comps = 0;
            int idx = linearSearch(arr, count, target, comps);
            if (idx != -1) {
                cout << "FOUND at index " << idx << " (" << comps << " comparisons): ";
                printDetailed(arr[idx]); cout << "\n";
            } else {
                cout << "NOT FOUND (" << comps << " comparisons).\n";
            }
        } else if (choice == 3) {
            int swaps = 0;
            bubbleSortByID(arr, count, swaps);
            isSorted = true;
            cout << "Array sorted ascending by Record ID (swaps: " << swaps << ").\n";
            displayArray(arr, count, "Sorted Array");
        } else if (choice == 4) {
            if (!isSorted) {
                cout << "Array is not marked sorted yet. Please choose option 3 to sort first.\n";
            } else {
                string target = readLine("Enter Record ID to search (Binary): ");
                int comps = 0;
                int idx = binarySearch(arr, count, target, comps);
                if (idx != -1) {
                    cout << "FOUND at index " << idx << " (" << comps << " comparisons): ";
                    printDetailed(arr[idx]); cout << "\n";
                } else {
                    cout << "NOT FOUND (" << comps << " comparisons).\n";
                }
            }
        } else if (choice == 5) {
            if (count >= MAX_RECORDS) {
                cout << "Array is full!\n";
            } else {
                arr[count++] = inputCustomPassenger();
                isSorted = false;
                cout << "Record added. Re-sort before running Binary Search.\n";
            }
        } else if (choice == 6) {
            displayArray(arr, count, isSorted ? "Current Array (Sorted)" : "Current Array (Unsorted)");
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

// ------------------------------ main() --------------------------------------
int main() {
    displayBanner();

    Passenger baseData[MAX_RECORDS];
    Passenger vipRecord;
    loadPersonalizedData(baseData, vipRecord);

    PassengerQueue queue;
    PriorityQueue priorityQueue;
    PassengerDeque deque;

    int choice;
    do {
        cout << "\n========== AIRPORT CHECK-IN COUNTER MENU ==========\n";
        cout << "1. View Personalized Parameters & Generated Records\n";
        cout << "2. Part 1: Queue (Singly Linked List - FIFO)\n";
        cout << "3. Part 2: Priority Queue (Sorted Singly Linked List)\n";
        cout << "4. Part 3: Deque (Doubly Linked List)\n";
        cout << "5. Part 4: Searching (Linear & Binary Search)\n";
        cout << "6. Redisplay Identification Banner\n";
        cout << "0. Exit\n";
        choice = readInt("Select an option: ");

        switch (choice) {
            case 1: displayDataset(baseData, N, vipRecord); break;
            case 2: runPart1Menu(queue, baseData); break;
            case 3: runPart2Menu(priorityQueue, baseData); break;
            case 4: runPart3Menu(deque, baseData, vipRecord); break;
            case 5: runPart4Menu(baseData); break;
            case 6: displayBanner(); break;
            case 0: cout << "Exiting Airport Check-in Counter System. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please select 0 to 6.\n";
        }
    } while (choice != 0);

    return 0;
}