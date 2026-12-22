
#include<iostream>
#include<vector>
using namespace std;

class Train {
public:
    int no, seats, fare;
    string name, source, destination;

    Train(int n, string nm, string s, string d, int seat, int f) {
        no = n;
        name = nm;
        source = s;
        destination = d;
        seats = seat;
        fare = f;
    }
};

class Passenger {
public:
    int pnr, age, seat, trainNo;
    string name;
    bool booked;

    Passenger(int p, string n, int a, int t, int s) {
        pnr = p;
        name = n;
        age = a;
        trainNo = t;
        seat = s;
        booked = true;
    }
};

class Railway {
    vector<Train> trains;
    vector<Passenger> passengers;
    int nextPNR = 1001;

public:
    Railway() {
        trains.push_back(Train(11632, "Dhanbad Bhopal", "Ranchi Road", "Bhopal", 50, 900));
        trains.push_back(Train(12322, "Kolkata Mail", "Jabalpur", "Dhanbad", 50, 750));
        trains.push_back(Train(12366, "Jan Shatabdi", "Ranchi", "Patna", 50, 450));
        trains.push_back(Train(12178, "Chambal Express", "Mathura", "Gaya", 50, 600));
    }

    void viewTrains() {
        cout << "\n--- AVAILABLE TRAINS ---\n";

        for (auto t : trains) {
            cout << t.no << " | " << t.name << " | "
                 << t.source << " to " << t.destination
                 << " | Seats: " << t.seats
                 << " | Fare: " << t.fare << endl;
        }
    }

    void bookTicket() {
        int no, age;
        string name;

        viewTrains();

        cout << "\nEnter Train Number: ";
        cin >> no;

        for (auto &t : trains) {
            if (t.no == no && t.seats > 0) {
                cout << "Enter Name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter Age: ";
                cin >> age;

                if (age <= 0 || age > 120) {
                    cout << "Invalid Age!\n";
                    return;
                }

                int seat = 51 - t.seats;

                passengers.push_back(Passenger(nextPNR, name, age, no, seat));
                t.seats--;

                cout << "\nTicket Booked Successfully!\n";
                cout << "PNR: " << nextPNR++;
                cout << "\nCoach: S6";
                cout << "\nSeat: " << seat;
                cout << "\nFare: Rs. " << t.fare << endl;
                return;
            }
        }

        cout << "Train Not Found or No Seats Available!\n";
    }

    void viewBookings() {
        for (auto p : passengers) {
            cout << "\nPNR: " << p.pnr
                 << "\nName: " << p.name
                 << "\nTrain: " << p.trainNo
                 << "\nCoach: S6"
                 << "\nSeat: " << p.seat
                 << "\nStatus: " << (p.booked ? "Confirmed" : "Cancelled")
                 << endl;
        }
    }

    void cancelTicket() {
        int pnr;
        cout << "Enter PNR: ";
        cin >> pnr;

        for (auto &p : passengers) {
            if (p.pnr == pnr && p.booked) {
                p.booked = false;

                for (auto &t : trains) {
                    if (t.no == p.trainNo) {
                        t.seats++;
                        break;
                    }
                }

                cout << "Ticket Cancelled!\n";
                return;
            }
        }

        cout << "Invalid PNR!\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n===== RAILWAY RESERVATION =====\n";
            cout << "1. View Trains\n";
            cout << "2. Book Ticket\n";
            cout << "3. View Bookings\n";
            cout << "4. Cancel Ticket\n";
            cout << "5. Exit\n";
            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: viewTrains(); break;
                case 2: bookTicket(); break;
                case 3: viewBookings(); break;
                case 4: cancelTicket(); break;
                case 5: cout << "Thank You!\n"; break;
                default: cout << "Invalid Choice!\n";
            }

        } while (choice != 5);
    }
};

int main() {
    Railway r;
    r.menu();
    return 0;
}
