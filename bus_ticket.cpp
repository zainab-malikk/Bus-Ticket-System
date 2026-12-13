// ============================================================
//  BUS TICKET MANAGEMENT SYSTEM  (Basic C++)
//  - 3 buses are already stored in the program (bus number,
//    route, total seats, fare per seat).
//  - The user selects a bus from the list, then books or cancels.
//  Features:
//    1. Show buses with available seats
//    2. Check seat availability (seat map)
//    3. Book ticket(s) + automatic fare calculation
//    4. Cancel ticket
//    5. Admin panel (password protected): all bookings, total money
//       collected, booked seats of every bus
//    6. Passenger and booking data is stored in file "record.txt"
//  Works in Dev C++ and Visual Studio.
// ============================================================

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ---------- Limits ----------
const int NUM_BUSES    = 3;      // fixed number of buses
const int MAX_SEATS    = 50;
const int MAX_BOOKINGS = 200;
const string ADMIN_PASSWORD = "admin123";   // change the password here

// ---------- Bus data (arrays) ----------
string busNumber[NUM_BUSES];
string route[NUM_BUSES];
int    totalSeats[NUM_BUSES];
double farePerSeat[NUM_BUSES];
bool   seatTaken[NUM_BUSES][MAX_SEATS + 1];   // seat numbers start from 1

// ---------- Booking data (arrays) ----------
int    bookingId[MAX_BOOKINGS];
int    bookingBus[MAX_BOOKINGS];     // index of the bus
int    bookingSeat[MAX_BOOKINGS];
string passengerName[MAX_BOOKINGS];
int    passengerAge[MAX_BOOKINGS];
double bookingFare[MAX_BOOKINGS];
bool   bookingActive[MAX_BOOKINGS];  // true = booked, false = cancelled
int    bookingCount = 0;
int    nextBookingId = 1001;

// ------------------------------------------------------------
// Store the 3 fixed buses (runs once when the program starts)
// ------------------------------------------------------------
void setupBuses()
{
    busNumber[0]  = "KHI-101";
    route[0]      = "Karachi to Lahore";
    totalSeats[0] = 40;
    farePerSeat[0] = 3500;

    busNumber[1]  = "KHI-202";
    route[1]      = "Karachi to Islamabad";
    totalSeats[1] = 30;
    farePerSeat[1] = 4500;

    busNumber[2]  = "LHR-303";
    route[2]      = "Lahore to Islamabad";
    totalSeats[2] = 25;
    farePerSeat[2] = 1500;

    // all seats are empty at the start
    for (int b = 0; b < NUM_BUSES; b++)
    {
        for (int s = 0; s <= MAX_SEATS; s++)
            seatTaken[b][s] = false;
    }
}

// ------------------------------------------------------------
// Read an integer safely (keeps asking until a number is typed)
// ------------------------------------------------------------
int readInt()
{
    int x;
    while (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number: ";
    }
    cin.ignore(1000, '\n');   // remove the leftover Enter key
    return x;
}

// Count how many seats are still free on a bus
int countAvailable(int b)
{
    int free = 0;
    for (int s = 1; s <= totalSeats[b]; s++)
    {
        if (!seatTaken[b][s])
            free++;
    }
    return free;
}

// ------------------------------------------------------------
// Save a line into the file "record.txt" (appends at the end)
// ------------------------------------------------------------
void saveRecord(string status, int index)
{
    ofstream file("record.txt", ios::app);   // ios::app = add to end of file
    if (!file)
    {
        cout << "Warning: could not open record.txt\n";
        return;
    }
    file << status << " | ID: " << bookingId[index]
         << " | Passenger: " << passengerName[index]
         << " | Age: " << passengerAge[index]
         << " | Bus: " << busNumber[bookingBus[index]]
         << " | Route: " << route[bookingBus[index]]
         << " | Seat: " << bookingSeat[index]
         << " | Fare: " << bookingFare[index] << endl;
    file.close();
}

// ------------------------------------------------------------
// Show the list of buses with route, fare and available seats
// ------------------------------------------------------------
void showBuses()
{
    cout << "\n--- Available Buses ---\n";
    for (int i = 0; i < NUM_BUSES; i++)
    {
        cout << i + 1 << ". Bus No: " << busNumber[i]
             << " | Route: " << route[i]
             << " | Fare: Rs. " << farePerSeat[i]
             << " | Seats available: " << countAvailable(i)
             << " of " << totalSeats[i] << endl;
    }
}

