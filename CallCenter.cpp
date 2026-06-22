#ifndef CALLCENTER_CPP
#define CALLCENTER_CPP

#include <iostream>
#include <queue>
#include <vector>
#include <map>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include "Customer.cpp"

using namespace std;

// gives each priority a number for comparison
// Urgent = 4, High = 3, Normal = 2, Low = 1
int getPriorityValue(string priority)
{
    if (priority == "Urgent") return 4;
    if (priority == "High")   return 3;
    if (priority == "Normal") return 2;
    if (priority == "Low")    return 1;
    return 2;
}

// tells priority_queue how to order customers
// higher priority number = served first
struct CompareCustomer
{
    bool operator()(Customer a, Customer b)
    {
        return getPriorityValue(a.priority) < getPriorityValue(b.priority);
    }
};

// priority queue — urgent customers go to front automatically
priority_queue<Customer, vector<Customer>, CompareCustomer> waitingQueue;

// resolved customers go here
vector<Customer> completedCalls;

// tracks how many times each issue type came in
map<string, int> issueStats;
map<string, int> priorityStats;

int nextID = 1001;

// single agent
string agentName  = "Ravi Sharma";
bool   agentFree  = true;
int    agentCalls = 0;

// ─────────────────────────────────────────────
//  HELPER FUNCTIONS
// ─────────────────────────────────────────────

string getTime()
{
    time_t now = time(0);
    char buf[20];
    strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M", localtime(&now));
    return string(buf);
}

void printLine(char c = '-', int n = 45)
{
    cout << string(n, c) << "\n";
}

// ─────────────────────────────────────────────
//  FILE OPERATIONS
// ─────────────────────────────────────────────

void saveToFile(Customer c)
{
    ofstream file("customer_records.txt", ios::app);

    if (file.is_open())
    {
        file << c.customerID   << ","
             << c.customerName << ","
             << c.phoneNumber  << ","
             << c.issueType    << ","
             << c.priority     << ","
             << c.status       << ","
             << c.attempts     << ","
             << c.agentName    << ","
             << c.arrivalTime  << ","
             << c.resolvedTime << "\n";

        file.close();
    }
}

void loadFromFile()
{
    ifstream file("customer_records.txt");

    if (!file.is_open())
        return;

    string line;
    int maxID = 1000;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        Customer c;
        stringstream ss(line);
        string part;
        int col = 0;

        // split each line by comma and fill customer fields
        while (getline(ss, part, ','))
        {
            if (col == 0) c.customerID   = stoi(part);
            if (col == 1) c.customerName = part;
            if (col == 2) c.phoneNumber  = part;
            if (col == 3) c.issueType    = part;
            if (col == 4) c.priority     = part;
            if (col == 5) c.status       = part;
            if (col == 6) c.attempts     = stoi(part);
            if (col == 7) c.agentName    = part;
            if (col == 8) c.arrivalTime  = part;
            if (col == 9) c.resolvedTime = part;
            col++;
        }

        if (c.customerID > maxID)
            maxID = c.customerID;

        // rebuild stats from file so they are correct after restart
        issueStats[c.issueType]++;
        priorityStats[c.priority]++;

        if (c.status == "Resolved")
            completedCalls.push_back(c);
    }

    nextID = maxID + 1;
    file.close();

    cout << "  [Records loaded. Total resolved: " << completedCalls.size() << "]\n";
}

// ─────────────────────────────────────────────
//  1. ADD CUSTOMER
// ─────────────────────────────────────────────

void addCustomer()
{
    Customer c;
    c.customerID   = nextID++;
    c.attempts     = 0;
    c.arrivalTime  = getTime();
    c.resolvedTime = "-";

    cin.ignore();

    printLine();
    cout << "  NEW CUSTOMER REGISTRATION\n";
    printLine();

    cout << "  Customer Name  : ";
    getline(cin, c.customerName);

    cout << "  Phone Number   : ";
    getline(cin, c.phoneNumber);

    cout << "\n  Issue Type:\n";
    cout << "    1. Billing\n";
    cout << "    2. Technical\n";
    cout << "    3. Service Request\n";
    cout << "    4. Complaint\n";
    cout << "  Select (1-4)   : ";

    int a;
    cin >> a;
    cin.ignore();

    if (a == 1)      c.issueType = "Billing";
    else if (a == 2) c.issueType = "Technical";
    else if (a == 3) c.issueType = "Service Request";
    else if (a == 4) c.issueType = "Complaint";
    else             c.issueType = "General";

    cout << "\n  Priority:\n";
    cout << "    1. Low\n";
    cout << "    2. Normal\n";
    cout << "    3. High\n";
    cout << "    4. Urgent\n";
    cout << "  Select (1-4)   : ";

    int b;
    cin >> b;

    if (b == 1)      c.priority = "Low";
    else if (b == 2) c.priority = "Normal";
    else if (b == 3) c.priority = "High";
    else if (b == 4) c.priority = "Urgent";
    else             c.priority = "Normal";

    c.status = "Waiting";

    // ENQUEUE — add to priority queue — O(log n)
    // urgent customers automatically go ahead of normal ones
    waitingQueue.push(c);

    issueStats[c.issueType]++;
    priorityStats[c.priority]++;

    printLine();
    cout << "  Customer Added Successfully!\n";
    cout << "  Customer ID    : " << c.customerID        << "\n";
    cout << "  Queue Size     : " << waitingQueue.size() << "\n";
    cout << "  Arrival Time   : " << c.arrivalTime       << "\n";
    cout << "  Priority       : " << c.priority          << "\n";
    printLine();
}

