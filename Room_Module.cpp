#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cctype>

using namespace std;

const int MAXROOMS = 200;

struct Room
{
    string roomID;
    string roomType;
    double roomPrice;
    string roomDescription;
    string roomStatus;
};

// Formatting

void printLine(char symbol = '=', int length = 80)
{
    for (int i = 0; i < length; i++)
    {
        cout << symbol;
    }
    cout << endl;
}

void printTitle(string title)
{
    cout << endl;
    printLine('=');
    cout << setw(50) << right << title << endl;
    printLine('=');
}

void printRoomHeader()
{
    printLine('-');

    cout << left
         << setw(12) << "Room ID"
         << setw(18) << "Room Type"
         << setw(15) << "Price(RM)"
         << setw(20) << "Status"
         << setw(25) << "Description"
         << endl;

    printLine('-');
}

void printRoomRow(const Room& room)
{
    cout << left
         << setw(12) << room.roomID
         << setw(18) << room.roomType
         << setw(15) << fixed << setprecision(2) << room.roomPrice
         << setw(20) << room.roomStatus
         << setw(25) << room.roomDescription
         << endl;
}

//Data validations

bool isValidMenuChoice(int choice, int min, int max)
{
    return choice >= min && choice <= max;
}

bool isValidPrice(double price)
{
    return price > 0;
}

bool isValidString(string text)
{
    return !text.empty();
}

bool isValidRoomStatusName(string status)
{
    return status == "Available" ||
           status == "Unavailable" ||
           status == "Occupied" ||
           status == "Under Maintenance";
}

bool isValidRoomIDFormat(string roomID)
{
    if (roomID.length() != 4)
    {
        return false;
    }

    if (roomID[0] != 'R')
    {
        return false;
    }

    for (int i = 1; i < 4; i++)
    {
        if (!isdigit(roomID[i]))
        {
            return false;
        }
    }

    int number = stoi(roomID.substr(1));

    return number >= 1;
}

//Input validations

bool isInputFail()
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        return true;
    }

    cin.ignore(1000, '\n');
    return false;
}

int getValidatedInt(string prompt, int min, int max)
{
    int value;
    bool isValid = false;

    do
    {
        cout << prompt;
        cin >> value;

        if (isInputFail())
        {
            cout << "Invalid input. Please enter a number.\n";
        }
        else if (!isValidMenuChoice(value, min, max))
        {
            cout << "Invalid choice. Please enter a number between "
                 << min << " and " << max << ".\n";
        }
        else
        {
            isValid = true;
        }

    } while (!isValid);

    return value;
}

double getValidatedPrice(string prompt)
{
    double price;
    bool isValid = false;

    do
    {
        cout << prompt;
        cin >> price;

        if (isInputFail())
        {
            cout << "Invalid input. Please enter a valid number.\n";
        }
        else if (!isValidPrice(price))
        {
            cout << "Price must be greater than 0.\n";
        }
        else
        {
            isValid = true;
        }

    } while (!isValid);

    return price;
}

string getValidatedString(string prompt)
{
    string text;
    bool isValid = false;

    do
    {
        cout << prompt;
        getline(cin, text);

        if (!isValidString(text))
        {
            cout << "Input cannot be empty.\n";
        }
        else
        {
            isValid = true;
        }

    } while (!isValid);

    return text;
}

//Room ID

int getRoomIDNumber(string roomID)
{
    if (!isValidRoomIDFormat(roomID))
    {
        return 0;
    }

    return stoi(roomID.substr(1));
}

string formatRoomID(int number)
{
    if (number < 10)
    {
        return "R00" + to_string(number);
    }
    else if (number < 100)
    {
        return "R0" + to_string(number);
    }
    else
    {
        return "R" + to_string(number);
    }
}

string generateRoomID(const vector<Room>& rooms)
{
    int largestID = 0;

    for (const Room& room : rooms)
    {
        int currentID = getRoomIDNumber(room.roomID);

        if (currentID > largestID)
        {
            largestID = currentID;
        }
    }

    return formatRoomID(largestID + 1);
}

//Search Helper

int searchRoomIndexByID(const vector<Room>& rooms, string roomID)
{
    for (int i = 0; i < rooms.size(); i++)
    {
        if (rooms[i].roomID == roomID)
        {
            return i;
        }
    }

    return -1;
}