// ------------------------------------------------------------
// Let the user choose a bus from the list.
// Returns the bus index (0 to 2), or -1 if the user enters 0.
// ------------------------------------------------------------
int selectBus(string message)
{
    showBuses();
    cout << "\n" << message << endl;
    cout << "Select bus (1-" << NUM_BUSES << ", or 0 to go back): ";
    int choice = readInt();

    while (choice < 0 || choice > NUM_BUSES)
    {
        cout << "Invalid choice. Select bus (1-" << NUM_BUSES << ", or 0 to go back): ";
        choice = readInt();
    }

    if (choice == 0)
        return -1;

    return choice - 1;     // convert to array index
}

// ------------------------------------------------------------
// Check seat availability (seat map)
// ------------------------------------------------------------
void checkAvailability()
{
    // the user chooses the bus first, then the seat map is shown
    int b = selectBus("Which bus do you want to check seat availability for?");
    if (b == -1)
        return;

    cout << "\nBus " << busNumber[b] << " (" << route[b] << ")\n";
    cout << "Total seats    : " << totalSeats[b] << endl;
    cout << "Available seats: " << countAvailable(b) << endl;
    cout << "Booked seats   : " << totalSeats[b] - countAvailable(b) << endl;

    // Seat map (uses the seatTaken array): [ 5] = empty, [XX] = booked
    cout << "\nSeat map ( [XX] = booked, number = empty ):\n";
    for (int s = 1; s <= totalSeats[b]; s++)
    {
        if (seatTaken[b][s])
            cout << "[XX] ";
        else
        {
            if (s < 10) cout << "[ " << s << "] ";
            else        cout << "[" << s << "] ";
        }

        if (s % 5 == 0)       // 5 seats per row
            cout << endl;
    }
    cout << endl;
}

// ------------------------------------------------------------
// Book ticket and calculate fare
// ------------------------------------------------------------
void bookTicket()
{
    int b = selectBus("Which bus do you want to book?");
    if (b == -1)
        return;

    int available = countAvailable(b);
    if (available == 0)
    {
        cout << "Sorry, this bus is full!\n";
        return;
    }

    cout << "\nYou selected " << busNumber[b] << " (" << route[b] << ")\n";
    cout << "Fare per seat: Rs. " << farePerSeat[b] << endl;
    cout << "Seats available: " << available << endl;
    cout << "How many tickets do you want to book? ";
    int tickets = readInt();

    if (tickets < 1 || tickets > available)
    {
        cout << "Invalid number of tickets.\n";
        return;
    }
    if (bookingCount + tickets > MAX_BOOKINGS)
    {
        cout << "Booking storage is full!\n";
        return;
    }

    double totalFare = 0;

    // loop once for every ticket
    for (int t = 1; t <= tickets; t++)
    {
        cout << "\n--- Ticket " << t << " of " << tickets << " ---\n";

        // choose a valid, free seat
        int seat;
        cout << "Enter seat number (1-" << totalSeats[b] << "): ";
        seat = readInt();
        while (seat < 1 || seat > totalSeats[b] || seatTaken[b][seat])
        {
            if (seat < 1 || seat > totalSeats[b])
                cout << "Seat does not exist. ";
            else
                cout << "Seat already booked. ";
            cout << "Enter another seat number: ";
            seat = readInt();
        }

        // passenger details
        cout << "Enter passenger name: ";
        getline(cin, passengerName[bookingCount]);

        cout << "Enter passenger age: ";
        int age = readInt();
        while (age < 1 || age > 120)
        {
            cout << "Enter a valid age: ";
            age = readInt();
        }
        passengerAge[bookingCount] = age;

        // ----- fare calculation -----
        double fare = farePerSeat[b];
        if (age < 12)
        {
            fare = fare / 2;            // children under 12 pay half
            cout << "Child discount applied (50%).\n";
        }
        else if (age >= 60)
        {
            fare = fare * 0.80;         // senior citizens get 20% off
            cout << "Senior citizen discount applied (20%).\n";
        }

        // save booking in the arrays
        bookingId[bookingCount]     = nextBookingId;
        bookingBus[bookingCount]    = b;
        bookingSeat[bookingCount]   = seat;
        bookingFare[bookingCount]   = fare;
        bookingActive[bookingCount] = true;
        seatTaken[b][seat]          = true;

        // save booking in the file
        saveRecord("BOOKED", bookingCount);

        // print ticket
        cout << "\n*** TICKET ***\n";
        cout << "Booking ID : " << bookingId[bookingCount] << endl;
        cout << "Passenger  : " << passengerName[bookingCount] << endl;
        cout << "Bus        : " << busNumber[b] << " (" << route[b] << ")\n";
        cout << "Seat No    : " << seat << endl;
        cout << "Fare       : Rs. " << fare << endl;

        totalFare = totalFare + fare;
        bookingCount++;
        nextBookingId++;
    }

    cout << "\nTotal fare for " << tickets << " ticket(s): Rs. " << totalFare << endl;
}

