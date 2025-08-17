Development Documentation
# CodeLab1-Assessment-2 Vending Machine Utility App
Assessment 2 Vending Machine App C++ Coding

## Specification
This project is a Vending Machine program written in C++. The program includes:
- Menu of items (drinks and snacks) with prices and stock levels.
- Input validation for correct menu options and payment handling.
- Basket system allowing adding/removing items.
- Payment options: Cash (with change handling) and Card (with simulated processing).
- Discount feature (7% applied for totals over £15).
- Upsell suggestions based on basket contents.
- Stock system preventing purchase of sold-out items.

The code is structured with Object-Oriented Programming (OOP) principles, using a class `Item` to manage products. 
Input/output handling uses standard C++ libraries (`iostream`, `iomanip`, `sstream`, `vector`).

## System Flow
A flowchart (included in the Word assignment as a JPEG) demonstrates the logical process: menu display → 
item selection → basket updates → upsell suggestions → payment (cash/card) → stock updates → summary and exit.

## Technical Implementation
- **OOP and Classes**: `Item` class encapsulates product attributes (name, price, stock, basket quantity) and methods (add/remove basket, calculate total, reset basket).
- **Functions**: Used for modularity: `displayMenu`, `printBasketSummary`, `handleCashPayment`, `handleCardPayment`, `dispenseItems`.
- **Input Validation**: Implemented with `stringstream` to prevent program crashes and ensure correct numeric entries.
- **Upselling**: Implemented with conditional checks, suggesting cookies or chocolate when coffee is selected and vice versa.
- **Discount**: Automatically applied at checkout for totals over £15.
- **Error Handling**: Prevents invalid inputs, handles insufficient stock, manages returns gracefully.
- **Iteration and Selection**: While loops manage continuous shopping; if/else and switch logic used for choices and nested decisions.

## Critical Reflection
The program successfully integrates features beyond the minimum brief: upselling, discounts, robust input validation, 
and stock management. Reflection highlights understanding of sequencing, iteration, selection, OOP, vector, 
and modular code structure. Future improvements could include graphical interface, categories (e.g., hot drinks, snacks), and extended payment methods.

## Deliverables
- Vending Machine C++ code (to be uploaded to GitHub repository).
- Development Document (this file and accompanying report).
- Walkthrough video (7–8 minutes, link to be added in final submission).
- System flowchart (included in Word assignment as JPEG).

---
Author: Long Pham
Date: 15/09/2025
