#include <iostream>
using namespace std;

const int MAX_CARS = 20;
const int MAX_CUSTOMERS = 20;
const int MAX_RENTALS = 50;

// Preloaded Cars
int carID[MAX_CARS] = { 101, 102, 103, 104, 105 };

char carName[MAX_CARS][30] = {
    "Toyota Corolla",
    "Honda Civic",
    "Suzuki Alto",
    "KIA Sportage",
    "MG HS"
};

char carType[MAX_CARS][20] = {
    "Economy",
    "Premium",
    "Budget",
    "SUV",
    "Luxury"
};

int rentPerDay[MAX_CARS] = { 6000, 8500, 4000, 12000, 15000 };
bool available[MAX_CARS] = { true, true, true, true, true };
int carRentCount[MAX_CARS] = { 0, 0, 0, 0, 0 };

// Preloaded Customers
int customerID[MAX_CUSTOMERS] = { 201, 202, 203 };

char customerName[MAX_CUSTOMERS][30] = {
    "Ali Khan",
    "Sara Ahmed",
    "Hamza Malik"
};

char customerPhone[MAX_CUSTOMERS][20] = {
    "03001234567",
    "03111234567",
    "03221234567"
};

// Rental 2D Array
int rentals[MAX_RENTALS][6] = { 0 };
// 0 = Rental ID
// 1 = Customer ID
// 2 = Car ID
// 3 = Days
// 4 = Total Bill
// 5 = Return Status

int carCount = 5;
int customerCount = 3;
int rentalCount = 0;
int totalRevenue = 0;

void calculateBill(int rent, int days, int* total)
{
    int bill = rent * days;
    int discount = 0;
    int tax;

    if (days >= 7)
    {
        discount = bill * 10 / 100;
    }

    bill = bill - discount;
    tax = bill * 5 / 100;

    *total = bill + tax;
}

void updateAvailability(bool* status, bool value)
{
    *status = value;
}

int findCar(int id)
{
    for (int i = 0; i < carCount; i++)
    {
        if (carID[i] == id)
            return i;
    }

    return -1;
}

int findCustomer(int id)
{
    for (int i = 0; i < customerCount; i++)
    {
        if (customerID[i] == id)
            return i;
    }

    return -1;
}

void addCar()
{
    if (carCount >= MAX_CARS)
    {
        cout << "Car limit reached.\n";
        return;
    }

    int id;
    cout << "\nEnter Car ID: ";
    cin >> id;

    if (findCar(id) != -1)
    {
        cout << "Car ID already exists.\n";
        return;
    }

    carID[carCount] = id;

    cin.ignore();

    cout << "Enter Car Name: ";
    cin.getline(carName[carCount], 30);

    cout << "Enter Car Type: ";
    cin.getline(carType[carCount], 20);

    cout << "Enter Rent Per Day: ";
    cin >> rentPerDay[carCount];

    if (rentPerDay[carCount] <= 0)
    {
        cout << "Invalid rent amount.\n";
        return;
    }

    available[carCount] = true;
    carRentCount[carCount] = 0;

    carCount++;

    cout << "Car added successfully.\n";
}

void viewCars()
{
    if (carCount == 0)
    {
        cout << "No cars available.\n";
        return;
    }

    cout << "\n================ DRIVE X CARS ================\n";
    cout << "ID\tName\t\t\tType\t\tRent\tStatus\n";

    for (int i = 0; i < carCount; i++)
    {
        cout << carID[i] << "\t"
            << carName[i] << "\t\t"
            << carType[i] << "\t\t"
            << rentPerDay[i] << "\t";

        if (available[i])
            cout << "Available\n";
        else
            cout << "Rented\n";
    }
}

void updateCarRent()
{
    int id;
    cout << "\nEnter Car ID to update rent: ";
    cin >> id;

    int index = findCar(id);

    if (index == -1)
    {
        cout << "Car not found.\n";
        return;
    }

    int newRent;
    cout << "Enter new rent per day: ";
    cin >> newRent;

    if (newRent <= 0)
    {
        cout << "Invalid rent amount.\n";
        return;
    }

    rentPerDay[index] = newRent;

    cout << "Car rent updated successfully.\n";
}