// ------------------------------------------------------------
// Cancel ticket
// ------------------------------------------------------------
void cancelTicket()
{
    cout << "Enter booking ID to cancel: ";
    int id = readInt();

    // search for the booking
    int found = -1;
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookingId[i] == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        cout << "Booking ID not found!\n";
        return;
    }
    if (!bookingActive[found])
    {
        cout << "This ticket is already cancelled.\n";
        return;
    }

    // free the seat and mark the booking as cancelled
    seatTaken[bookingBus[found]][bookingSeat[found]] = false;
    bookingActive[found] = false;

    double refund = bookingFare[found] * 0.80;   // 20% cancellation charge

    saveRecord("CANCELLED", found);

    cout << "\nTicket " << id << " cancelled successfully.\n";
    cout << "Refund amount (80% of fare): Rs. " << refund << endl;
}

// ------------------------------------------------------------
// Admin panel (password protected)
//   - all bookings
//   - total money collected
//   - booked seats of every bus
// ------------------------------------------------------------
void adminPanel()
{
    // ----- password check (3 attempts) -----
    string password;
    int attempts = 0;
    bool loggedIn = false;

    while (attempts < 3 && !loggedIn)
    {
        cout << "Enter admin password: ";
        getline(cin, password);

        if (password == ADMIN_PASSWORD)
            loggedIn = true;
        else
        {
            attempts++;
            cout << "Wrong password!\n";
        }
    }

    if (!loggedIn)
    {
        cout << "Too many wrong attempts. Access denied.\n";
        return;
    }

    cout << "\n===== ADMIN PANEL =====\n";

    // ----- 1. all bookings -----
    cout << "\n--- All Bookings ---\n";
    if (bookingCount == 0)
        cout << "No bookings yet.\n";

    for (int i = 0; i < bookingCount; i++)
    {
        cout << "ID: " << bookingId[i]
             << " | " << passengerName[i]
             << " | Age: " << passengerAge[i]
             << " | Bus: " << busNumber[bookingBus[i]]
             << " | Seat: " << bookingSeat[i]
             << " | Fare: Rs. " << bookingFare[i];
        if (bookingActive[i])
            cout << " | Status: Booked\n";
        else
            cout << " | Status: Cancelled\n";
    }

    // ----- 2. booked seats and money of every bus -----
    double totalMoney = 0;

    cout << "\n--- Booked Seats in Every Bus ---\n";
    for (int b = 0; b < NUM_BUSES; b++)
    {
        int bookedCount = 0;
        double busMoney = 0;

        cout << "\nBus " << busNumber[b] << " (" << route[b] << ")\n";
        cout << "Booked seat numbers: ";

        // list every seat marked as taken in the seatTaken array
        for (int s = 1; s <= totalSeats[b]; s++)
        {
            if (seatTaken[b][s])
            {
                cout << s << " ";
                bookedCount++;
            }
        }
        if (bookedCount == 0)
            cout << "none";

        // add up the fare of every active booking of this bus
        for (int i = 0; i < bookingCount; i++)
        {
            if (bookingBus[i] == b && bookingActive[i])
                busMoney = busMoney + bookingFare[i];
        }

        cout << "\nTotal booked: " << bookedCount << " of " << totalSeats[b]
             << " | Money collected: Rs. " << busMoney << endl;

        totalMoney = totalMoney + busMoney;
    }

    // ----- 3. total money of all buses -----
    cout << "\n-------------------------------------\n";
    cout << "TOTAL MONEY COLLECTED (booked tickets): Rs. " << totalMoney << endl;
    cout << "(Cancelled tickets are not counted)\n";
}

// ------------------------------------------------------------
// Main menu
// ------------------------------------------------------------
int main()
{
    setupBuses();      // store the 3 buses
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "   BUS TICKET MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Show Buses\n";
        cout << "2. Check Seat Availability\n";
        cout << "3. Book Ticket\n";
        cout << "4. Cancel Ticket\n";
        cout << "5. Admin Panel (password required)\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        choice = readInt();

        switch (choice)
        {
            case 1: showBuses();         break;
            case 2: checkAvailability(); break;
            case 3: bookTicket();        break;
            case 4: cancelTicket();      break;
            case 5: adminPanel();        break;
            case 0: cout << "Thank you for using the system. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}

