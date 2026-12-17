# Shop Stock System

A desktop application for managing the stock of a small shop, built with C++20 and Qt 6.

## Features
- Add, edit and delete items (name, brand, price, quantity, low stock level)
- Record a sale, with an error message if there is not enough stock
- Save the stock to a file and load it again when the program starts
- Low stock rows are highlighted in the table
- Login with owner and cashier roles; cashiers can only sell and save
- Every sale is logged to sales.txt with item, quantity, price and date
- Owner-only report showing item count, stock value, low stock items and total sales

## Design
- Written in object-oriented C++ using C++20 modules
- Classes: Item, Inventory, and a simple exception hierarchy (StockException with OutOfStockException, ItemNotFoundException and FileException)
- The Qt window is a thin layer on top of the plain C++ classes

## How to build
1. Install Qt 6 with Qt Creator and the MinGW kit
2. Open CMakeLists.txt in Qt Creator
3. In the kit settings, set the CMake generator to Ninja (needed for modules)
4. Build and run

## Planned
- User logins
- Reports
- Customer records

## Author
Halid, Computer Science student at the University of Johannesburg