//Asssign Default Room Details

void assignDefaultRoomDetails(Room& room, int choice)
{
    switch (choice)
    {
    case 1:
        room.roomType = "Standard";
        room.roomPrice = 120.00;
        room.roomDescription = "Basic room";
        break;

    case 2:
        room.roomType = "Deluxe";
        room.roomPrice = 220.00;
        room.roomDescription = "Larger room";
        break;

    case 3:
        room.roomType = "Suite";
        room.roomPrice = 450.00;
        room.roomDescription = "Premium room";
        break;
    }
}

//Create Room

void createRoom(vector<Room>& rooms)
{
    if (rooms.size() >= MAXROOMS)
    {
        cout << "Maximum number of rooms reached.\n";
        return;
    }

    Room newRoom;

    printTitle("CREATE ROOM");

    cout << "1. Standard Room\n";
    cout << "2. Deluxe Room\n";
    cout << "3. Suite Room\n";
    cout << "4. Other Room Type\n";
    cout << "0. Cancel\n";

    int choice = getValidatedInt("Choice: ", 0, 4);

    if (choice == 0)
    {
        cout << "Room creation cancelled.\n";
        return;
    }

    newRoom.roomID = generateRoomID(rooms);
    newRoom.roomStatus = "Available";

    if (choice >= 1 && choice <= 3)
    {
        assignDefaultRoomDetails(newRoom, choice);
    }
    else
    {
        newRoom.roomType = getValidatedString("Enter room type: ");
        newRoom.roomDescription = getValidatedString("Enter room description: ");
        newRoom.roomPrice = getValidatedPrice("Enter room price: RM ");
    }

    rooms.push_back(newRoom);

    cout << "\nRoom created successfully.\n";
    cout << "Generated Room ID: " << newRoom.roomID << endl;
}

// List Room

void listAllRooms(const vector<Room>& rooms)
{
    printTitle("ALL ROOM LIST");

    if (rooms.empty())
    {
        cout << "No room records found.\n";
        return;
    }

    printRoomHeader();

    for (const Room& room : rooms)
    {
        printRoomRow(room);
    }

    printLine('-');
    cout << "Total rooms: " << rooms.size() << endl;
}

//list all available rooms
void listAvailableRooms(const vector<Room>& rooms)
{
    bool found = false;

    printTitle("AVAILABLE ROOM LIST");

    if (rooms.empty())
    {
        cout << "No room records found.\n";
        return;
    }

    printRoomHeader();

    for (const Room& room : rooms)
    {
        if (room.roomStatus == "Available")
        {
            printRoomRow(room);
            found = true;
        }
    }

    printLine('-');

    if (!found)
    {
        cout << "No available rooms found.\n";
    }
}


//list Room by Types, used in customer booking ui
void listRoomsByType(const vector<Room>& rooms, string roomType)
{
    bool found = false;

    printTitle("ROOM LIST BY TYPE");

    if (rooms.empty())
    {
        cout << "No room records found.\n";
        return;
    }

    printRoomHeader();

    for (const Room& room : rooms)
    {
        if (room.roomType == roomType)
        {
            printRoomRow(room);
            found = true;
        }
    }

    printLine('-');

    if (!found)
    {
        cout << "No room found with this room type.\n";
    }
}
//list all available rooms by type, used in customer booking ui
void listAvailableRoomsByType(const vector<Room>& rooms, string roomType)
{
    bool found = false;

    printTitle("AVAILABLE ROOM LIST BY TYPE");

    if (rooms.empty())
    {
        cout << "No room records found.\n";
        return;
    }

    printRoomHeader();

    for (const Room& room : rooms)
    {
        if (room.roomType == roomType && room.roomStatus == "Available")
        {
            printRoomRow(room);
            found = true;
        }
    }

    printLine('-');

    if (!found)
    {
        cout << "No available room found with this room type.\n";
    }
}



//Search Room

void searchRoomByID(const vector<Room>& rooms)
{
    printTitle("SEARCH ROOM BY ID");

    string roomID = getValidatedString("Enter Room ID: ");

    int index = searchRoomIndexByID(rooms, roomID);

    if (index == -1)
    {
        cout << "Invalid Room ID. Room not found.\n";
        return;
    }

    printRoomHeader();
    printRoomRow(rooms[index]);
    printLine('-');
}

