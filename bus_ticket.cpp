// ============================================================
//  BUS TICKET MANAGEMENT SYSTEM
//  Uses only: functions, arrays, conditionals, loops, strings
//  Works in Dev C++ (no C++11 features used)
// ============================================================

#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

// ---------------- Constants ----------------
const int MAX_BUS     = 5;     // number of buses
const int SEATS       = 20;    // seats in every bus (1 to 20)
const int MAX_TICKETS = 100;   // maximum tickets that can be stored
const double CANCEL_REFUND = 0.80;   // 80% refund on cancellation
const string ADMIN_PASSWORD = "admin123";

// ---------------- Bus data (arrays) ----------------
int    busNo[MAX_BUS];
string busName[MAX_BUS];
string source[MAX_BUS];
string destination[MAX_BUS];
string depTime[MAX_BUS];
double fare[MAX_BUS];

// seatMap[bus][seat] : 0 = free, otherwise stores the ticket ID
int seatMap[MAX_BUS][SEATS + 1];

// ---------------- Ticket data (arrays) ----------------
int    ticketId[MAX_TICKETS];
string passengerName[MAX_TICKETS];
int    passengerAge[MAX_TICKETS];
int    ticketBus[MAX_TICKETS];     // bus index (0 to MAX_BUS-1)
int    ticketSeat[MAX_TICKETS];
double amountPaid[MAX_TICKETS];
bool   ticketActive[MAX_TICKETS];  // true = booked, false = cancelled

int    ticketCount = 0;            // total tickets created so far
double totalRevenue = 0;           // money earned (after refunds)

// ============================================================
//  Helper functions
// ============================================================

// Read an integer safely (avoids input buffer problems)
int readInt()
{
    string s;
    getline(cin, s);
    return atoi(s.c_str());
}

// Wait for user to press Enter
void pause()
{
    string s;
    cout << "\nPress Enter to continue...";
    getline(cin, s);
}

void clearScreen()
{
    system("cls");   // use system("clear") on Linux/Mac
}

void line()
{
    cout << "--------------------------------------------------------------------\n";
}

// Count free seats in a bus
int countFreeSeats(int b)
{
    int count = 0;
    for (int s = 1; s <= SEATS; s++)
    {
        if (seatMap[b][s] == 0)
            count++;
    }
    return count;
}

// Find the array position of a ticket ID. Returns -1 if not found
int findTicket(int id)
{
    for (int i = 0; i < ticketCount; i++)
    {
        if (ticketId[i] == id)
            return i;
    }
    return -1;
}

// ============================================================
//  Setup
// ============================================================
void initData()
{
    busNo[0] = 101; busName[0] = "Express Travels";  source[0] = "Lahore";    destination[0] = "Islamabad"; depTime[0] = "06:00 AM"; fare[0] = 1500;
    busNo[1] = 102; busName[1] = "Royal Cruiser";    source[1] = "Karachi";   destination[1] = "Hyderabad"; depTime[1] = "08:30 AM"; fare[1] = 800;
    busNo[2] = 103; busName[2] = "Sky Liner";        source[2] = "Islamabad"; destination[2] = "Peshawar";  depTime[2] = "10:00 AM"; fare[2] = 900;
    busNo[3] = 104; busName[3] = "Night Rider";      source[3] = "Lahore";    destination[3] = "Multan";    depTime[3] = "07:00 PM"; fare[3] = 1200;
    busNo[4] = 105; busName[4] = "Comfort Line";     source[4] = "Karachi";   destination[4] = "Quetta";    depTime[4] = "09:00 PM"; fare[4] = 2500;

    // all seats free at start
    for (int b = 0; b < MAX_BUS; b++)
    {
        for (int s = 0; s <= SEATS; s++)
            seatMap[b][s] = 0;
    }
}

// ============================================================
//  Display functions
// ============================================================
void displayBuses()
{
    cout << "\n==================== AVAILABLE BUSES ====================\n";
    cout << left << setw(5) << "No." << setw(8) << "Bus#"
         << setw(17) << "Name" << setw(11) << "From"
         << setw(11) << "To" << setw(11) << "Time"
         << setw(7) << "Fare" << "Free" << endl;
    line();
    for (int i = 0; i < MAX_BUS; i++)
    {
        cout << left << setw(5) << (i + 1) << setw(8) << busNo[i]
             << setw(17) << busName[i] << setw(11) << source[i]
             << setw(11) << destination[i] << setw(11) << depTime[i]
             << setw(7) << fare[i] << countFreeSeats(i) << endl;
    }
    line();
}

