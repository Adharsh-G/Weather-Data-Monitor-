/*
 * ============================================================
 *   WEATHER DATA MONITORING APPLICATION
 *   Data Structures Project in C++
 *   Topics Covered:
 *     - Linked List (weather history log)
 *     - Stack (recent readings)
 *     - Queue (alert queue)
 *     - Binary Search Tree (sorted temperature records)
 * ============================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <climits>
using namespace std;

// ─────────────────────────────────────────
//  DATA MODEL: WeatherRecord
// ─────────────────────────────────────────
struct WeatherRecord {
    float temperature;   // in Celsius
    float humidity;      // in %
    float windSpeed;     // in km/h
    string condition;    // e.g., Sunny, Rainy
    string timestamp;

    WeatherRecord(float t, float h, float w, string c, string ts)
        : temperature(t), humidity(h), windSpeed(w), condition(c), timestamp(ts) {}

    void display() const {
        cout << fixed << setprecision(1);
        cout << "  [" << timestamp << "]"
             << "  Temp: " << temperature << " C"
             << "  Humidity: " << humidity << "%"
             << "  Wind: " << windSpeed << " km/h"
             << "  Condition: " << condition << "\n";
    }
};

// ─────────────────────────────────────────
//  1. LINKED LIST — Weather History Log
// ─────────────────────────────────────────
struct LLNode {
    WeatherRecord data;
    LLNode* next;
    LLNode(WeatherRecord r) : data(r), next(nullptr) {}
};

class WeatherHistory {
    LLNode* head;
    int count;
public:
    WeatherHistory() : head(nullptr), count(0) {}

    void addRecord(WeatherRecord r) {
        LLNode* node = new LLNode(r);
        node->next = head;
        head = node;
        count++;
    }

    void displayAll() const {
        if (!head) { cout << "  No records found.\n"; return; }
        LLNode* curr = head;
        int idx = 1;
        while (curr) {
            cout << "  #" << idx++ << " ";
            curr->data.display();
            curr = curr->next;
        }
    }

    float averageTemperature() const {
        if (!head) return 0;
        float sum = 0; int n = 0;
        LLNode* curr = head;
        while (curr) { sum += curr->data.temperature; n++; curr = curr->next; }
        return sum / n;
    }

    float maxTemperature() const {
        if (!head) return -999;
        float mx = head->data.temperature;
        LLNode* curr = head->next;
        while (curr) { if (curr->data.temperature > mx) mx = curr->data.temperature; curr = curr->next; }
        return mx;
    }

    float minTemperature() const {
        if (!head) return 999;
        float mn = head->data.temperature;
        LLNode* curr = head->next;
        while (curr) { if (curr->data.temperature < mn) mn = curr->data.temperature; curr = curr->next; }
        return mn;
    }

    int totalRecords() const { return count; }

    ~WeatherHistory() {
        while (head) { LLNode* tmp = head; head = head->next; delete tmp; }
    }
};

// ─────────────────────────────────────────
//  2. STACK — Recent Readings (Last N)
// ─────────────────────────────────────────
struct StackNode {
    WeatherRecord data;
    StackNode* next;
    StackNode(WeatherRecord r) : data(r), next(nullptr) {}
};

class RecentReadingsStack {
    StackNode* top;
    int size, maxSize;
public:
    RecentReadingsStack(int max = 5) : top(nullptr), size(0), maxSize(max) {}

    void push(WeatherRecord r) {
        if (size == maxSize) {
            // Remove bottom element (rebuild stack)
            StackNode* curr = top;
            StackNode* prev = nullptr;
            while (curr->next) { prev = curr; curr = curr->next; }
            if (prev) prev->next = nullptr;
            delete curr;
            size--;
        }
        StackNode* node = new StackNode(r);
        node->next = top;
        top = node;
        size++;
    }

    void displayTop() const {
        if (!top) { cout << "  Stack is empty.\n"; return; }
        cout << "  Latest reading:\n  ";
        top->data.display();
    }

    void displayAll() const {
        if (!top) { cout << "  Stack is empty.\n"; return; }
        StackNode* curr = top;
        int i = 1;
        while (curr) {
            cout << "  [" << i++ << "] ";
            curr->data.display();
            curr = curr->next;
        }
    }

    bool isEmpty() const { return top == nullptr; }

    ~RecentReadingsStack() {
        while (top) { StackNode* tmp = top; top = top->next; delete tmp; }
    }
};

// ─────────────────────────────────────────
//  3. QUEUE — Alert System
// ─────────────────────────────────────────
struct AlertQNode {
    string message;
    AlertQNode* next;
    AlertQNode(string m) : message(m), next(nullptr) {}
};

class AlertQueue {
    AlertQNode* front;
    AlertQNode* rear;
    int count;
public:
    AlertQueue() : front(nullptr), rear(nullptr), count(0) {}

    void enqueue(string msg) {
        AlertQNode* node = new AlertQNode(msg);
        if (!rear) { front = rear = node; }
        else { rear->next = node; rear = node; }
        count++;
    }

    void processAll() {
        if (!front) { cout << "  No pending alerts.\n"; return; }
        cout << "  Processing " << count << " alert(s):\n";
        while (front) {
            cout << "  *** ALERT *** " << front->message << "\n";
            AlertQNode* tmp = front;
            front = front->next;
            delete tmp;
            count--;
        }
        rear = nullptr;
    }

    int pendingCount() const { return count; }

    ~AlertQueue() {
        while (front) { AlertQNode* tmp = front; front = front->next; delete tmp; }
    }
};

// ─────────────────────────────────────────
//  4. BST — Temperature Records (Sorted)
// ─────────────────────────────────────────
struct BSTNode {
    float temperature;
    string timestamp;
    BSTNode* left;
    BSTNode* right;
    BSTNode(float t, string ts) : temperature(t), timestamp(ts), left(nullptr), right(nullptr) {}
};

class TemperatureBST {
    BSTNode* root;

    BSTNode* insert(BSTNode* node, float t, string ts) {
        if (!node) return new BSTNode(t, ts);
        if (t < node->temperature) node->left = insert(node->left, t, ts);
        else node->right = insert(node->right, t, ts);
        return node;
    }

    void inorder(BSTNode* node) const {
        if (!node) return;
        inorder(node->left);
        cout << fixed << setprecision(1);
        cout << "  " << node->temperature << " C  [" << node->timestamp << "]\n";
        inorder(node->right);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    TemperatureBST() : root(nullptr) {}

    void insert(float t, string ts) {
        root = insert(root, t, ts);
    }

    void displaySorted() const {
        if (!root) { cout << "  No temperature data in BST.\n"; return; }
        cout << "  Temperatures (ascending order):\n";
        inorder(root);
    }

    ~TemperatureBST() { destroy(root); }
};

// ─────────────────────────────────────────
//  UTILITY: Timestamp generator
// ─────────────────────────────────────────
string getTimestamp(int hour, int minute) {
    ostringstream oss;
    oss << "2025-05-03 " << setw(2) << setfill('0') << hour
        << ":" << setw(2) << setfill('0') << minute;
    return oss.str();
}

// ─────────────────────────────────────────
//  ALERT CHECKER
// ─────────────────────────────────────────
void checkAndEnqueueAlerts(const WeatherRecord& r, AlertQueue& aq) {
    if (r.temperature > 40.0f)
        aq.enqueue("EXTREME HEAT! Temperature = " + to_string((int)r.temperature) + " C");
    if (r.temperature < 5.0f)
        aq.enqueue("FREEZING ALERT! Temperature = " + to_string((int)r.temperature) + " C");
    if (r.humidity > 90.0f)
        aq.enqueue("HIGH HUMIDITY ALERT! Humidity = " + to_string((int)r.humidity) + "%");
    if (r.windSpeed > 80.0f)
        aq.enqueue("HIGH WIND WARNING! Wind Speed = " + to_string((int)r.windSpeed) + " km/h");
    if (r.condition == "Thunderstorm")
        aq.enqueue("THUNDERSTORM WARNING at " + r.timestamp);
}

// ─────────────────────────────────────────
//  SEPARATOR HELPERS
// ─────────────────────────────────────────
void printLine() { cout << string(62, '=') << "\n"; }
void printSection(const string& title) {
    printLine();
    cout << "  " << title << "\n";
    printLine();
}

// ─────────────────────────────────────────
//  MAIN MENU SYSTEM
// ─────────────────────────────────────────
void menu(WeatherHistory& history, RecentReadingsStack& stack,
          AlertQueue& alertQ, TemperatureBST& bst) {

    int choice;
    do {
        cout << "\n";
        printLine();
        cout << "       WEATHER DATA MONITORING APPLICATION\n";
        printLine();
        cout << "  1. Add New Weather Reading\n";
        cout << "  2. View Full History (Linked List)\n";
        cout << "  3. View Recent Readings (Stack)\n";
        cout << "  4. View Alerts Queue\n";
        cout << "  5. View Sorted Temperatures (BST)\n";
        cout << "  6. Show Statistics\n";
        cout << "  0. Exit\n";
        printLine();
        cout << "  Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            float t, h, w;
            string cond;
            int hour, minute;

            printSection("ADD NEW WEATHER READING");
            cout << "  Temperature (C): "; cin >> t;
            cout << "  Humidity (%): "; cin >> h;
            cout << "  Wind Speed (km/h): "; cin >> w;
            cin.ignore();
            cout << "  Condition (Sunny/Rainy/Cloudy/Thunderstorm/etc.): ";
            getline(cin, cond);
            cout << "  Hour (0-23): "; cin >> hour;
            cout << "  Minute (0-59): "; cin >> minute;

            string ts = getTimestamp(hour, minute);
            WeatherRecord rec(t, h, w, cond, ts);

            history.addRecord(rec);
            stack.push(rec);
            bst.insert(t, ts);
            checkAndEnqueueAlerts(rec, alertQ);

            cout << "\n  Record added successfully!\n";
            if (alertQ.pendingCount() > 0)
                cout << "  (" << alertQ.pendingCount() << " alert(s) pending in queue)\n";

        } else if (choice == 2) {
            printSection("FULL WEATHER HISTORY");
            history.displayAll();

        } else if (choice == 3) {
            printSection("RECENT READINGS (STACK - Last 5)");
            stack.displayAll();

        } else if (choice == 4) {
            printSection("ALERT QUEUE");
            alertQ.processAll();

        } else if (choice == 5) {
            printSection("SORTED TEMPERATURES (BST)");
            bst.displaySorted();

        } else if (choice == 6) {
            printSection("WEATHER STATISTICS");
            cout << fixed << setprecision(2);
            cout << "  Total Records     : " << history.totalRecords() << "\n";
            cout << "  Average Temp      : " << history.averageTemperature() << " C\n";
            cout << "  Max Temperature   : " << history.maxTemperature() << " C\n";
            cout << "  Min Temperature   : " << history.minTemperature() << " C\n";
            cout << "  Pending Alerts    : " << alertQ.pendingCount() << "\n";

        } else if (choice != 0) {
            cout << "  Invalid option. Try again.\n";
        }

    } while (choice != 0);

    cout << "\n  Exiting Weather Monitor. Goodbye!\n\n";
}

// ─────────────────────────────────────────
//  MAIN — Preloaded Demo Data
// ─────────────────────────────────────────
int main() {
    WeatherHistory history;
    RecentReadingsStack stack(5);
    AlertQueue alertQ;
    TemperatureBST bst;

    // Preload sample data
    vector<WeatherRecord> samples = {
        {28.5, 65.0, 20.0, "Sunny",        getTimestamp(8,  0)},
        {32.0, 70.0, 15.0, "Partly Cloudy",getTimestamp(10, 0)},
        {35.5, 80.0, 25.0, "Cloudy",       getTimestamp(12, 0)},
        {42.0, 55.0, 30.0, "Hot",          getTimestamp(14, 0)},  // heat alert
        {29.0, 92.0, 10.0, "Rainy",        getTimestamp(16, 0)},  // humidity alert
        {26.5, 88.0, 85.0, "Thunderstorm", getTimestamp(18, 0)},  // wind + storm alert
        {22.0, 75.0, 18.0, "Clear",        getTimestamp(20, 0)},
        { 3.5, 60.0, 12.0, "Cold",         getTimestamp(22, 0)},  // freezing alert
    };

    cout << "\n  Loading sample weather data...\n";
    for (auto& r : samples) {
        history.addRecord(r);
        stack.push(r);
        bst.insert(r.temperature, r.timestamp);
        checkAndEnqueueAlerts(r, alertQ);
    }
    cout << "  " << samples.size() << " records loaded. "
         << alertQ.pendingCount() << " alerts generated.\n";

    menu(history, stack, alertQ, bst);
    return 0;
}