void searchRoomByType(const vector<Room>& rooms)
{
    printTitle("SEARCH ROOM BY TYPE");

    string roomType = getValidatedString("Enter room type: ");
    bool found = false;

    printRoomHeader();

    for (const Room& room : rooms)
    {
        if (room.roomType == roomType)
        {
            printRoomRow(room);
            found = true;
        }
    }

    printLine('-');

    if (!found)
    {
        cout << "No room found with this room type.\n";
    }
}

void searchRoomByStatus(const vector<Room>& rooms)
{
    printTitle("SEARCH ROOM BY STATUS");

    cout << "1. Available\n";
    cout << "2. Unavailable\n";
    cout << "3. Occupied\n";
    cout << "4. Under Maintenance\n";
    cout << "0. Cancel\n";

    int choice = getValidatedInt("Choice: ", 0, 4);

    if (choice == 0)
    {
        cout << "Search cancelled.\n";
        return;
    }

    string status;

    switch (choice)
    {
    case 1:
        status = "Available";
        break;

    case 2:
        status = "Unavailable";
        break;

    case 3:
        status = "Occupied";
        break;

    case 4:
        status = "Under Maintenance";
        break;
    }

    bool found = false;

    printRoomHeader();

    for (const Room& room : rooms)
    {
        if (room.roomStatus == status)
        {
            printRoomRow(room);
            found = true;
        }
    }

    printLine('-');

    if (!found)
    {
        cout << "No room found with this status.\n";
    }
}

void searchRoomByTypeAndStatus(const vector<Room>& rooms)
{
    printTitle("SEARCH ROOM BY TYPE AND STATUS");

    string roomType = getValidatedString("Enter room type: ");

    cout << "1. Available\n";
    cout << "2. Unavailable\n";
    cout << "3. Occupied\n";
    cout << "4. Under Maintenance\n";
    cout << "0. Cancel\n";

    int choice = getValidatedInt("Choice: ", 0, 4);

    if (choice == 0)
    {
        cout << "Search cancelled.\n";
        return;
    }

    string status;

    switch (choice)
    {
    case 1:
        status = "Available";
        break;

    case 2:
        status = "Unavailable";
        break;

    case 3:
        status = "Occupied";
        break;

    case 4:
        status = "Under Maintenance";
        break;
    }

    bool found = false;

    printRoomHeader();

    for (const Room& room : rooms)
    {
        if (room.roomType == roomType && room.roomStatus == status)
        {
            printRoomRow(room);
            found = true;
        }
    }

    printLine('-');

    if (!found)
    {
        cout << "No room found with this room type and status.\n";
    }
}

void searchRoomMenu(const vector<Room>& rooms)
{
    int choice;

    do
    {
        printTitle("SEARCH ROOM MENU");

        cout << "1. Search by Room ID\n";
        cout << "2. Search by Room Type\n";
        cout << "3. Search by Room Status\n";
        cout << "4. Search by Room Type and Status\n";
        cout << "0. Return\n";

        choice = getValidatedInt("Choice: ", 0, 4);

        switch (choice)
        {
        case 1:
            searchRoomByID(rooms);
            break;

        case 2:
            searchRoomByType(rooms);
            break;

        case 3:
            searchRoomByStatus(rooms);
            break;

        case 4:
            searchRoomByTypeAndStatus(rooms);
            break;

        case 0:
            cout << "Returning to Room Management Menu...\n";
            break;
        }

    } while (choice != 0);
}

//Set Room Price


void setRoomPriceByType(vector<Room>& rooms)
{
    printTitle("SET ROOM PRICE BY TYPE");

    string roomType = getValidatedString("Enter room type: ");
    double newPrice = getValidatedPrice("Enter new room price: RM ");
    bool found = false;

    for (Room& room : rooms)
    {
        if (room.roomType == roomType)
        {
            room.roomPrice = newPrice;
            found = true;
        }
    }

    if (found)
    {
        cout << "Room price updated for all " << roomType << " rooms.\n";
    }
    else
    {
        cout << "No room found with this room type.\n";
    }
}

