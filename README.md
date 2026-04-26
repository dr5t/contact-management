# 📱 Contact Management System — C++ Mini Project

A feature-rich, terminal-based Contact Management System demonstrating core C++ programming concepts including OOP, file handling, searching, sorting, and more.

---

## 📁 Project Structure

```
contact management/
├── main.cpp              ← Entry point & menu handlers
├── contact.h / .cpp      ← Contact class (OOP)
├── contactManager.h/.cpp ← ContactManager class (data operations)
├── ui.h / .cpp           ← UI helpers, ANSI colours, input forms
├── auth.h / .cpp         ← Password protection module
├── Makefile              ← Build system
└── README.md             ← This file
```

---

## 🚀 How to Build & Run

```bash
# Compile
make

# Run
./cms

# Compile + run in one step
make run

# Remove build artifacts
make clean
```

> **Requires:** `g++` with C++17 support.
> macOS — install via: `xcode-select --install`

---

## 🔐 Default Password

```
admin123
```

You are prompted for this on first launch.
The password is stored as a djb2 hash in `~/.cms/password.hash`.
Change it anytime from inside the program (feature 7 → Toggle Favorite, or re-run and use the password prompt).

---

## 💾 Persistent Storage

All data is saved in **`~/.cms/`** — your home directory — so contacts survive reboots and shutdowns, and the program works correctly regardless of which folder you run it from.

| File | Path |
|---|---|
| Contacts | `~/.cms/contacts.dat` |
| Password hash | `~/.cms/password.hash` |

The directory is created automatically on first run.

**File format** (pipe-delimited):
```
John Doe|9876543210|john@example.com|123 Main St|0
Jane Smith|9123456789|jane@example.com|456 Park Ave|1
```
`Name | Phone | Email | Address | IsFavorite(0/1)`

---

## ✅ Features Implemented

### 🔹 Core Features
| Feature | Details |
|---|---|
| **Add Contact** | Name, Phone, Email, Address with full input validation |
| **Display Contacts** | Detailed list view + compact tabular view |
| **Search** | 4 search modes (see below) |
| **Update Contact** | Edit any field; leave blank to keep existing value |
| **Delete Contact** | Single delete with confirmation prompt |

### 🔹 Intermediate Features
| Feature | Details |
|---|---|
| **File Handling** | Auto-saves on exit, auto-loads on startup (`fstream`) |
| **Persistent Storage** | Data stored in `~/.cms/` — survives reboots |
| **Sort Contacts** | 3 algorithms: STL sort, Bubble Sort, Selection Sort |
| **Duplicate Detection** | Blocks duplicate phone numbers on add & update |
| **Menu-Driven Interface** | Colour-coded, boxed terminal menus |

### 🔹 Advanced Features
| Feature | Details |
|---|---|
| **OOP — Classes** | `Contact` class + `ContactManager` class |
| **Vectors** | All contacts stored in `std::vector<Contact>` |
| **Favorite Contacts** | Mark/unmark ★, dedicated favorites view |
| **Search Suggestions** | Prefix-based partial name search (e.g. "Ra" → "Rahul") |
| **Password Protection** | 3-attempt lockout, djb2 hashing, persistent hash file |
| **Export / Backup** | Save contacts to any custom file path |
| **Delete All** | Mass delete with double confirmation |

---

## 🔍 Search Modes

1. **Linear Search by Name** — substring match (`"kumar"` finds `"Raj Kumar"`)
2. **Binary Search by Name** — exact name match; auto-sorts list first (O(log n))
3. **Search by Phone** — full or partial phone number match
4. **Smart Suggestions** — prefix search; type `"Ra"` to see all names starting with Ra

---

## 📊 Sorting Algorithms

| Algorithm | Complexity | Notes |
|---|---|---|
| STL `std::sort` | O(n log n) | IntroSort — fastest |
| Bubble Sort | O(n²) | With early-exit optimisation |
| Selection Sort | O(n²) | In-place swaps |

All sorts are case-insensitive and alphabetical.

---

## 🧠 C++ Concepts Demonstrated

- **Classes & Objects** — `Contact`, `ContactManager`
- **Vectors** — `std::vector<Contact>`
- **File I/O** — `std::ifstream`, `std::ofstream`
- **Sorting** — Bubble Sort, Selection Sort, STL `std::sort`
- **Searching** — Linear, Binary, Partial/Prefix
- **Input Validation** — Phone (10/12 digits), Email format check
- **Namespaces** — `UI::`, `Auth::`
- **String manipulation** — `std::string`, case-insensitive compare
- **Operator overloading** — `operator<`, `operator==` on `Contact`
- **ANSI escape codes** — coloured terminal output
- **System calls** — masked password input (`termios` on macOS/Linux), `mkdir`
- **Environment variables** — `std::getenv("HOME")` for portable home-dir path
