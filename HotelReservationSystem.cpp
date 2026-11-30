#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// ============================================================
// HOTEL RESERVATION MANAGEMENT SYSTEM
// C++ OOP Project - Console Based
// Concepts: Classes, Objects, Encapsulation, Constructors,
// Inheritance, Abstraction, Virtual Functions, Polymorphism,
// Function Overloading, Arrays, and File Handling
// ============================================================

const int MAX_CUSTOMERS = 200;
const int MAX_ROOMS = 100;
const int MAX_RESERVATIONS = 300;
const int MAX_BILLS = 300;

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getInteger(string message)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (!cin.fail())
        {
            clearInput();
            return value;
        }

        cout << "Invalid input. Please enter a number.\n";
        clearInput();
    }
}

double getAmount(string message)
{
    double value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (!cin.fail() && value >= 0)
        {
            clearInput();
            return value;
        }

        cout << "Invalid amount. Please enter zero or a positive number.\n";
        clearInput();
    }
}

string getText(string message)
{
    string value;
    cout << message;
    getline(cin, value);

    while (value.empty())
    {
        cout << "This field cannot be empty. Try again: ";
        getline(cin, value);
    }

    return value;
}

bool isLeapYear(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

bool isValidDate(int date)
{
    int year = date / 10000;
    int month = (date / 100) % 100;
    int day = date % 100;

    if (year < 1 || month < 1 || month > 12 || day < 1)
        return false;

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30,
                          31, 31, 30, 31, 30, 31 };

    if (month == 2 && isLeapYear(year))
        daysInMonth[1] = 29;

    return day <= daysInMonth[month - 1];
}

// Converts a calendar date into a day number for date calculations.
long long dateToDays(int date)
{
    int year = date / 10000;
    int month = (date / 100) % 100;
    int day = date % 100;

    year -= (month <= 2);
    int era = (year >= 0 ? year : year - 399) / 400;
    unsigned int yearOfEra = static_cast<unsigned int>(year - era * 400);
    unsigned int adjustedMonth = static_cast<unsigned int>(month + (month > 2 ? -3 : 9));
    unsigned int dayOfYear = (153 * adjustedMonth + 2) / 5 + day - 1;
    unsigned int dayOfEra = yearOfEra * 365 + yearOfEra / 4
                          - yearOfEra / 100 + dayOfYear;

    return static_cast<long long>(era) * 146097 + dayOfEra;
}

int nightsBetween(int checkIn, int checkOut)
{
    return static_cast<int>(dateToDays(checkOut) - dateToDays(checkIn));
}

void line()
{
    cout << "------------------------------------------------------------\n";
}

// Abstract base class
class Person
{
protected:
    int id;
    string name;
    string phone;

public:
    Person()
    {
        id = 0;
        name = "";
        phone = "";
    }

    Person(int i, string n, string p)
    {
        id = i;
        name = n;
        phone = p;
    }

    virtual void display() const = 0;

    int getID() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    string getPhone() const
    {
        return phone;
    }

    virtual ~Person() {}
};

// Inheritance
class Customer : public Person
{
private:
    string email;

public:
    Customer() : Person()
    {
        email = "";
    }

    Customer(int i, string n, string p, string e)
        : Person(i, n, p)
    {
        email = e;
    }

    string getEmail() const
    {
        return email;
    }

    void display() const override
    {
        cout << left << setw(10) << id
             << setw(22) << name
             << setw(18) << phone
             << email << "\n";
    }
};

class Room
{
private:
    int roomNumber;
    string roomType;
    double pricePerNight;
    int capacity;
    bool active;

public:
    Room()
    {
        roomNumber = 0;
        roomType = "";
        pricePerNight = 0;
        capacity = 1;
        active = true;
    }

    Room(int number, string type, double price, int people)
    {
        roomNumber = number;
        roomType = type;
        pricePerNight = price;
        capacity = people;
        active = true;
    }

    int getRoomNumber() const
    {
        return roomNumber;
    }

    string getRoomType() const
    {
        return roomType;
    }

    double getPrice() const
    {
        return pricePerNight;
    }

    int getCapacity() const
    {
        return capacity;
    }

    bool isActive() const
    {
        return active;
    }

    void setActive(bool value)
    {
        active = value;
    }

    void setRoomType(string value)
    {
        roomType = value;
    }

    void setPrice(double value)
    {
        pricePerNight = value;
    }

    void setCapacity(int value)
    {
        capacity = value;
    }