void setRoomPriceMenu(vector<Room>& rooms)
{
    printTitle("SET ROOM PRICE");

    cout << "1. Set price by Room ID\n0. Cancel\n";

    int choice = getValidatedInt("Choice: ", 0, 1);

    switch (choice)
    {
    
    case 1:
        setRoomPriceByType(rooms);
        break;

    case 0:
        cout << "Price update cancelled.\n";
        break;
    }
}

//Set Room Status

string chooseRoomStatus()
{
    printTitle("SELECT ROOM STATUS");

    cout << "1. Available\n";
    cout << "2. Unavailable\n";
    cout << "3. Occupied\n";
    cout << "4. Under Maintenance\n";
    cout << "0. Cancel\n";

    int choice = getValidatedInt("Choice: ", 0, 4);

    switch (choice)
    {
    case 1:
        return "Available";

    case 2:
        return "Unavailable";

    case 3:
        return "Occupied";

    case 4:
        return "Under Maintenance";

    default:
        return "Cancel";
    }
}


void setRoomStatusByID(vector<Room>& rooms)
{
    printTitle("SET ROOM STATUS BY ID");

    string roomID = getValidatedString("Enter Room ID: ");

    int index = searchRoomIndexByID(rooms, roomID);

    if (index == -1)
    {
        cout << "Invalid Room ID. Room not found.\n";
        return;
    }

    string newStatus = chooseRoomStatus();

    if (newStatus == "Cancel")
    {
        cout << "Status update cancelled.\n";
        return;
    }

    rooms[index].roomStatus = newStatus;

    cout << "Room status updated successfully.\n";
}

//in case if all the same types of rooms have the same issues
void setRoomStatusByType(vector<Room>& rooms)
{
    printTitle("SET ROOM STATUS BY TYPE");

    string roomType = getValidatedString("Enter room type: ");
    string newStatus = chooseRoomStatus();

    if (newStatus == "Cancel")
    {
        cout << "Status update cancelled.\n";
        return;
    }

    bool found = false;

    for (Room& room : rooms)
    {
        if (room.roomType == roomType)
        {
            room.roomStatus = newStatus;
            found = true;
        }
    }

    if (found)
    {
        cout << "Room status updated for all " << roomType << " rooms.\n";
    }
    else
    {
        cout << "No room found with this room type.\n";
    }
}

void setRoomStatusMenu(vector<Room>& rooms)
{
    printTitle("SET ROOM STATUS");

    cout << "1. Set status by Room ID\n";
    cout << "2. Set status by Room Type\n";
    cout << "0. Cancel\n";

    int choice = getValidatedInt("Choice: ", 0, 2);

    switch (choice)
    {
    case 1:
        setRoomStatusByID(rooms);
        break;

    case 2:
        setRoomStatusByType(rooms);
        break;

    case 0:
        cout << "Status update cancelled.\n";
        break;
    }
}

//Delete Room

void deleteRoom(vector<Room>& rooms)
{
    printTitle("DELETE ROOM");

    string roomID = getValidatedString("Enter Room ID to delete: ");

    int index = searchRoomIndexByID(rooms, roomID);

    if (index == -1)
    {
        cout << "Invalid Room ID. Room not found.\n";
        return;
    }

    if (rooms[index].roomStatus == "Occupied")
    {
        cout << "This room is currently occupied and cannot be deleted.\n";
        return;
    }

    cout << "\nRoom selected for deletion:\n";
    printRoomHeader();
    printRoomRow(rooms[index]);
    printLine('-');

    cout << "Are you sure you want to delete this room? (Y/N): ";

    char confirm;
    cin >> confirm;
    cin.ignore(1000, '\n');

    if (confirm == 'Y' || confirm == 'y')
    {
        rooms.erase(rooms.begin() + index);
        cout << "Room deleted successfully.\n";
    }
    else
    {
        cout << "Room deletion cancelled.\n";
    }
}

//Set Room Description

