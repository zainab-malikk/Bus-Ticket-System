# Bus Ticket Management System

A bus ticket booking and management system with a console version written in C++ and a web-based GUI.

**Live demo:** https://zainab-malikk.github.io/Bus-Ticket-System/gui/

## Features
- View 3 buses with route, fare and available seats
- Seat map showing booked and free seats
- Book one or more tickets with automatic fare calculation
- 50% discount for children under 12 and 20% discount for senior citizens (60+)
- Cancel tickets with an 80% refund
- Password-protected admin panel (3 attempts) showing all bookings, booked seats of every bus and total money collected
- The C++ version saves every booking and cancellation to `record.txt`
- The web GUI saves bookings in the browser, so they stay after a refresh

## Buses
| Bus No | Route | Seats | Fare per seat |
|---|---|---|---|
| KHI-101 | Karachi to Lahore | 40 | Rs. 3500 |
| KHI-202 | Karachi to Islamabad | 30 | Rs. 4500 |
| LHR-303 | Lahore to Islamabad | 25 | Rs. 1500 |

## Technologies Used
- C++ (arrays, functions, loops, conditions, strings, file handling)
- HTML, CSS and JavaScript (web GUI)

## How to Run

**Console version (C++):**
1. Open `bus_ticket.cpp` in Dev C++ or Visual Studio.
2. Compile and run.

**Web GUI:**
- Open the live demo link above, or download the repository and open `gui/index.html` in any browser.

**Admin password:** `admin123`

## Note
The C++ file is the console version of the system. The web GUI is a graphical version of the same system with the same buses, fares, discounts and refund rule.

## Team Members
- Zainab Malik (02-135262-032)
- Fatima Javed (02-135262-017)
- Abeer Zehra (02-135262-007)