void deleteCar()
{
    int id;
    cout << "\nEnter Car ID to delete: ";
    cin >> id;

    int index = findCar(id);

    if (index == -1)
    {
        cout << "Car not found.\n";
        return;
    }

    if (!available[index])
    {
        cout << "Cannot delete a rented car.\n";
        return;
    }

    for (int i = index; i < carCount - 1; i++)
    {
        carID[i] = carID[i + 1];
        rentPerDay[i] = rentPerDay[i + 1];
        available[i] = available[i + 1];
        carRentCount[i] = carRentCount[i + 1];

        for (int j = 0; j < 30; j++)
        {
            carName[i][j] = carName[i + 1][j];
        }

        for (int j = 0; j < 20; j++)
        {
            carType[i][j] = carType[i + 1][j];
        }
    }

    carCount--;

    cout << "Car deleted successfully.\n";
}

void addCustomer()
{
    if (customerCount >= MAX_CUSTOMERS)
    {
        cout << "Customer limit reached.\n";
        return;
    }

    int id;
    cout << "\nEnter Customer ID: ";
    cin >> id;

    if (findCustomer(id) != -1)
    {
        cout << "Customer ID already exists.\n";
        return;
    }

    customerID[customerCount] = id;

    cin.ignore();

    cout << "Enter Customer Name: ";
    cin.getline(customerName[customerCount], 30);

    cout << "Enter Phone Number: ";
    cin.getline(customerPhone[customerCount], 20);

    customerCount++;

    cout << "Customer added successfully.\n";
}

void viewCustomers()
{
    if (customerCount == 0)
    {
        cout << "No customers found.\n";
        return;
    }

    cout << "\n============= DRIVE X CUSTOMERS =============\n";
    cout << "ID\tName\t\t\tPhone\n";

    for (int i = 0; i < customerCount; i++)
    {
        cout << customerID[i] << "\t"
            << customerName[i] << "\t\t"
            << customerPhone[i] << endl;
    }
}

void rentCar()
{
    if (rentalCount >= MAX_RENTALS)
    {
        cout << "Rental limit reached.\n";
        return;
    }

    int cID, carid, days, total;

    cout << "\nEnter Customer ID: ";
    cin >> cID;

    int customerIndex = findCustomer(cID);

    if (customerIndex == -1)
    {
        cout << "Customer not found. Please add customer first.\n";
        return;
    }

    cout << "Enter Car ID: ";
    cin >> carid;

    int carIndex = findCar(carid);

    if (carIndex == -1)
    {
        cout << "Car not found.\n";
        return;
    }

    if (!available[carIndex])
    {
        cout << "Car is already rented.\n";
        return;
    }

    cout << "Enter number of rental days: ";
    cin >> days;

    if (days <= 0)
    {
        cout << "Invalid number of days.\n";
        return;
    }

    calculateBill(rentPerDay[carIndex], days, &total);

    rentals[rentalCount][0] = rentalCount + 1;
    rentals[rentalCount][1] = cID;
    rentals[rentalCount][2] = carid;
    rentals[rentalCount][3] = days;
    rentals[rentalCount][4] = total;
    rentals[rentalCount][5] = 0;

    updateAvailability(&available[carIndex], false);

    carRentCount[carIndex]++;
    totalRevenue += total;
    rentalCount++;

    cout << "\n========== DRIVE X RECEIPT ==========\n";
    cout << "Customer ID: " << cID << endl;
    cout << "Customer Name: " << customerName[customerIndex] << endl;
    cout << "Car: " << carName[carIndex] << endl;
    cout << "Car Type: " << carType[carIndex] << endl;
    cout << "Rent Per Day: Rs. " << rentPerDay[carIndex] << endl;
    cout << "Days: " << days << endl;

    if (days >= 7)
        cout << "Discount Applied: 10%\n";
    else
        cout << "Discount Applied: 0%\n";

    cout << "Tax Applied: 5%\n";
    cout << "Total Bill: Rs. " << total << endl;
    cout << "=====================================\n";
}