// Show seat layout: [XX] = booked, number = free
void showSeats(int b)
{
    cout << "\nSeat layout for " << busName[b] << " (" << source[b]
         << " to " << destination[b] << ")\n";
    cout << "[XX] = Booked    Number = Available\n\n";

    for (int s = 1; s <= SEATS; s++)
    {
        if (seatMap[b][s] == 0)
            cout << " " << setw(2) << s << "  ";
        else
            cout << "[XX] ";

        // 4 seats per row, aisle after 2 seats
        if (s % 4 == 2)
            cout << "   ";
        if (s % 4 == 0)
            cout << endl;
    }
    cout << "\nFree seats: " << countFreeSeats(b) << " / " << SEATS << endl;
}

void printTicket(int t)
{
    int b = ticketBus[t];
    cout << "\n+------------------------------------------+\n";
    cout << "|              BUS TICKET                  |\n";
    cout << "+------------------------------------------+\n";
    cout << "  Ticket ID  : " << ticketId[t] << endl;
    cout << "  Passenger  : " << passengerName[t] << endl;
    cout << "  Age        : " << passengerAge[t] << endl;
    cout << "  Bus        : " << busName[b] << " (" << busNo[b] << ")" << endl;
    cout << "  Route      : " << source[b] << " -> " << destination[b] << endl;
    cout << "  Departure  : " << depTime[b] << endl;
    cout << "  Seat No.   : " << ticketSeat[t] << endl;
    cout << "  Amount Paid: Rs. " << amountPaid[t] << endl;
    if (ticketActive[t])
        cout << "  Status     : CONFIRMED\n";
    else
        cout << "  Status     : CANCELLED\n";
    cout << "+------------------------------------------+\n";
}

// ============================================================
//  Main features
// ============================================================

// Calculate fare: 50% discount for children (below 12) and senior citizens (60+)
double calculateFare(int b, int age)
{
    double price = fare[b];
    if (age < 12 || age >= 60)
        price = price / 2;
    return price;
}

void bookTicket()
{
    displayBuses();

    cout << "Select bus (1-" << MAX_BUS << "): ";
    int choice = readInt();
    if (choice < 1 || choice > MAX_BUS)
    {
        cout << "Invalid bus selection!\n";
        return;
    }
    int b = choice - 1;

    if (countFreeSeats(b) == 0)
    {
        cout << "Sorry, this bus is full!\n";
        return;
    }

    cout << "How many tickets do you want to book? ";
    int n = readInt();
    if (n < 1 || n > countFreeSeats(b))
    {
        cout << "Invalid number of tickets (or not enough seats).\n";
        return;
    }

    for (int i = 1; i <= n; i++)
    {
        if (ticketCount >= MAX_TICKETS)
        {
            cout << "Ticket database is full!\n";
            return;
        }

        cout << "\n----- Passenger " << i << " -----\n";
        showSeats(b);

        // ask seat number until a valid free seat is chosen
        int seat = 0;
        while (true)
        {
            cout << "Enter seat number: ";
            seat = readInt();
            if (seat < 1 || seat > SEATS)
                cout << "Seat number must be between 1 and " << SEATS << ".\n";
            else if (seatMap[b][seat] != 0)
                cout << "Seat already booked. Choose another.\n";
            else
                break;
        }

        string name;
        cout << "Enter passenger name: ";
        getline(cin, name);

        int age = 0;
        while (true)
        {
            cout << "Enter passenger age: ";
            age = readInt();
            if (age >= 1 && age <= 120)
                break;
            cout << "Please enter a valid age.\n";
        }

        // create the ticket
        int t = ticketCount;
        ticketId[t]      = 1001 + t;
        passengerName[t] = name;
        passengerAge[t]  = age;
        ticketBus[t]     = b;
        ticketSeat[t]    = seat;
        amountPaid[t]    = calculateFare(b, age);
        ticketActive[t]  = true;

        seatMap[b][seat] = ticketId[t];
        totalRevenue += amountPaid[t];
        ticketCount++;

        cout << "\nBooking successful!\n";
        printTicket(t);
    }
}

void cancelTicket()
{
    cout << "Enter Ticket ID to cancel: ";
    int id = readInt();
    int t = findTicket(id);

    if (t == -1)
    {
        cout << "Ticket not found!\n";
        return;
    }
    if (!ticketActive[t])
    {
        cout << "This ticket is already cancelled.\n";
        return;
    }

    printTicket(t);
    cout << "\nAre you sure you want to cancel? (y/n): ";
    string ans;
    getline(cin, ans);

    if (ans == "y" || ans == "Y")
    {
        double refund = amountPaid[t] * CANCEL_REFUND;
        ticketActive[t] = false;
        seatMap[ticketBus[t]][ticketSeat[t]] = 0;   // free the seat
        totalRevenue -= refund;

        cout << "\nTicket cancelled successfully.\n";
        cout << "Refund amount (80%): Rs. " << refund << endl;
    }
    else
    {
        cout << "Cancellation aborted.\n";
    }
}