// ─────────────────────────────────────────────
//  2. SERVE CUSTOMER
// ─────────────────────────────────────────────

void serveCustomer()
{
    if (waitingQueue.empty())
    {
        cout << "\n  No customers waiting in queue.\n";
        return;
    }

    if (!agentFree)
    {
        cout << "\n  Agent is currently busy. Finish current call first.\n";
        return;
    }

    // DEQUEUE — takes highest priority customer — O(log n)
    Customer c = waitingQueue.top();
    waitingQueue.pop();

    c.attempts++;
    c.agentName = agentName;
    agentFree   = false;
    agentCalls++;

    printLine('=');
    cout << "  SERVING CUSTOMER\n";
    printLine('=');
    cout << "  ID       : " << c.customerID   << "\n";
    cout << "  Name     : " << c.customerName << "\n";
    cout << "  Phone    : " << c.phoneNumber  << "\n";
    cout << "  Issue    : " << c.issueType    << "\n";
    cout << "  Priority : " << c.priority     << "\n";
    cout << "  Agent    : " << c.agentName    << "\n";
    cout << "  Attempt  : " << c.attempts     << "\n";
    printLine('=');

    char choice;
    cout << "  Issue Resolved? (Y/N): ";
    cin >> choice;

    if (choice == 'Y' || choice == 'y')
    {
        c.status       = "Resolved";
        c.resolvedTime = getTime();
        completedCalls.push_back(c);
        saveToFile(c);
        agentFree = true;
        cout << "\n  Issue resolved at " << c.resolvedTime << "\n";
        cout << "  Agent is now free for next customer.\n";
    }
    else
    {
        c.status = "Pending";
        waitingQueue.push(c);
        agentFree = true;
        // save updated attempt count so it persists across restarts
        saveToFile(c);
        cout << "\n  Issue unresolved. Customer re-added to queue.\n";
    }

    cout << "  Remaining in queue: " << waitingQueue.size() << "\n";
}

// ─────────────────────────────────────────────
//  3. VIEW NEXT CUSTOMER
// ─────────────────────────────────────────────

void viewNextCustomer()
{
    if (waitingQueue.empty())
    {
        cout << "\n  Queue is empty.\n";
        return;
    }

    // TOP — peek highest priority without removing — O(1)
    Customer c = waitingQueue.top();

    printLine();
    cout << "  NEXT TO BE SERVED\n";
    printLine();
    cout << "  ID       : " << c.customerID   << "\n";
    cout << "  Name     : " << c.customerName << "\n";
    cout << "  Phone    : " << c.phoneNumber  << "\n";
    cout << "  Issue    : " << c.issueType    << "\n";
    cout << "  Priority : " << c.priority     << "\n";
    cout << "  Status   : " << c.status       << "\n";
    cout << "  Arrived  : " << c.arrivalTime  << "\n";
    cout << "  Attempts : " << c.attempts     << "\n";
    printLine();
}

// ─────────────────────────────────────────────
//  4. DISPLAY QUEUE
// ─────────────────────────────────────────────

void displayQueue()
{
    if (waitingQueue.empty())
    {
        cout << "\n  Queue is currently empty.\n";
        return;
    }

    // copy queue so original stays untouched
    priority_queue<Customer, vector<Customer>, CompareCustomer> temp = waitingQueue;
    int pos = 1;

    printLine('=');
    cout << "  WAITING QUEUE (" << waitingQueue.size() << " customers)\n";
    cout << "  Order: Urgent > High > Normal > Low\n";
    printLine('=');
    cout << left
         << setw(5)  << "No."
         << setw(7)  << "ID"
         << setw(18) << "Name"
         << setw(16) << "Issue"
         << setw(10) << "Priority"
         << "Status\n";
    printLine();

    while (!temp.empty())
    {
        Customer c = temp.top();
        cout << left
             << setw(5)  << pos++
             << setw(7)  << c.customerID
             << setw(18) << c.customerName.substr(0, 17)
             << setw(16) << c.issueType.substr(0, 15)
             << setw(10) << c.priority
             << c.status << "\n";
        temp.pop();
    }
    printLine('=');
}