void returnCar()
{
    int rentalID;
    cout << "\nEnter Rental ID to return car: ";
    cin >> rentalID;

    int rentalIndex = -1;

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i][0] == rentalID)
        {
            rentalIndex = i;
            break;
        }
    }

    if (rentalIndex == -1)
    {
        cout << "Rental record not found.\n";
        return;
    }

    if (rentals[rentalIndex][5] == 1)
    {
        cout << "This car has already been returned.\n";
        return;
    }

    int carid = rentals[rentalIndex][2];
    int carIndex = findCar(carid);

    int lateDays;
    cout << "Enter late return days: ";
    cin >> lateDays;

    if (lateDays < 0)
    {
        cout << "Invalid late days.\n";
        return;
    }

    int fine = 0;

    if (lateDays > 0)
    {
        fine = lateDays * 500;
        totalRevenue += fine;
    }

    rentals[rentalIndex][5] = 1;
    updateAvailability(&available[carIndex], true);

    cout << "\nCar returned successfully.\n";
    cout << "Late Fine: Rs. " << fine << endl;
}

void viewRentalHistory()
{
    if (rentalCount == 0)
    {
        cout << "No rental history found.\n";
        return;
    }

    cout << "\n================ RENTAL HISTORY ================\n";
    cout << "RentalID\tCustomerID\tCarID\tDays\tBill\tStatus\n";

    for (int i = 0; i < rentalCount; i++)
    {
        cout << rentals[i][0] << "\t\t"
            << rentals[i][1] << "\t\t"
            << rentals[i][2] << "\t"
            << rentals[i][3] << "\t"
            << rentals[i][4] << "\t";

        if (rentals[i][5] == 1)
            cout << "Returned\n";
        else
            cout << "Active\n";
    }
}

void reports()
{
    cout << "\n============== DRIVE X REPORTS ==============\n";
    cout << "Total Cars: " << carCount << endl;
    cout << "Total Customers: " << customerCount << endl;
    cout << "Total Rentals: " << rentalCount << endl;
    cout << "Total Revenue: Rs. " << totalRevenue << endl;

    cout << "\nAvailable Cars:\n";

    bool foundAvailable = false;

    for (int i = 0; i < carCount; i++)
    {
        if (available[i])
        {
            cout << carID[i] << " - " << carName[i] << endl;
            foundAvailable = true;
        }
    }

    if (!foundAvailable)
    {
        cout << "No cars currently available.\n";
    }

    int mostRentedIndex = -1;
    int highest = 0;

    for (int i = 0; i < carCount; i++)
    {
        if (carRentCount[i] > highest)
        {
            highest = carRentCount[i];
            mostRentedIndex = i;
        }
    }

    if (mostRentedIndex != -1)
    {
        cout << "\nMost Rented Car: " << carName[mostRentedIndex] << endl;
        cout << "Times Rented: " << highest << endl;
    }
    else
    {
        cout << "\nNo car has been rented yet.\n";
    }
}

void carMenu()
{
    int choice;

    do
    {
        cout << "\n========== CAR MANAGEMENT ==========\n";
        cout << "1. Add Car\n";
        cout << "2. View Cars\n";
        cout << "3. Update Car Rent\n";
        cout << "4. Delete Car\n";
        cout << "5. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addCar();
            break;
        case 2:
            viewCars();
            break;
        case 3:
            updateCarRent();
            break;
        case 4:
            deleteCar();
            break;
        case 5:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

void customerMenu()
{
    int choice;

    do
    {
        cout << "\n========== CUSTOMER MANAGEMENT ==========\n";
        cout << "1. Add Customer\n";
        cout << "2. View Customers\n";
        cout << "3. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addCustomer();
            break;
        case 2:
            viewCustomers();
            break;
        case 3:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 3);
}

void rentalMenu()
{
    int choice;

    do
    {
        cout << "\n========== RENTAL SYSTEM ==========\n";
        cout << "1. Rent Car\n";
        cout << "2. Return Car\n";
        cout << "3. View Rental History\n";
        cout << "4. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            rentCar();
            break;
        case 2:
            returnCar();
            break;
        case 3:
            viewRentalHistory();
            break;
        case 4:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 4);
}

int main()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "      DRIVE X CAR RENTAL SYSTEM      \n";
        cout << "====================================\n";
        cout << "1. Car Management\n";
        cout << "2. Customer Management\n";
        cout << "3. Rental System\n";
        cout << "4. Reports\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            carMenu();
            break;
        case 2:
            customerMenu();
            break;
        case 3:
            rentalMenu();
            break;
        case 4:
            reports();
            break;
        case 5:
            cout << "Thank you for using DriveX.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
