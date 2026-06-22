# 📞 Call Center Customer Service System

> **Case Study 172** — Data Structures & Algorithms with C++  
> ITM Skills University | B.Tech CSE 2025–29 | Semester II  
> **Submitted by:** Nimish (Roll No. 1004)

---

## 📌 About the Project

A console-based **Call Center Customer Service System** built in C++ that manages incoming customer calls using a **Priority Queue** (max-heap). Urgent calls are automatically served before low-priority ones, simulating a real-world call center environment.

---

## 🗂️ File Structure

| File | Purpose |
|------|---------|
| `Customer.cpp` | Defines the `Customer` struct — blueprint for one customer record |
| `CallCenter.cpp` | All business logic — enqueue, dequeue, search, file I/O, stats, report |
| `main.cpp` | Entry point — loads records, shows menu, dispatches user choices |
| `customer_records.txt` | Persistent data file — auto-created on first run |

---

## 🚀 How to Run

### Compile
```bash
g++ -o callcenter main.cpp
```

### Run
```bash
./callcenter        # Linux / Mac
callcenter.exe      # Windows
```

> Make sure all three `.cpp` files are in the **same folder** before compiling.

---

## 🧩 Features

| Option | Feature | Complexity |
|--------|---------|------------|
| 1 | Add Customer | O(log n) |
| 2 | Serve Customer | O(log n) |
| 3 | View Next Customer | O(1) |
| 4 | Display Queue | O(n) |
| 5 | Total Waiting Calls | O(1) |
| 6 | View Completed Calls | O(n) |
| 7 | Search Customer | O(n) |
| 8 | Issue Statistics | O(log k) |
| 9 | Generate Report | O(1) |
| 0 | Exit | — |

---

## 🧠 Data Structures Used

- **Priority Queue (Max-Heap)** — core data structure, serves highest priority customer first
- **Custom Comparator** — `CompareCustomer` struct ranks: Urgent=4, High=3, Normal=2, Low=1
- **Struct** — `Customer` holds all customer fields
- **Vector** — stores completed/resolved calls dynamically
- **Map** — tracks issue type and priority statistics
- **File Handling** — `ofstream`/`ifstream` for persistent storage across sessions

---

## ⚙️ System Architecture

```
Customer Input → Priority Queue (Heap) → Service Agent → Resolution
                        ↓
               File (customer_records.txt)
                        ↓
          Vector (completedCalls) + Map (stats)
```

---

## 📊 Complexity Summary

| Operation | Time | Space |
|-----------|------|-------|
| Enqueue | O(log n) | O(1) |
| Dequeue | O(log n) | O(1) |
| Peek / Top | O(1) | O(1) |
| Search | O(n) | O(1) |
| Display | O(n) | O(n) |
| Overall Space | — | O(n) |

---

## 💡 Why Priority Queue over Simple Queue?

A simple FIFO queue would serve a **Low** priority billing question before an **Urgent** server outage — which is unrealistic. A priority queue ensures critical issues are always handled first, making the system suitable for real-world use. The tradeoff is O(log n) instead of O(1), which is acceptable for the benefit gained.

---

## 📁 Sample Record Format (customer_records.txt)

```
1001,Nimish,9950946568,Service Request,Urgent,Resolved,1,Ravi Sharma,15/06/2026 19:04,15/06/2026 19:06
```

Fields: `ID, Name, Phone, IssueType, Priority, Status, Attempts, Agent, ArrivalTime, ResolvedTime`

---

## 🏫 Academic Info

- **University:** ITM Skills University
- **Program:** B.Tech Computer Science & Engineering
- **Batch:** 2025–29
- **Subject:** Data Structures & Algorithms with C++
- **Case Study:** 172 — Queue

---