// ─────────────────────────────────────────────
//  5. TOTAL WAITING
// ─────────────────────────────────────────────

void totalWaitingCalls()
{
    cout << "\n  Total Waiting : " << waitingQueue.size() << " customer(s)\n";
}

// ─────────────────────────────────────────────
//  6. VIEW COMPLETED CALLS
// ─────────────────────────────────────────────

void viewCompletedCalls()
{
    if (completedCalls.empty())
    {
        cout << "\n  No completed calls yet.\n";
        return;
    }

    printLine('=');
    cout << "  COMPLETED CALLS (" << completedCalls.size() << " total)\n";
    printLine('=');
    cout << left
         << setw(7)  << "ID"
         << setw(16) << "Name"
         << setw(14) << "Issue"
         << setw(10) << "Priority"
         << setw(8)  << "Tries"
         << "Resolved At\n";
    printLine();

    for (int i = 0; i < completedCalls.size(); i++)
    {
        Customer c = completedCalls[i];
        cout << left
             << setw(7)  << c.customerID
             << setw(16) << c.customerName.substr(0, 15)
             << setw(14) << c.issueType.substr(0, 13)
             << setw(10) << c.priority
             << setw(8)  << c.attempts
             << c.resolvedTime << "\n";
    }
    printLine('=');
}

// ─────────────────────────────────────────────
//  7. SEARCH CUSTOMER
// ─────────────────────────────────────────────

