
#include <iostream>
using namespace std;

class Ticket {
protected:
    string ticketID;
    string source;
    string destination;
    float distance;

public:
    void setTicketInfo() {
        cout << "Enter Ticket ID: ";
        cin >> ticketID;

        cout << "Enter Source: ";
        cin >> source;

        cout << "Enter Destination: ";
        cin >> destination;

        cout << "Enter Distance (km): ";
        cin >> distance;
    }

    void displayTicketInfo() {
        cout << "Ticket ID: " << ticketID << endl;
        cout << "Source: " << source << endl;
        cout << "Destination: " << destination << endl;
        cout << "Distance: " << distance << " km" << endl;
    }

    virtual float calculateFare() {
        return distance * 1.0;
    }
};

class TrainTicket : private Ticket {
private:
    string coachType;

public:
    void setTrainTicket() {
        setTicketInfo();
        cout << "Enter Coach Type (AC/Sleeper/General): ";
        cin >> coachType;
    }

    float calculateFare() {
        float baseFare = Ticket::calculateFare();

        if (coachType == "AC") baseFare += 200;
        else if (coachType == "Sleeper") baseFare += 100;

        return baseFare;
    }

    void displayTrainTicket() {
        cout << "\n--- Train Ticket Details ---\n";
        displayTicketInfo();
        cout << "Coach Type: " << coachType << endl;
        cout << "Total Fare: " << calculateFare() << " tk" << endl;
    }
};

class FlightTicket : protected Ticket {
protected:
    string seatClass;
    float luggageWeight;

public:
    void setFlightTicket() {
        setTicketInfo();
        cout << "Enter Seat Class (Economy/Business): ";
        cin >> seatClass;
        cout << "Enter Luggage Weight (kg): ";
        cin >> luggageWeight;
    }

    float calculateFare() {
        float baseFare = distance * 25.0;

        if (seatClass == "Business") baseFare += 20000;

        if (luggageWeight > 20) {
            float extra = luggageWeight - 20;
            baseFare += extra * 5000;
        }
        return baseFare;
    }

    void displayFlightTicket() {
        cout << "\n--- Flight Ticket Details ---\n";
        displayTicketInfo();
        cout << "Seat Class: " << seatClass << endl;
        cout << "Luggage Weight: " << luggageWeight << " kg" << endl;
        cout << "Total Fare: " << calculateFare() << " tk" << endl;
    }
};

int main() {
    TrainTicket t1;
    FlightTicket f1;

    cout << "=== Enter Train Ticket Info ===\n";
    t1.setTrainTicket();

    cout << "\n=== Enter Flight Ticket Info ===\n";
    f1.setFlightTicket();

    t1.displayTrainTicket();
    f1.displayFlightTicket();

    return 0;
}
