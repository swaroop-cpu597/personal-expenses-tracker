# Personal Expense Tracker in C

A simple menu-driven C program to track daily expenses. Add, view, and delete entries, check totals by category, and keep your data saved in a text file.

## Features
- Add expenses (category, short note, and amount)
- View all expenses with the total spent
- Check total spending by category
- Delete an expense by its number
- Records are loaded from and saved to a text file automatically
- Invalid input (letters instead of numbers, zero or negative amounts) is rejected

## How to Compile and Run

Compile:
```bash
gcc personalexpensetracker.c -o tracker
```

Run:
```bash
./tracker        # Linux / macOS
tracker.exe      # Windows
```

## Menu
```
--- Expense Tracker ---
1. Add Expense
2. View All Expenses
3. View Total by Category
4. Delete Expense by Number
5. Exit
```

## Notes
- Category and note must be a **single word** (e.g. `Food`, `Lunch`). Use `-` or `_` instead of spaces. Anything typed after the first word is ignored.
- Category names are case-sensitive (`Food` and `food` are different).
- The amount must be a number greater than 0.
- Maximum of **100 expenses**.

## Data Storage
Expenses are stored in `expenses.txt` in the folder you run the program from. The file is created automatically, loaded when the program starts, and saved after every add, delete, and on exit.