    void display() const
    {
        cout << left << setw(12) << roomNumber
             << setw(18) << roomType
             << setw(16) << fixed << setprecision(2) << pricePerNight
             << setw(12) << capacity
             << (active ? "Active" : "Maintenance") << "\n";
    }
};

class Reservation
{
private:
    int reservationID;
    int customerID;
    int roomNumber;
    int checkInDate;
    int checkOutDate;
    int guests;
    string status;

public:
    Reservation()
    {
        reservationID = 0;
        customerID = 0;
        roomNumber = 0;
        checkInDate = 0;
        checkOutDate = 0;
        guests = 0;
        status = "CANCELLED";
    }

    Reservation(int rid, int cid, int room, int inDate, int outDate,
                int guestCount, string currentStatus)
    {
        reservationID = rid;
        customerID = cid;
        roomNumber = room;
        checkInDate = inDate;
        checkOutDate = outDate;
        guests = guestCount;
        status = currentStatus;
    }

    int getID() const { return reservationID; }
    int getCustomerID() const { return customerID; }
    int getRoomNumber() const { return roomNumber; }
    int getCheckInDate() const { return checkInDate; }
    int getCheckOutDate() const { return checkOutDate; }
    int getGuests() const { return guests; }
    string getStatus() const { return status; }

    void setStatus(string value)
    {
        status = value;
    }

    void display() const
    {
        cout << left << setw(10) << reservationID
             << setw(12) << customerID
             << setw(10) << roomNumber
             << setw(14) << checkInDate
             << setw(14) << checkOutDate
             << setw(10) << guests
             << status << "\n";
    }
};

class Bill
{
private:
    int billID;
    int reservationID;
    double roomCharges;
    double extraCharges;
    double paidAmount;
    bool generated;

public:
    Bill()
    {
        billID = 0;
        reservationID = 0;
        roomCharges = 0;
        extraCharges = 0;
        paidAmount = 0;
        generated = false;
    }

    Bill(int bid, int rid, double room, double extra, double paid)
    {
        billID = bid;
        reservationID = rid;
        roomCharges = room;
        extraCharges = extra;
        paidAmount = paid;
        generated = true;
    }

    int getID() const { return billID; }
    int getReservationID() const { return reservationID; }
    double getTotal() const { return roomCharges + extraCharges; }
    double getPaid() const { return paidAmount; }
    double getBalance() const { return getTotal() - paidAmount; }
    double getExtraChargesForSave() const { return extraCharges; }
    bool isGenerated() const { return generated; }

    void addPayment(double amount)
    {
        paidAmount += amount;
    }

    void addExtraCharges(double amount)
    {
        extraCharges += amount;
    }

    void display() const
    {
        cout << left << setw(10) << billID
             << setw(14) << reservationID
             << setw(15) << fixed << setprecision(2) << roomCharges
             << setw(15) << extraCharges
             << setw(15) << getTotal()
             << setw(15) << paidAmount
             << getBalance() << "\n";
    }
};

class HotelSystem
{
private:
    Customer customers[MAX_CUSTOMERS];
    Room rooms[MAX_ROOMS];
    Reservation reservations[MAX_RESERVATIONS];
    Bill bills[MAX_BILLS];

    int customerCount;
    int roomCount;
    int reservationCount;
    int billCount;

    int nextCustomerID;
    int nextReservationID;
    int nextBillID;

    int findCustomerIndex(int customerID) const
    {
        for (int i = 0; i < customerCount; i++)
        {
            if (customers[i].getID() == customerID)
                return i;
        }
        return -1;
    }

