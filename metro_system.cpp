#include <iostream>
#include <cstring>
using namespace std;

// ==================== STATION CLASS ====================
class Station {
private:
    char stationName[50];
    int stationID;
    
public:
    // Constructor
    Station() {
        strcpy(stationName, "");
        stationID = 0;
    }
    
    Station(const char* name, int id) {
        strcpy(stationName, name);
        stationID = id;
    }
    
    // Display station info
    void display() {
        cout << "Station " << stationID << ": " << stationName << endl;
    }
    
    // Getter
    int getID() { return stationID; }
    
    char* getName() { return stationName; }
};

// ==================== TICKET CLASS ====================
class Ticket {
private:
    int ticketID;
    int startStationID;
    int endStationID;
    double fare;
    bool isCheckedOut;
    
public:
    // Constructor
    Ticket() {
        ticketID = 0;
        startStationID = 0;
        endStationID = 0;
        fare = 0.0;
        isCheckedOut = false;
    }
    
    Ticket(int id, int start, int end, double ticketFare) {
        ticketID = id;
        startStationID = start;
        endStationID = end;
        fare = ticketFare;
        isCheckedOut = false;
    }
    
    // Check out passenger
    void checkOut() {
        isCheckedOut = true;
        cout << "\n--- Journey Completed ---" << endl;
        cout << "Ticket ID: " << ticketID << endl;
        cout << "Total Fare Paid: $" << fare << endl;
    }
    
    // Display ticket
    void display() {
        cout << "\n========== METRO TICKET ==========" << endl;
        cout << "Ticket ID: " << ticketID << endl;
        cout << "From Station: " << startStationID << endl;
        cout << "To Station: " << endStationID << endl;
        cout << "Fare: $" << fare << endl;
        cout << "Status: " << (isCheckedOut ? "Completed" : "Active") << endl;
        cout << "==================================" << endl;
    }
    
    int getID() { return ticketID; }
    bool getStatus() { return isCheckedOut; }
};

// ==================== METRO SYSTEM CLASS ====================
class MetroSystem {
private:
    Station stations[10];
    int stationCount;
    Ticket tickets[50];
    int ticketCount;
    double farePerStation;
    
public:
    // Constructor
    MetroSystem() {
        stationCount = 0;
        ticketCount = 0;
        farePerStation = 5.0;
    }
    
    // Add station to system
    void addStation(const char* name, int id) {
        if (stationCount < 10) {
            stations[stationCount] = Station(name, id);
            stationCount++;
            cout << "Station added successfully!" << endl;
        } else {
            cout << "Maximum stations reached!" << endl;
        }
    }
    
    // Display all stations
    void displayStations() {
        cout << "\n===== METRO STATIONS =====" << endl;
        for (int i = 0; i < stationCount; i++) {
            stations[i].display();
        }
        cout << "==========================" << endl;
    }
    
    // Calculate fare based on distance
    double calculateFare(int start, int end) {
        int distance = (start > end) ? (start - end) : (end - start);
        return distance * farePerStation;
    }
    
    // Check in - Book ticket
    void checkIn(int startID, int endID) {
        // Validate station IDs
        bool startExists = false, endExists = false;
        
        for (int i = 0; i < stationCount; i++) {
            if (stations[i].getID() == startID) startExists = true;
            if (stations[i].getID() == endID) endExists = true;
        }
        
        if (!startExists || !endExists) {
            cout << "Error: Invalid station ID!" << endl;
            return;
        }
        
        if (startID == endID) {
            cout << "Error: Start and end stations cannot be same!" << endl;
            return;
        }
        
        // Calculate fare
        double fare = calculateFare(startID, endID);
        
        // Create ticket
        int newTicketID = ticketCount + 1;
        tickets[ticketCount] = Ticket(newTicketID, startID, endID, fare);
        ticketCount++;
        
        cout << "\n*** Check-In Successful ***" << endl;
        tickets[ticketCount - 1].display();
    }
    
    // Check out - Complete journey
    void checkOut(int ticketID) {
        bool found = false;
        
        for (int i = 0; i < ticketCount; i++) {
            if (tickets[i].getID() == ticketID) {
                found = true;
                if (tickets[i].getStatus()) {
                    cout << "Error: Ticket already used!" << endl;
                } else {
                    tickets[i].checkOut();
                }
                break;
            }
        }
        
        if (!found) {
            cout << "Error: Ticket not found!" << endl;
        }
    }
    
    // Display all active tickets
    void displayActiveTickets() {
        cout << "\n===== ACTIVE TICKETS =====" << endl;
        bool hasActive = false;
        
        for (int i = 0; i < ticketCount; i++) {
            if (!tickets[i].getStatus()) {
                tickets[i].display();
                hasActive = true;
            }
        }
        
        if (!hasActive) {
            cout << "No active tickets." << endl;
        }
        cout << "==========================" << endl;
    }
};

// ==================== MAIN FUNCTION ====================
int main() {
    MetroSystem metro;
    
    cout << "\n*** WELCOME TO UNDERGROUND METRO SYSTEM ***\n" << endl;
    
    // Add stations
    metro.addStation("Central Station", 1);
    metro.addStation("Park Avenue", 2);
    metro.addStation("University", 3);
    metro.addStation("Airport", 4);
    metro.addStation("Harbor", 5);
    
    int choice;
    
    do {
        cout << "\n\n========== MENU ==========\n";
        cout << "1. Display All Stations\n";
        cout << "2. Check In (Book Ticket)\n";
        cout << "3. Check Out (Complete Journey)\n";
        cout << "4. Display Active Tickets\n";
        cout << "5. Exit\n";
        cout << "==========================\n";
        cout << "Enter choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                metro.displayStations();
                break;
                
            case 2: {
                int start, end;
                cout << "\nEnter Start Station ID: ";
                cin >> start;
                cout << "Enter End Station ID: ";
                cin >> end;
                metro.checkIn(start, end);
                break;
            }
            
            case 3: {
                int ticketID;
                cout << "\nEnter Ticket ID: ";
                cin >> ticketID;
                metro.checkOut(ticketID);
                break;
            }
            
            case 4:
                metro.displayActiveTickets();
                break;
                
            case 5:
                cout << "\nThank you for using Metro System!\n";
                break;
                
            default:
                cout << "\nInvalid choice!\n";
        }
        
    } while(choice != 5);
    
    return 0;
}
