# Restaurant Management System (C++ / DSA)

![C++](https://img.shields.io/badge/C%2B%2B-17-00D9A0?style=flat-square) ![DSA](https://img.shields.io/badge/Data_Structures-6_custom-11191B?style=flat-square) ![Build](https://img.shields.io/badge/Build-passing-00D9A0?style=flat-square)

A console restaurant management system built for a Data Structures & Algorithms course — every core structure is hand-implemented, no STL containers for the main logic.

![Architecture](docs/architecture.png)

## Highlights

- **Four roles:** Admin, Waiter, Chef, Cashier — each with its own menu flow
- **Six custom data structures:** singly / doubly / circular linked lists, stack, queue, binary search tree
- **Systems:** menu, waitlist, orders, kitchen queue, payments, analytics
- Sample menu seeded on start (burgers, karahi, biryani, lassi…)
- Clean modular layout: `data_structures/`, `models/`, `systems/`, `roles/`, `utils/`

## Build & Run

```bash
g++ -std=c++17 -o rms main.cpp
./rms
```

Login as Admin, Waiter, Chef or Cashier from the main menu.

## Structure

| Folder | Contents |
|---|---|
| `data_structures/` | Linked lists, stack, queue, BST |
| `models/` | Customer, MenuItem, Order, Recipe, TableStatus, Transaction |
| `systems/` | Menu, Waitlist, Order, Kitchen, Payment, Analytics |
| `roles/` | Admin, Waiter, Chef, Cashier |
| `utils/` | Helpers, input handling, file handling |

## Author

**Muhammad Khubaib** — Software Engineering, COMSATS University Islamabad · [GitHub](https://github.com/ikhubaibktk) · [LinkedIn](https://www.linkedin.com/in/ikhubaibktk/)