void searchTicket()
{
    cout << "Enter Ticket ID: ";
    int id = readInt();
    int t = findTicket(id);

    if (t == -1)
        cout << "Ticket not found!\n";
    else
        printTicket(t);
}

// Search all tickets by passenger name
void searchByName()
{
    string name;
    cout << "Enter passenger name: ";
    getline(cin, name);

    bool found = false;
    for (int i = 0; i < ticketCount; i++)
    {
        if (passengerName[i] == name)
        {
            printTicket(i);
            found = true;
        }
    }
    if (!found)
        cout << "No tickets found for \"" << name << "\".\n";
}

// Shows all buses (timing, fare, free seats) and optionally the seat layout
void viewBusesAndSeats()
{
    displayBuses();
    cout << "Enter bus number (1-" << MAX_BUS << ") to see its seat layout, or 0 to go back: ";
    int choice = readInt();

    if (choice == 0)
        return;
    if (choice < 1 || choice > MAX_BUS)
    {
        cout << "Invalid bus selection!\n";
        return;
    }
    showSeats(choice - 1);
}

// ============================================================
//  Admin section
// ============================================================
void viewAllBookings()
{
    if (ticketCount == 0)
    {
        cout << "\nNo bookings yet.\n";
        return;
    }
    cout << "\n=========================== ALL BOOKINGS ===========================\n";
    cout << left << setw(8) << "ID" << setw(18) << "Passenger" << setw(6) << "Age"
         << setw(8) << "Bus#" << setw(6) << "Seat" << setw(10) << "Paid" << "Status" << endl;
    line();
    for (int i = 0; i < ticketCount; i++)
    {
        cout << left << setw(8) << ticketId[i] << setw(18) << passengerName[i]
             << setw(6) << passengerAge[i] << setw(8) << busNo[ticketBus[i]]
             << setw(6) << ticketSeat[i] << setw(10) << amountPaid[i];
        if (ticketActive[i])
            cout << "Confirmed" << endl;
        else
            cout << "Cancelled" << endl;
    }
    line();
}

void busReport()
{
    cout << "\n======================= BUS-WISE REPORT =======================\n";
    cout << left << setw(8) << "Bus#" << setw(18) << "Name"
         << setw(10) << "Booked" << setw(10) << "Free" << "Occupancy" << endl;
    line();
    for (int b = 0; b < MAX_BUS; b++)
    {
        int free = countFreeSeats(b);
        int booked = SEATS - free;
        int percent = (booked * 100) / SEATS;
        cout << left << setw(8) << busNo[b] << setw(18) << busName[b]
             << setw(10) << booked << setw(10) << free << percent << "%" << endl;
    }
    line();
    cout << "Total Revenue (after refunds): Rs. " << totalRevenue << endl;
}

void adminMenu()
{
    string pass;
    cout << "Enter admin password: ";
    getline(cin, pass);

    if (pass != ADMIN_PASSWORD)
    {
        cout << "Wrong password! Access denied.\n";
        return;
    }

    int choice;
    do
    {
        clearScreen();
        cout << "\n========== ADMIN MENU ==========\n";
        cout << "1. View all bookings\n";
        cout << "2. Bus-wise report & revenue\n";
        cout << "3. Back to main menu\n";
        cout << "Enter choice: ";
        choice = readInt();

        if (choice == 1)
            viewAllBookings();
        else if (choice == 2)
            busReport();
        else if (choice != 3)
            cout << "Invalid choice!\n";

        if (choice != 3)
            pause();
    } while (choice != 3);
}

// ============================================================
//  Main menu
// ============================================================
void showMenu()
{
    cout << "\n=====================================\n";
    cout << "     BUS TICKET MANAGEMENT SYSTEM\n";
    cout << "=====================================\n";
    cout << "1. View buses & seat availability\n";
    cout << "2. Book ticket\n";
    cout << "3. Cancel ticket\n";
    cout << "4. Search ticket by ID\n";
    cout << "5. Search ticket by passenger name\n";
    cout << "6. Admin login\n";
    cout << "7. Exit\n";
    cout << "-------------------------------------\n";
    cout << "Enter your choice: ";
}

int main()
{
    initData();
    int choice;

    do
    {
        clearScreen();
        showMenu();
        choice = readInt();
        cout << endl;

        switch (choice)
        {
            case 1: viewBusesAndSeats(); break;
            case 2: bookTicket();        break;
            case 3: cancelTicket();      break;
            case 4: searchTicket();      break;
            case 5: searchByName();      break;
            case 6: adminMenu();         break;
            case 7: cout << "Thank you for using the system. Goodbye!\n"; break;
            default: cout << "Invalid choice! Please try again.\n";
        }

        if (choice != 7 && choice != 6)
            pause();

    } while (choice != 7);

    return 0;
}