void setRoomDescription(vector<Room>& rooms)
{
    printTitle("SET ROOM DESCRIPTION");

    string roomID = getValidatedString("Enter Room ID: ");

    int index = searchRoomIndexByID(rooms, roomID);

    if (index == -1)
    {
        cout << "Invalid Room ID. Room not found.\n";
        return;
    }

    string newDescription = getValidatedString("Enter new room description: ");

    rooms[index].roomDescription = newDescription;

    cout << "Room description updated successfully.\n";
}

//Summary

void displayRoomStatusSummary(const vector<Room>& rooms)
{
    printTitle("ROOM STATUS SUMMARY");

    int availableCount = 0;
    int unavailableCount = 0;
    int occupiedCount = 0;
    int maintenanceCount = 0;

    for (const Room& room : rooms)
    {
        if (room.roomStatus == "Available")
        {
            availableCount++;
        }
        else if (room.roomStatus == "Unavailable")
        {
            unavailableCount++;
        }
        else if (room.roomStatus == "Occupied")
        {
            occupiedCount++;
        }
        else if (room.roomStatus == "Under Maintenance")
        {
            maintenanceCount++;
        }
    }

    cout << left << setw(30) << "Available Rooms:" << availableCount << endl;
    cout << left << setw(30) << "Unavailable Rooms:" << unavailableCount << endl;
    cout << left << setw(30) << "Occupied Rooms:" << occupiedCount << endl;
    cout << left << setw(30) << "Under Maintenance Rooms:" << maintenanceCount << endl;
    cout << left << setw(30) << "Total Rooms:" << rooms.size() << endl;
}

// Integration Helper

int getAvailableRoomCount(const vector<Room>& rooms)
{
    int count = 0;

    for (const Room& room : rooms)
    {
        if (room.roomStatus == "Available")
        {
            count++;
        }
    }

    return count;
}

double getRoomPriceByID(const vector<Room>& rooms, string roomID)
{
    int index = searchRoomIndexByID(rooms, roomID);

    if (index == -1)
    {
        return -1;
    }

    return rooms[index].roomPrice;
}

bool updateRoomStatusByID(vector<Room>& rooms, string roomID, string newStatus)
{
    if (!isValidRoomStatusName(newStatus))
    {
        return false;
    }

    int index = searchRoomIndexByID(rooms, roomID);

    if (index == -1)
    {
        return false;
    }

    rooms[index].roomStatus = newStatus;
    return true;
}

//Sample Data

void loadSampleRooms(vector<Room>& rooms)
{
    Room r1 = {"R001", "Standard", 120.00, "Basic room", "Available"};
    Room r2 = {"R002", "Deluxe", 220.00, "Larger room", "Available"};
    Room r3 = {"R003", "Suite", 450.00, "Premium room", "Under Maintenance"};

    rooms.push_back(r1);
    rooms.push_back(r2);
    rooms.push_back(r3);
}

//Room Management Menu (used in Admin function)

void roomManagementMenu(vector<Room>& rooms)
{
    int choice;

    do
    {
        printTitle("ROOM MANAGEMENT MODULE");

        cout << "1. Create Room\n";
        cout << "2. Delete Room\n";
        cout << "3. Search Room\n";
        cout << "4. List All Rooms\n";
        cout << "5. List Available Rooms\n";
        cout << "6. Set Room Price\n";
        cout << "7. Set Room Status\n";
        cout << "8. Set Room Description\n";
        cout << "9. Display Room Status Summary\n";
        cout << "0. Exit\n";

        choice = getValidatedInt("Choice: ", 0, 9);

        switch (choice)
        {
        case 1:
            createRoom(rooms);
            break;

        case 2:
            deleteRoom(rooms);
            break;

        case 3:
            searchRoomMenu(rooms);
            break;

        case 4:
            listAllRooms(rooms);
            break;

        case 5:
            listAvailableRooms(rooms);
            break;

        case 6:
            setRoomPriceMenu(rooms);
            break;

        case 7:
            setRoomStatusMenu(rooms);
            break;

        case 8:
            setRoomDescription(rooms);
            break;

        case 9:
            displayRoomStatusSummary(rooms);
            break;

        case 0:
            cout << "Exiting Room Management Module...\n";
            break;
        }

    } while (choice != 0);
}



int main()
{
    vector<Room> rooms;

    loadSampleRooms(rooms);

    roomManagementMenu(rooms); //use this for Room Menu

    return 0;
}