void searchCustomer()
{
    cout << "\n  Search by:\n";
    cout << "  1. Customer ID\n";
    cout << "  2. Customer Name\n";
    cout << "  Choice: ";

    int ch;
    cin >> ch;

    if (ch == 1)
    {
        int id;
        cout << "  Enter Customer ID: ";
        cin >> id;

        // search waiting queue first
        priority_queue<Customer, vector<Customer>, CompareCustomer> temp = waitingQueue;
        while (!temp.empty())
        {
            Customer c = temp.top();
            if (c.customerID == id)
            {
                printLine();
                cout << "  Found in WAITING QUEUE\n";
                printLine();
                cout << "  ID       : " << c.customerID   << "\n";
                cout << "  Name     : " << c.customerName << "\n";
                cout << "  Issue    : " << c.issueType    << "\n";
                cout << "  Priority : " << c.priority     << "\n";
                cout << "  Status   : " << c.status       << "\n";
                cout << "  Attempts : " << c.attempts     << "\n";
                return;
            }
            temp.pop();
        }

        // then search completed calls
        for (int i = 0; i < completedCalls.size(); i++)
        {
            Customer c = completedCalls[i];
            if (c.customerID == id)
            {
                printLine();
                cout << "  Found in COMPLETED CALLS\n";
                printLine();
                cout << "  ID          : " << c.customerID   << "\n";
                cout << "  Name        : " << c.customerName << "\n";
                cout << "  Issue       : " << c.issueType    << "\n";
                cout << "  Status      : " << c.status       << "\n";
                cout << "  Agent       : " << c.agentName    << "\n";
                cout << "  Attempts    : " << c.attempts     << "\n";
                cout << "  Arrived At  : " << c.arrivalTime  << "\n";
                cout << "  Resolved At : " << c.resolvedTime << "\n";
                return;
            }
        }

        cout << "\n  Customer ID " << id << " not found.\n";
    }
    else
    {
        cin.ignore();
        string name;
        cout << "  Enter Name: ";
        getline(cin, name);

        // convert to lowercase so search is not case sensitive
        string nameLow = name;
        for (int i = 0; i < nameLow.size(); i++)
            nameLow[i] = tolower(nameLow[i]);

        bool found = false;

        priority_queue<Customer, vector<Customer>, CompareCustomer> temp = waitingQueue;
        while (!temp.empty())
        {
            Customer c = temp.top();
            string cLow = c.customerName;
            for (int i = 0; i < cLow.size(); i++)
                cLow[i] = tolower(cLow[i]);
            if (cLow.find(nameLow) != string::npos)
            {
                cout << "  [Waiting]  " << c.customerID << " | "
                     << c.customerName << " | " << c.priority << "\n";
                found = true;
            }
            temp.pop();
        }

        for (int i = 0; i < completedCalls.size(); i++)
        {
            Customer c = completedCalls[i];
            string cLow = c.customerName;
            for (int j = 0; j < cLow.size(); j++)
                cLow[j] = tolower(cLow[j]);
            if (cLow.find(nameLow) != string::npos)
            {
                cout << "  [Resolved] " << c.customerID << " | "
                     << c.customerName << " | " << c.resolvedTime << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "\n  No customer found with that name.\n";
    }
}

// ─────────────────────────────────────────────
//  8. ISSUE STATISTICS
// ─────────────────────────────────────────────

void issueStatistics()
{
    printLine('=');
    cout << "  ISSUE STATISTICS\n";
    printLine('=');

    if (issueStats.empty())
    {
        cout << "  No data available.\n";
    }
    else
    {
        cout << "  By Issue Type:\n";
        for (auto it = issueStats.begin(); it != issueStats.end(); it++)
            cout << "    " << left << setw(20) << it->first << ": " << it->second << "\n";
    }

    cout << "\n  By Priority:\n";
    cout << "    " << left << setw(20) << "Urgent" << ": " << priorityStats["Urgent"] << "\n";
    cout << "    " << left << setw(20) << "High"   << ": " << priorityStats["High"]   << "\n";
    cout << "    " << left << setw(20) << "Normal" << ": " << priorityStats["Normal"] << "\n";
    cout << "    " << left << setw(20) << "Low"    << ": " << priorityStats["Low"]    << "\n";

    printLine('=');
}

// ─────────────────────────────────────────────
//  9. GENERATE REPORT
// ─────────────────────────────────────────────

void generateReport()
{
    int total = waitingQueue.size() + completedCalls.size();

    double rate = 0;
    if (total > 0)
        rate = (completedCalls.size() * 100.0) / total;

    printLine('=', 50);
    cout << "  DAILY REPORT — " << getTime() << "\n";
    printLine('=', 50);
    cout << "  Waiting Calls      : " << waitingQueue.size()   << "\n";
    cout << "  Completed Calls    : " << completedCalls.size() << "\n";
    cout << "  Total Calls        : " << total                 << "\n";
    cout << fixed << setprecision(1);
    cout << "  Resolution Rate    : " << rate                  << "%\n";

    printLine('-', 50);
    cout << "\n  AGENT DETAILS:\n";
    printLine('-', 50);
    cout << "  Name           : " << agentName                    << "\n";
    cout << "  Status         : " << (agentFree ? "Free" : "Busy")<< "\n";
    cout << "  Calls Handled  : " << agentCalls                   << "\n";

    printLine('-', 50);
    cout << "\n  COMPLEXITY ANALYSIS:\n";
    printLine('-', 50);
    cout << "  " << left << setw(20) << "Operation" << setw(12) << "Time" << "Space\n";
    printLine('-', 50);
    cout << "  " << setw(20) << "Enqueue"       << setw(12) << "O(log n)" << "O(1)\n";
    cout << "  " << setw(20) << "Dequeue"       << setw(12) << "O(log n)" << "O(1)\n";
    cout << "  " << setw(20) << "Top/Peek"      << setw(12) << "O(1)"     << "O(1)\n";
    cout << "  " << setw(20) << "isEmpty"       << setw(12) << "O(1)"     << "O(1)\n";
    cout << "  " << setw(20) << "Search"        << setw(12) << "O(n)"     << "O(1)\n";
    cout << "  " << setw(20) << "Display"       << setw(12) << "O(n)"     << "O(1)\n";
    cout << "  " << setw(20) << "Overall Space" << setw(12) << "-"        << "O(n)\n";
    printLine('=', 50);
}

// ─────────────────────────────────────────────
//  MENU
// ─────────────────────────────────────────────

void displayMenu()
{
    cout << "\n";
    printLine('=', 45);
    cout << "   CALL CENTER CUSTOMER SERVICE SYSTEM\n";
    cout << "   Case Study 172 | Queue | ITM Skills University\n";
    printLine('=', 45);
    cout << "   1.  Add Customer\n";
    cout << "   2.  Serve Customer\n";
    cout << "   3.  View Next Customer\n";
    cout << "   4.  Display Queue\n";
    cout << "   5.  Total Waiting Calls\n";
    cout << "   6.  View Completed Calls\n";
    cout << "   7.  Search Customer\n";
    cout << "   8.  Issue Statistics\n";
    cout << "   9.  Generate Report\n";
    cout << "   0.  Exit\n";
    printLine('=', 45);
    cout << "   Enter Choice: ";
}

#endif