    int findRoomIndex(int roomNumber) const
    {
        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i].getRoomNumber() == roomNumber)
                return i;
        }
        return -1;
    }

    int findReservationIndex(int reservationID) const
    {
        for (int i = 0; i < reservationCount; i++)
        {
            if (reservations[i].getID() == reservationID)
                return i;
        }
        return -1;
    }

    int findBillIndexByReservation(int reservationID) const
    {
        for (int i = 0; i < billCount; i++)
        {
            if (bills[i].getReservationID() == reservationID)
                return i;
        }
        return -1;
    }

    bool datesOverlap(int start1, int end1, int start2, int end2) const
    {
        return start1 < end2 && end1 > start2;
    }

    bool roomAvailable(int roomNumber, int startDate, int endDate,
                       int ignoredReservationID = -1) const
    {
        int roomIndex = findRoomIndex(roomNumber);

        if (roomIndex == -1 || !rooms[roomIndex].isActive())
            return false;

        for (int i = 0; i < reservationCount; i++)
        {
            if (reservations[i].getID() == ignoredReservationID)
                continue;

            string status = reservations[i].getStatus();

            if (reservations[i].getRoomNumber() == roomNumber &&
                (status == "BOOKED" || status == "CHECKED_IN"))
            {
                if (datesOverlap(startDate, endDate,
                                  reservations[i].getCheckInDate(),
                                  reservations[i].getCheckOutDate()))
                    return false;
            }
        }

        return true;
    }

    void saveCustomers() const
    {
        ofstream file("customers.txt");
        for (int i = 0; i < customerCount; i++)
        {
            file << customers[i].getID() << "|"
                 << customers[i].getName() << "|"
                 << customers[i].getPhone() << "|"
                 << customers[i].getEmail() << "\n";
        }
    }

    void saveRooms() const
    {
        ofstream file("rooms.txt");
        for (int i = 0; i < roomCount; i++)
        {
            file << rooms[i].getRoomNumber() << "|"
                 << rooms[i].getRoomType() << "|"
                 << rooms[i].getPrice() << "|"
                 << rooms[i].getCapacity() << "|"
                 << rooms[i].isActive() << "\n";
        }
    }

    void saveReservations() const
    {
        ofstream file("reservations.txt");
        for (int i = 0; i < reservationCount; i++)
        {
            file << reservations[i].getID() << "|"
                 << reservations[i].getCustomerID() << "|"
                 << reservations[i].getRoomNumber() << "|"
                 << reservations[i].getCheckInDate() << "|"
                 << reservations[i].getCheckOutDate() << "|"
                 << reservations[i].getGuests() << "|"
                 << reservations[i].getStatus() << "\n";
        }
    }

    void saveBills() const
    {
        ofstream file("bills.txt");
        for (int i = 0; i < billCount; i++)
        {
            file << bills[i].getID() << "|"
                 << bills[i].getReservationID() << "|"
                 << bills[i].getTotal() - bills[i].getExtraChargesForSave() << "|"
                 << bills[i].getExtraChargesForSave() << "|"
                 << bills[i].getPaid() << "\n";
        }
    }

    void saveAll() const
    {
        saveCustomers();
        saveRooms();
        saveReservations();
        saveBills();
    }

    void loadCustomers()
    {
        ifstream file("customers.txt");
        if (!file)
            return;

        string idText, name, phone, email;
        while (customerCount < MAX_CUSTOMERS &&
               getline(file, idText, '|') &&
               getline(file, name, '|') &&
               getline(file, phone, '|') &&
               getline(file, email))
        {
            int id = stoi(idText);
            customers[customerCount++] = Customer(id, name, phone, email);
            if (id >= nextCustomerID)
                nextCustomerID = id + 1;
        }
    }

    void loadRooms()
    {
        ifstream file("rooms.txt");
        if (!file)
            return;

        string numberText, type, priceText, capacityText, activeText;
        while (roomCount < MAX_ROOMS &&
               getline(file, numberText, '|') &&
               getline(file, type, '|') &&
               getline(file, priceText, '|') &&
               getline(file, capacityText, '|') &&
               getline(file, activeText))
        {
            Room room(stoi(numberText), type, stod(priceText), stoi(capacityText));
            room.setActive(stoi(activeText) != 0);
            rooms[roomCount++] = room;
        }
    }

    void loadReservations()
    {
        ifstream file("reservations.txt");
        if (!file)
            return;

        string idText, customerText, roomText, inText, outText, guestsText, status;
        while (reservationCount < MAX_RESERVATIONS &&
               getline(file, idText, '|') &&
               getline(file, customerText, '|') &&
               getline(file, roomText, '|') &&
               getline(file, inText, '|') &&
               getline(file, outText, '|') &&
               getline(file, guestsText, '|') &&
               getline(file, status))
        {
            int id = stoi(idText);
            reservations[reservationCount++] =
                Reservation(id, stoi(customerText), stoi(roomText),
                            stoi(inText), stoi(outText), stoi(guestsText), status);

            if (id >= nextReservationID)
                nextReservationID = id + 1;
        }
    }

    void loadBills()
    {
        ifstream file("bills.txt");
        if (!file)
            return;

        string idText, reservationText, roomText, extraText, paidText;
        while (billCount < MAX_BILLS &&
               getline(file, idText, '|') &&
               getline(file, reservationText, '|') &&
               getline(file, roomText, '|') &&
               getline(file, extraText, '|') &&
               getline(file, paidText))
        {
            int id = stoi(idText);
            bills[billCount++] =
                Bill(id, stoi(reservationText), stod(roomText),
                     stod(extraText), stod(paidText));

            if (id >= nextBillID)
                nextBillID = id + 1;
        }
    }

    void addDefaultRooms()
    {
        if (roomCount > 0)
            return;

        rooms[roomCount++] = Room(101, "Single", 5000, 1);
        rooms[roomCount++] = Room(102, "Single", 5000, 1);
        rooms[roomCount++] = Room(201, "Double", 8000, 2);
        rooms[roomCount++] = Room(202, "Double", 8000, 2);
        rooms[roomCount++] = Room(301, "Deluxe", 12000, 3);
        rooms[roomCount++] = Room(401, "Family", 16000, 4);
        saveRooms();
    }

    // Function overloading
    void printHeading(string heading) const
    {
        cout << "\n================ " << heading << " ================\n";
    }

    void printHeading(string heading, int width) const
    {
        cout << "\n";
        for (int i = 0; i < width; i++)
            cout << "=";
        cout << "\n" << heading << "\n";
        for (int i = 0; i < width; i++)
            cout << "=";
        cout << "\n";
    }

public:
    HotelSystem()
    {
        customerCount = 0;
        roomCount = 0;
        reservationCount = 0;
        billCount = 0;

        nextCustomerID = 1;
        nextReservationID = 1;
        nextBillID = 1;

        loadCustomers();
        loadRooms();
        loadReservations();
        loadBills();
        addDefaultRooms();
    }

    ~HotelSystem()
    {
        saveAll();
    }

    void customerMenu()
    {
        int choice;

        do
        {
            printHeading("CUSTOMER MANAGEMENT");
            cout << "1. Register Customer\n";
            cout << "2. View All Customers\n";
            cout << "3. Search Customer\n";
            cout << "4. Update Customer\n";
            cout << "0. Back to Main Menu\n";

            choice = getInteger("Enter choice: ");

            if (choice == 1)
                registerCustomer();
            else if (choice == 2)
                viewCustomers();
            else if (choice == 3)
                searchCustomer();
            else if (choice == 4)
                updateCustomer();
            else if (choice != 0)
                cout << "Invalid choice.\n";

        } while (choice != 0);
    }

    void registerCustomer()
    {
        if (customerCount >= MAX_CUSTOMERS)
        {
            cout << "Customer storage is full.\n";
            return;
        }

        printHeading("REGISTER CUSTOMER");

        string name = getText("Enter customer name: ");
        string phone = getText("Enter phone number: ");
        string email = getText("Enter email: ");

        customers[customerCount++] =
            Customer(nextCustomerID, name, phone, email);

        cout << "Customer registered successfully.\n";
        cout << "Customer ID: " << nextCustomerID << "\n";
        nextCustomerID++;

        saveCustomers();
    }

    void viewCustomers() const
    {
        printHeading("CUSTOMER LIST");
        if (customerCount == 0)
        {
            cout << "No customers found.\n";
            return;
        }

        cout << left << setw(10) << "ID"
             << setw(22) << "Name"
             << setw(18) << "Phone" << "Email\n";
        line();

        for (int i = 0; i < customerCount; i++)
            customers[i].display();
    }

    void searchCustomer() const
    {
        int id = getInteger("Enter customer ID: ");
        int index = findCustomerIndex(id);

        if (index == -1)
        {
            cout << "Customer not found.\n";
            return;
        }

        printHeading("CUSTOMER DETAILS");
        cout << "ID: " << customers[index].getID() << "\n";
        cout << "Name: " << customers[index].getName() << "\n";
        cout << "Phone: " << customers[index].getPhone() << "\n";
        cout << "Email: " << customers[index].getEmail() << "\n";
    }

    void updateCustomer()
    {
        int id = getInteger("Enter customer ID to update: ");
        int index = findCustomerIndex(id);

        if (index == -1)
        {
            cout << "Customer not found.\n";
            return;
        }

        string name = getText("Enter new name: ");
        string phone = getText("Enter new phone: ");
        string email = getText("Enter new email: ");

        customers[index] = Customer(id, name, phone, email);
        saveCustomers();

        cout << "Customer updated successfully.\n";
    }

    void roomMenu()
    {
        int choice;

        do
        {
            printHeading("ROOM MANAGEMENT");
            cout << "1. View All Rooms\n";
            cout << "2. Add Room\n";
            cout << "3. Search Room\n";
            cout << "4. Update Room\n";
            cout << "5. Set Room Maintenance Status\n";
            cout << "0. Back to Main Menu\n";

            choice = getInteger("Enter choice: ");

            if (choice == 1)
                viewRooms();
            else if (choice == 2)
                addRoom();
            else if (choice == 3)
                searchRoom();
            else if (choice == 4)
                updateRoom();
            else if (choice == 5)
                changeRoomStatus();
            else if (choice != 0)
                cout << "Invalid choice.\n";

        } while (choice != 0);
    }

    void viewRooms() const
    {
        printHeading("ROOM LIST");
        if (roomCount == 0)
        {
            cout << "No rooms available.\n";
            return;
        }

        cout << left << setw(12) << "Room No."
             << setw(18) << "Room Type"
             << setw(16) << "Price/Night"
             << setw(12) << "Capacity" << "Status\n";
        line();

        for (int i = 0; i < roomCount; i++)
            rooms[i].display();
    }

    void addRoom()
    {
        if (roomCount >= MAX_ROOMS)
        {
            cout << "Room storage is full.\n";
            return;
        }

        int number = getInteger("Enter room number: ");

        if (findRoomIndex(number) != -1)
        {
            cout << "This room number already exists.\n";
            return;
        }

        string type = getText("Enter room type (Single/Double/Deluxe/Family): ");
        double price = getAmount("Enter price per night: ");
        int capacity = getInteger("Enter maximum guest capacity: ");

        if (capacity <= 0 || price <= 0)
        {
            cout << "Capacity and price must be greater than zero.\n";
            return;
        }

        rooms[roomCount++] = Room(number, type, price, capacity);
        saveRooms();

        cout << "Room added successfully.\n";
    }

    void searchRoom() const
    {
        int number = getInteger("Enter room number: ");
        int index = findRoomIndex(number);

        if (index == -1)
        {
            cout << "Room not found.\n";
            return;
        }

        printHeading("ROOM DETAILS");
        rooms[index].display();
    }

    void updateRoom()
    {
        int number = getInteger("Enter room number to update: ");
        int index = findRoomIndex(number);

        if (index == -1)
        {
            cout << "Room not found.\n";
            return;
        }

        string type = getText("Enter new room type: ");
        double price = getAmount("Enter new price per night: ");
        int capacity = getInteger("Enter new guest capacity: ");

        if (price <= 0 || capacity <= 0)
        {
            cout << "Price and capacity must be greater than zero.\n";
            return;
        }

        rooms[index].setRoomType(type);
        rooms[index].setPrice(price);
        rooms[index].setCapacity(capacity);

        saveRooms();
        cout << "Room updated successfully.\n";
    }

    void changeRoomStatus()
    {
        int number = getInteger("Enter room number: ");
        int index = findRoomIndex(number);

        if (index == -1)
        {
            cout << "Room not found.\n";
            return;
        }

        // Do not put an occupied or currently reserved room into maintenance.
        for (int i = 0; i < reservationCount; i++)
        {
            if (reservations[i].getRoomNumber() == number &&
                (reservations[i].getStatus() == "BOOKED" ||
                 reservations[i].getStatus() == "CHECKED_IN"))
            {
                cout << "This room has an active reservation and cannot be changed.\n";
                return;
            }
        }

        cout << "1. Active\n2. Maintenance\n";
        int choice = getInteger("Select status: ");

        if (choice == 1)
            rooms[index].setActive(true);
        else if (choice == 2)
            rooms[index].setActive(false);
        else
        {
            cout << "Invalid status choice.\n";
            return;
        }

        saveRooms();
        cout << "Room status updated.\n";
    }

    void reservationMenu()
    {
        int choice;

        do
        {
            printHeading("RESERVATION MANAGEMENT");
            cout << "1. Book a Room\n";
            cout << "2. View All Reservations\n";
            cout << "3. Search Reservation\n";
            cout << "4. Cancel Reservation\n";
            cout << "0. Back to Main Menu\n";

            choice = getInteger("Enter choice: ");

            if (choice == 1)
                bookRoom();
            else if (choice == 2)
                viewReservations();
            else if (choice == 3)
                searchReservation();
            else if (choice == 4)
                cancelReservation();
            else if (choice != 0)
                cout << "Invalid choice.\n";

        } while (choice != 0);
    }

    void bookRoom()
    {
        if (reservationCount >= MAX_RESERVATIONS)
        {
            cout << "Reservation storage is full.\n";
            return;
        }

        printHeading("BOOK A ROOM");

        int customerID = getInteger("Enter registered customer ID: ");
        if (findCustomerIndex(customerID) == -1)
        {
            cout << "Customer does not exist. Register the customer first.\n";
            return;
        }

        viewRooms();

        int roomNumber = getInteger("Enter room number to book: ");
        int roomIndex = findRoomIndex(roomNumber);

        if (roomIndex == -1)
        {
            cout << "Room not found.\n";
            return;
        }

        if (!rooms[roomIndex].isActive())
        {
            cout << "This room is under maintenance.\n";
            return;
        }

        int checkIn = getInteger("Enter check-in date (YYYYMMDD): ");
        int checkOut = getInteger("Enter check-out date (YYYYMMDD): ");

        if (!isValidDate(checkIn) || !isValidDate(checkOut) ||
            dateToDays(checkOut) <= dateToDays(checkIn))
        {
            cout << "Invalid dates. Use valid YYYYMMDD dates, and check-out must be after check-in.\n";
            return;
        }

        int guests = getInteger("Enter number of guests: ");

        if (guests <= 0 || guests > rooms[roomIndex].getCapacity())
        {
            cout << "Guest count exceeds room capacity or is invalid.\n";
            return;
        }

        if (!roomAvailable(roomNumber, checkIn, checkOut))
        {
            cout << "Room is not available for these dates.\n";
            return;
        }

        reservations[reservationCount++] =
            Reservation(nextReservationID, customerID, roomNumber,
                        checkIn, checkOut, guests, "BOOKED");

        cout << "Room reserved successfully.\n";
        cout << "Reservation ID: " << nextReservationID << "\n";
        nextReservationID++;

        saveReservations();
    }

    void viewReservations() const
    {
        printHeading("ALL RESERVATIONS");

        if (reservationCount == 0)
        {
            cout << "No reservations found.\n";
            return;
        }

        cout << left << setw(10) << "Res. ID"
             << setw(12) << "Cust. ID"
             << setw(10) << "Room"
             << setw(14) << "Check-in"
             << setw(14) << "Check-out"
             << setw(10) << "Guests" << "Status\n";
        line();

        for (int i = 0; i < reservationCount; i++)
            reservations[i].display();
    }

    void searchReservation() const
    {
        int id = getInteger("Enter reservation ID: ");
        int index = findReservationIndex(id);

        if (index == -1)
        {
            cout << "Reservation not found.\n";
            return;
        }

        printHeading("RESERVATION DETAILS");
        reservations[index].display();

        int customerIndex = findCustomerIndex(reservations[index].getCustomerID());
        if (customerIndex != -1)
            cout << "Customer Name: " << customers[customerIndex].getName() << "\n";
    }

    void cancelReservation()
    {
        int id = getInteger("Enter reservation ID to cancel: ");
        int index = findReservationIndex(id);

        if (index == -1)
        {
            cout << "Reservation not found.\n";
            return;
        }

        if (reservations[index].getStatus() != "BOOKED")
        {
            cout << "Only booked reservations can be cancelled.\n";
            return;
        }

        reservations[index].setStatus("CANCELLED");
        saveReservations();

        cout << "Reservation cancelled successfully.\n";
    }

    void checkIn()
    {
        printHeading("CUSTOMER CHECK-IN");

        int id = getInteger("Enter reservation ID: ");
        int index = findReservationIndex(id);

        if (index == -1)
        {
            cout << "Reservation not found.\n";
            return;
        }

        if (reservations[index].getStatus() != "BOOKED")
        {
            cout << "Only booked reservations can be checked in.\n";
            return;
        }

        reservations[index].setStatus("CHECKED_IN");
        saveReservations();

        cout << "Customer checked in successfully.\n";
        cout << "Room Number: " << reservations[index].getRoomNumber() << "\n";
    }

    void checkOut()
    {
        printHeading("CUSTOMER CHECK-OUT");

        int id = getInteger("Enter reservation ID: ");
        int index = findReservationIndex(id);

        if (index == -1)
        {
            cout << "Reservation not found.\n";
            return;
        }

        if (reservations[index].getStatus() != "CHECKED_IN")
        {
            cout << "This reservation is not currently checked in.\n";
            return;
        }

        if (findBillIndexByReservation(id) == -1)
        {
            int roomIndex = findRoomIndex(reservations[index].getRoomNumber());
            if (roomIndex == -1)
            {
                cout << "Room record is missing. Cannot generate bill.\n";
                return;
            }

            int nights = nightsBetween(reservations[index].getCheckInDate(),
                                       reservations[index].getCheckOutDate());

            double roomCharges = nights * rooms[roomIndex].getPrice();

            if (billCount >= MAX_BILLS)
            {
                cout << "Bill storage is full.\n";
                return;
            }

            bills[billCount++] =
                Bill(nextBillID, id, roomCharges, 0, 0);

            cout << "Bill generated. Bill ID: " << nextBillID << "\n";
            nextBillID++;
            saveBills();
        }

        int billIndex = findBillIndexByReservation(id);
        cout << "Outstanding balance: Rs. "
             << fixed << setprecision(2)
             << bills[billIndex].getBalance() << "\n";

        if (bills[billIndex].getBalance() > 0.001)
        {
            cout << "Please clear the bill before check-out.\n";
            cout << "Use Billing Management to receive payment.\n";
            return;
        }

        reservations[index].setStatus("CHECKED_OUT");
        saveReservations();

        cout << "Customer checked out successfully.\n";
        cout << "Room is now available for new reservations.\n";
    }

    void billingMenu()
    {
        int choice;

        do
        {
            printHeading("BILLING MANAGEMENT");
            cout << "1. Generate Bill\n";
            cout << "2. View All Bills\n";
            cout << "3. Search Bill\n";
            cout << "4. Receive Payment\n";
            cout << "5. Add Extra Charges\n";
            cout << "0. Back to Main Menu\n";

            choice = getInteger("Enter choice: ");

            if (choice == 1)
                generateBill();
            else if (choice == 2)
                viewBills();
            else if (choice == 3)
                searchBill();
            else if (choice == 4)
                receivePayment();
            else if (choice == 5)
                addExtraCharges();
            else if (choice != 0)
                cout << "Invalid choice.\n";

        } while (choice != 0);
    }

    void generateBill()
    {
        int reservationID = getInteger("Enter reservation ID: ");
        int reservationIndex = findReservationIndex(reservationID);

        if (reservationIndex == -1)
        {
            cout << "Reservation not found.\n";
            return;
        }

        if (reservations[reservationIndex].getStatus() == "CANCELLED")
        {
            cout << "Cannot generate a bill for a cancelled reservation.\n";
            return;
        }

        if (findBillIndexByReservation(reservationID) != -1)
        {
            cout << "A bill already exists for this reservation.\n";
            searchBillByReservation(reservationID);
            return;
        }

        int roomIndex = findRoomIndex(reservations[reservationIndex].getRoomNumber());
        if (roomIndex == -1)
        {
            cout << "Room record not found.\n";
            return;
        }

        if (billCount >= MAX_BILLS)
        {
            cout << "Bill storage is full.\n";
            return;
        }

        int nights = nightsBetween(reservations[reservationIndex].getCheckInDate(),
                                   reservations[reservationIndex].getCheckOutDate());

        double roomCharges = nights * rooms[roomIndex].getPrice();

        bills[billCount++] =
            Bill(nextBillID, reservationID, roomCharges, 0, 0);

        cout << "Bill generated successfully.\n";
        cout << "Bill ID: " << nextBillID << "\n";
        cout << "Room Charges: Rs. " << fixed << setprecision(2)
             << roomCharges << "\n";

        nextBillID++;
        saveBills();
    }

    void viewBills() const
    {
        printHeading("ALL BILLS");

        if (billCount == 0)
        {
            cout << "No bills found.\n";
            return;
        }

        cout << left << setw(10) << "Bill ID"
             << setw(14) << "Res. ID"
             << setw(15) << "Room Charges"
             << setw(15) << "Extra"
             << setw(15) << "Total"
             << setw(15) << "Paid" << "Balance\n";
        line();

        for (int i = 0; i < billCount; i++)
            bills[i].display();
    }

    void searchBillByReservation(int reservationID) const
    {
        int index = findBillIndexByReservation(reservationID);

        if (index == -1)
        {
            cout << "Bill not found.\n";
            return;
        }

        cout << "Bill ID: " << bills[index].getID() << "\n";
        cout << "Reservation ID: " << bills[index].getReservationID() << "\n";
        cout << "Total: Rs. " << bills[index].getTotal() << "\n";
        cout << "Paid: Rs. " << bills[index].getPaid() << "\n";
        cout << "Balance: Rs. " << bills[index].getBalance() << "\n";
    }

    void searchBill() const
    {
        int id = getInteger("Enter bill ID: ");

        for (int i = 0; i < billCount; i++)
        {
            if (bills[i].getID() == id)
            {
                printHeading("BILL DETAILS");
                cout << "Bill ID: " << bills[i].getID() << "\n";
                cout << "Reservation ID: " << bills[i].getReservationID() << "\n";
                cout << "Total: Rs. " << fixed << setprecision(2)
                     << bills[i].getTotal() << "\n";
                cout << "Paid: Rs. " << bills[i].getPaid() << "\n";
                cout << "Balance: Rs. " << bills[i].getBalance() << "\n";
                return;
            }
        }

        cout << "Bill not found.\n";
    }

    void receivePayment()
    {
        int id = getInteger("Enter reservation ID: ");
        int index = findBillIndexByReservation(id);

        if (index == -1)
        {
            cout << "Bill not found. Generate the bill first.\n";
            return;
        }

        double balance = bills[index].getBalance();

        if (balance <= 0.001)
        {
            cout << "This bill is already fully paid.\n";
            return;
        }

        cout << "Current balance: Rs. " << fixed << setprecision(2)
             << balance << "\n";

        double amount = getAmount("Enter payment amount: ");

        if (amount <= 0 || amount > balance)
        {
            cout << "Payment must be greater than zero and not exceed the balance.\n";
            return;
        }

        bills[index].addPayment(amount);
        saveBills();

        cout << "Payment received successfully.\n";
        cout << "Remaining balance: Rs. "
             << bills[index].getBalance() << "\n";
    }

    void addExtraCharges()
    {
        int id = getInteger("Enter reservation ID: ");
        int index = findBillIndexByReservation(id);

        if (index == -1)
        {
            cout << "Bill not found. Generate the bill first.\n";
            return;
        }

        double amount = getAmount("Enter extra charges: ");

        if (amount <= 0)
        {
            cout << "Extra charges must be greater than zero.\n";
            return;
        }

        bills[index].addExtraCharges(amount);
        saveBills();

        cout << "Extra charges added successfully.\n";
        cout << "New total: Rs. " << bills[index].getTotal() << "\n";
    }

    void dashboard() const
    {
        printHeading("HOTEL DASHBOARD", 60);

        int activeRooms = 0;
        int maintenanceRooms = 0;
        int booked = 0;
        int checkedIn = 0;
        int checkedOut = 0;
        int cancelled = 0;

        double totalRevenue = 0;
        double outstanding = 0;

        for (int i = 0; i < roomCount; i++)
        {
            if (rooms[i].isActive())
                activeRooms++;
            else
                maintenanceRooms++;
        }

        for (int i = 0; i < reservationCount; i++)
        {
            string status = reservations[i].getStatus();

            if (status == "BOOKED")
                booked++;
            else if (status == "CHECKED_IN")
                checkedIn++;
            else if (status == "CHECKED_OUT")
                checkedOut++;
            else if (status == "CANCELLED")
                cancelled++;
        }

        for (int i = 0; i < billCount; i++)
        {
            totalRevenue += bills[i].getPaid();
            outstanding += bills[i].getBalance();
        }

        cout << "Total Customers       : " << customerCount << "\n";
        cout << "Total Rooms           : " << roomCount << "\n";
        cout << "Active Rooms          : " << activeRooms << "\n";
        cout << "Rooms in Maintenance  : " << maintenanceRooms << "\n";
        cout << "Total Reservations    : " << reservationCount << "\n";
        cout << "Booked Reservations   : " << booked << "\n";
        cout << "Currently Checked-In  : " << checkedIn << "\n";
        cout << "Completed Check-Outs  : " << checkedOut << "\n";
        cout << "Cancelled Reservations: " << cancelled << "\n";
        line();
        cout << "Payments Received     : Rs. " << fixed << setprecision(2)
             << totalRevenue << "\n";
        cout << "Outstanding Balance   : Rs. " << outstanding << "\n";
    }

    void run()
    {
        int choice;

        do
        {
            printHeading("HOTEL RESERVATION MANAGEMENT SYSTEM", 60);
            cout << "1. Customer Management\n";
            cout << "2. Room Management\n";
            cout << "3. Reservation Management\n";
            cout << "4. Customer Check-In\n";
            cout << "5. Customer Check-Out\n";
            cout << "6. Billing Management\n";
            cout << "7. Dashboard\n";
            cout << "8. View All Reservations\n";
            cout << "9. View All Bills\n";
            cout << "0. Exit\n";
            line();

            choice = getInteger("Enter your choice: ");

            switch (choice)
            {
            case 1:
                customerMenu();
                break;

            case 2:
                roomMenu();
                break;

            case 3:
                reservationMenu();
                break;

            case 4:
                checkIn();
                break;

            case 5:
                checkOut();
                break;

            case 6:
                billingMenu();
                break;

            case 7:
                dashboard();
                break;

            case 8:
                viewReservations();
                break;

            case 9:
                viewBills();
                break;

            case 0:
                saveAll();
                cout << "All data saved successfully.\n";
                cout << "Thank you for using Hotel Reservation System.\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
            }

        } while (choice != 0);
    }
};

int main()
{
    HotelSystem hotel;
    hotel.run();

    return 0;
}
