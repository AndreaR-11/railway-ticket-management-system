// DSA(Final_Project).cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <iostream>
#include <string>
#include <windows.h>
using namespace std;


//Class representing a train node
class TrainNode
{
public:
    int trainNumber;
    string trainName;
    string fromStation;
    string toStation;
    int seatsAvailableEconomy;
    int seatsAvailableBusiness;
    double fareEconomy;
    double fareBusiness;
    TrainNode* next;

    TrainNode(int number, const string& name, const string& from,
             const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness)
        : trainNumber(number), trainName(name), fromStation(from), toStation(to),
          seatsAvailableEconomy(seatsEconomy), seatsAvailableBusiness(seatsBusiness),
          fareEconomy(fareEconomy), fareBusiness(fareBusiness), next(nullptr) {}
};

//Class representing a user node
class UserNode
{
public:
    string destination;
    string name;
    string cnic;
    int age;
    UserNode* next;
    TrainNode* bookedTrains;

    UserNode(const string& dest, const string& userName, const string& userCNIC, int userAge)
        : destination(dest), name(userName), cnic(userCNIC),
          age(userAge), next(nullptr), bookedTrains(nullptr) {}
};

//Class representing the main railway ticket system
class RailwayTicketSystem
{
private:
    TrainNode* trains;
    UserNode* users;

public:
    RailwayTicketSystem() : trains(nullptr), users(nullptr) {}

    void addTrain(int number, const string& name, const string& from,
                  const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness);

    void registerUser(const string& destination, const string& name, const string& cnic, int age);

    void bookTicket(const string& destination, int seats);

    UserNode* findUser(const string& destination);

    TrainNode* findTrain(int trainNumber);

    void displayAllBookings();

    void viewBookedTrainsForUser(const string& destination);
	template <typename Func>
    void measureTimeComplexity(const string& operation, Func func);
    UserNode* getUsers() const 
	{
        return users;
    }
	template <typename Func>
void measureTimeComplexity(const string& operation, Func func) {
    LARGE_INTEGER frequency;
    LARGE_INTEGER start;
    LARGE_INTEGER end;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    func();

    QueryPerformanceCounter(&end);

    double interval = static_cast<double>(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    cout << operation << " took " << interval * 1000 << " milliseconds.\n";
}

};


//Function to find a user based on destination
UserNode* RailwayTicketSystem::findUser(const string& destination)
{
    UserNode* currentUser = users;
    while (currentUser != nullptr) 
	{
        if (currentUser->destination == destination) 
		{
            return currentUser;
        }
        currentUser = currentUser->next;
    }
    cout << "User not found for destination: " << destination << "\n";
    return nullptr;
}

//Function to find a train based on train number
TrainNode* RailwayTicketSystem::findTrain(int trainNumber) 
{
    TrainNode* currentTrain = trains;
    while (currentTrain != nullptr)
	{
        if (currentTrain->trainNumber == trainNumber) 
		{
            return currentTrain;
        }
        currentTrain = currentTrain->next;
    }
    cout << "Train not found for number: " << trainNumber << "\n";
    return nullptr;
}

//Function to register a new train to the system
//void RailwayTicketSystem::addTrain(int number, const string& name, const string& from,
//                                   const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness) 
//{
//    TrainNode* newTrain = new TrainNode(number, name, from, to, seatsEconomy, seatsBusiness, fareEconomy, fareBusiness);
//    newTrain->next = trains;
//    trains = newTrain;
//}
void RailwayTicketSystem::addTrain(int number, const string& name, const string& from, const string& to, int seatsEconomy, int seatsBusiness, double fareEconomy, double fareBusiness) {
    measureTimeComplexity("Add Train", [&]() {
        TrainNode* newTrain = new TrainNode(number, name, from, to, seatsEconomy, seatsBusiness, fareEconomy, fareBusiness);
        newTrain->next = trains;
        trains = newTrain;
    });
}


//Function to register a new user in the system
//void RailwayTicketSystem::registerUser(const string& destination, const string& name, const string& cnic, int age) 
//{
//    UserNode* newUser = new UserNode(destination, name, cnic, age);
//    newUser->next = users;
//    users = newUser;
//
//    // Automatically apply a 50% discount if the age is 60 or above
//    if (age >= 60) {
//        cout << "Congratulations! You are eligible for a 50% discount.\n";
//        // Calculate the discounted fare for all booked trains
//        TrainNode* bookedTrain = newUser->bookedTrains;
//        while (bookedTrain != nullptr) {
//            bookedTrain->fareEconomy *= 0.5;
//            bookedTrain->fareBusiness *= 0.5;
//            bookedTrain = bookedTrain->next;
//        }
//    }
//}

void RailwayTicketSystem::registerUser(const string& destination, const string& name, const string& cnic, int age) {
    measureTimeComplexity("Register User", [&]() {
        UserNode* newUser = new UserNode(destination, name, cnic, age);
        newUser->next = users;
        users = newUser;
        if (age >= 60) {
            cout << "Congratulations! You are eligible for a 50% discount.\n";
            TrainNode* bookedTrain = newUser->bookedTrains;
            while (bookedTrain != nullptr) {
                bookedTrain->fareEconomy *= 0.5;
                bookedTrain->fareBusiness *= 0.5;
                bookedTrain = bookedTrain->next;
            }
        }
    });
}

// Function to book a ticket for a user
//void RailwayTicketSystem::bookTicket(const string& destination, int seats) 
//{
//    UserNode* user = findUser(destination);
//
//    if (user != nullptr) 
//	{
//        cout << "Available Trains:\n";
//        TrainNode* currentTrain = trains;
//        while (currentTrain != nullptr) 
//		{
//            cout << "Train Number: " << currentTrain->trainNumber << ", Train Name: " << currentTrain->trainName
//                 << "\nFrom Station: " << currentTrain->fromStation << ", To Station: " << currentTrain->toStation
//                 << "\nSeats Available (Economy): " << currentTrain->seatsAvailableEconomy
//                 << ", Seats Available (Business): " << currentTrain->seatsAvailableBusiness << "\n\n";
//            currentTrain = currentTrain->next;
//        }
//
//        int selectedTrainNumber;
//        cout << "Enter the train number: ";
//        cin >> selectedTrainNumber;
//
//        TrainNode* train = findTrain(selectedTrainNumber);
//
//        if (train != nullptr) {
//            // Prompt user to enter the ticket class
//            string ticketClass;
//            cout << "Enter ticket class (business/economy): ";
//            cin >> ticketClass;
//
//            // Validate the entered ticket class
//            if (ticketClass != "business" && ticketClass != "economy") 
//			{
//                cout << "Invalid ticket class. Ticket Cancel!\n";
//                return;
//            }
//
//            int& availableSeats = (ticketClass == "business") ? train->seatsAvailableBusiness : train->seatsAvailableEconomy;
//
//            double baseFare = (ticketClass == "business") ? train->fareBusiness : train->fareEconomy;
//
//            double discountedFare = (user->age >= 60) ? (0.5 * baseFare) : baseFare;
//
//            double totalFare = seats * discountedFare;
//
//            if (seats <= availableSeats) 
//			{
//                TrainNode* bookedTrain = new TrainNode(train->trainNumber, train->trainName,
//                                                      train->fromStation, train->toStation,
//                                                      (ticketClass == "business") ? 0 : seats,
//                                                      (ticketClass == "business") ? seats : 0,
//                                                      (ticketClass == "business") ? 0 : discountedFare,
//                                                      (ticketClass == "business") ? discountedFare : 0);
//
//                bookedTrain->next = user->bookedTrains;
//                user->bookedTrains = bookedTrain;
//                availableSeats -= seats;
//
//                cout << "\nTicket booked successfully!\n";
//                cout << "Destination: " << user->destination << ", Age: " << user->age << ", Total Fare: " << totalFare << "\n";
//            } 
//			else
//			{
//                cout << "\nNot enough available seats. Ticket Cancel!\n";
//            }
//        }
//		else 
//		{
//            cout << "\nSelected train not found.\n";
//        }
//    }
//}
//
//void RailwayTicketSystem::displayAllBookings() 
//{
//    UserNode* currentUser = users;
//
//    while (currentUser != nullptr)
//	{
//        cout << "User: " << currentUser->name << "\n";
//        TrainNode* bookedTrain = currentUser->bookedTrains;
//        while (bookedTrain != nullptr) 
//		{
//            cout << "Train Number: " << bookedTrain->trainNumber << ", Train Name: " << bookedTrain->trainName
//                 << ", Seats: " << (bookedTrain->seatsAvailableEconomy + bookedTrain->seatsAvailableBusiness)
//                 << ", Fare Economy: " << bookedTrain->fareEconomy
//                 << ", Fare Business: " << bookedTrain->fareBusiness << "\n";
//            bookedTrain = bookedTrain->next;
//        }
//        cout << "\n";
//        currentUser = currentUser->next;
//    }
//}

void RailwayTicketSystem::displayAllBookings() {
    measureTimeComplexity("Display All Bookings", [&]() {
        UserNode* currentUser = users;
        while (currentUser != nullptr) {
            cout << "User: " << currentUser->name << "\n";
            TrainNode* bookedTrain = currentUser->bookedTrains;
            while (bookedTrain != nullptr) {
                cout << "Train Number: " << bookedTrain->trainNumber << ", Train Name: " << bookedTrain->trainName
                     << ", Seats: " << (bookedTrain->seatsAvailableEconomy + bookedTrain->seatsAvailableBusiness)
                     << ", Fare Economy: " << bookedTrain->fareEconomy
                     << ", Fare Business: " << bookedTrain->fareBusiness << "\n";
                bookedTrain = bookedTrain->next;
            }
            cout << "\n";
            currentUser = currentUser->next;
        }
    });
}

void RailwayTicketSystem::bookTicket(const string& destination, int seats) {
    measureTimeComplexity("Book Ticket", [&]() {
        UserNode* user = findUser(destination);
        if (user != nullptr) {
            cout << "Available Trains:\n";
            TrainNode* currentTrain = trains;
            while (currentTrain != nullptr) {
                cout << "Train Number: " << currentTrain->trainNumber << ", Train Name: " << currentTrain->trainName
                     << "\nFrom Station: " << currentTrain->fromStation << ", To Station: " << currentTrain->toStation
                     << "\nSeats Available (Economy): " << currentTrain->seatsAvailableEconomy
                     << ", Seats Available (Business): " << currentTrain->seatsAvailableBusiness << "\n\n";
                currentTrain = currentTrain->next;
            }
            int selectedTrainNumber;
            cout << "Enter the train number: ";
            cin >> selectedTrainNumber;
            TrainNode* train = findTrain(selectedTrainNumber);
            if (train != nullptr) {
                string ticketClass;
                cout << "Enter ticket class (business/economy): ";
                cin >> ticketClass;
                if (ticketClass != "business" && ticketClass != "economy") {
                    cout << "Invalid ticket class. Ticket Cancel!\n";
                    return;
                }
                int& availableSeats = (ticketClass == "business") ? train->seatsAvailableBusiness : train->seatsAvailableEconomy;
                double baseFare = (ticketClass == "business") ? train->fareBusiness : train->fareEconomy;
                double discountedFare = (user->age >= 60) ? (0.5 * baseFare) : baseFare;
                double totalFare = seats * discountedFare;
                if (seats <= availableSeats) {
                    TrainNode* bookedTrain = new TrainNode(train->trainNumber, train->trainName,
                                                           train->fromStation, train->toStation,
                                                           (ticketClass == "business") ? 0 : seats,
                                                           (ticketClass == "business") ? seats : 0,
                                                           (ticketClass == "business") ? 0 : discountedFare,
                                                           (ticketClass == "business") ? discountedFare : 0);
                    bookedTrain->next = user->bookedTrains;
                    user->bookedTrains = bookedTrain;
                    availableSeats -= seats;
                    cout << "\nTicket booked successfully!\n";
                    cout << "Destination: " << user->destination << ", Age: " << user->age << ", Total Fare: " << totalFare << "\n";
                } else {
                    cout << "\nNot enough available seats. Ticket Cancel!\n";
                }
            } else {
                cout << "\nSelected train not found.\n";
            }
        }
    });
}

//void RailwayTicketSystem::viewBookedTrainsForUser(const string& destination) 
//{
//    UserNode* user = findUser(destination);
//    if (user != nullptr) {
//        cout << "User: " << user->name << "\n";
//        TrainNode* bookedTrain = user->bookedTrains;
//        while (bookedTrain != nullptr) 
//		{
//            cout << "Train Number: " << bookedTrain->trainNumber << ", Train Name: " << bookedTrain->trainName
//                 << ", Seats: " << (bookedTrain->seatsAvailableEconomy + bookedTrain->seatsAvailableBusiness)
//                 << ", Fare Economy: " << bookedTrain->fareEconomy
//                 << ", Fare Business: " << bookedTrain->fareBusiness << "\n";
//            bookedTrain = bookedTrain->next;
//        }
//    } 
//	else 
//	{
//        cout << "User not found for destination: " << destination << "\n";
//    }
//}

void RailwayTicketSystem::viewBookedTrainsForUser(const string& destination) {
    measureTimeComplexity("View Booked Trains for User", [&]() {
        UserNode* user = findUser(destination);
        if (user != nullptr) {
            cout << "User: " << user->name << "\n";
            TrainNode* bookedTrain = user->bookedTrains;
            while (bookedTrain != nullptr) {
                cout << "Train Number: " << bookedTrain->trainNumber << ", Train Name: " << bookedTrain->trainName << "\n";
                bookedTrain = bookedTrain->next;
            }
        }
    });
}

class AdminInterface
{
public:
    static void adminMenu(RailwayTicketSystem& ticketSystem);
    static void searchUserByCNIC(RailwayTicketSystem& ticketSystem);
};


void AdminInterface::searchUserByCNIC(RailwayTicketSystem& ticketSystem) 
{
    // Function to search for a user by CNIC
    string cnic;
    cout << "Enter CNIC to search: ";
    cin >> cnic;

    UserNode* currentUser = ticketSystem.getUsers();
    bool userFound = false;

    while (currentUser != nullptr) 
	{
        if (currentUser->cnic == cnic)
		{
            cout << "User found:\n";
            cout << "Name: " << currentUser->name << "\n";
            cout << "Age: " << currentUser->age << "\n";
            cout << "Destination: " << currentUser->destination << "\n";

            // Display booked trains for the user
            TrainNode* bookedTrain = currentUser->bookedTrains;
            while (bookedTrain != nullptr) {
                cout << "Booked Train - Number: " << bookedTrain->trainNumber
                     << ", Name: " << bookedTrain->trainName << "\n";
                bookedTrain = bookedTrain->next;
            }

            userFound = true;
            break;
        }
        currentUser = currentUser->next;
    }

    if (!userFound) 
	{
        cout << "User not found for CNIC: " << cnic << "\n";
    }
}

//Function to display the admin menu
void AdminInterface::adminMenu(RailwayTicketSystem& ticketSystem) 
{
    int adminOption;

    do {
        cout << "\n===== Admin Interface =====\n";
        cout << "1. Add Train\n";
        cout << "2. View All Bookings\n";
        cout << "3. Search Persons Aged 60 or Above\n";
        cout << "4. Search User by CNIC\n";
        cout << "5. Return to Main Menu\n";
        cout << "Enter option: ";
        cin >> adminOption;

        switch (adminOption)
		{
            case 1: 
				{
                int number, seatsEconomy, seatsBusiness;
                string name, from, to;
                double fareEconomy, fareBusiness;

                cout << "Enter train number: ";
                cin >> number;
                cout << "Enter train name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter from station: ";
                getline(cin, from);
                cout << "Enter to station: ";
                getline(cin, to);
                cout << "Enter available seats in economy class: ";
                cin >> seatsEconomy;
                cout << "Enter available seats in business class: ";
                cin >> seatsBusiness;
                cout << "Enter fare for economy class: ";
                cin >> fareEconomy;
                cout << "Enter fare for business class: ";
                cin >> fareBusiness;

                ticketSystem.addTrain(number, name, from, to, seatsEconomy, seatsBusiness, fareEconomy, fareBusiness);
                break;
            }
            case 2:
                ticketSystem.displayAllBookings();
                break;
            case 3:
				{
                // Search Persons Aged 60 or Above
                int personsAbove60Count = 0;

                UserNode* currentUser = ticketSystem.getUsers();

                while (currentUser != nullptr) 
				{
                    if (currentUser->age >= 60)
					{
                        personsAbove60Count++;
                    }
                    currentUser = currentUser->next;
                }

                cout << "Total persons aged 60 or above: " << personsAbove60Count << "\n";
                break;
            }
            case 4:
                AdminInterface::searchUserByCNIC(ticketSystem);
                break;
            case 5:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid option. Try again.\n";
        }
    } while (adminOption != 5);
}

//Function to handle the user Interface	
void userInterface(RailwayTicketSystem& ticketSystem)
{
    int userOption;
    string destination, userName, userCNIC;

    do {
        cout << "\n===== User Interface =====\n";
        cout << "1. Register User\n";
        cout << "2. Book Ticket\n";
        cout << "3. View Bookings\n";
        cout << "4. Exit\n";
        cout << "Enter option: ";
        cin >> userOption;

        switch (userOption) 
		{
            case 1: {
                cout << "Enter destination: ";
                cin.ignore();
                getline(cin, destination);
                cout << "Enter your name: ";
                getline(cin, userName);
                cout << "Enter your CNIC: ";
                cin >> userCNIC;

                int age;
                cout << "Enter your age: ";
                cin >> age;

                ticketSystem.registerUser(destination, userName, userCNIC, age);
                break;
            }
            case 2: 
				{
                cout << "Enter destination: ";
                cin.ignore();
                getline(cin, destination);

                int seats;
                cout << "Enter the number of seats: ";
                cin >> seats;

                ticketSystem.bookTicket(destination, seats);
                break;
            }
            case 3: 
				{
                cout << "Enter destination: ";
                cin.ignore();
                getline(cin, destination);

                ticketSystem.viewBookedTrainsForUser(destination);
                break;
            }
            case 4:
                cout << "Exiting User Interface...\n";
                break;
            default:
                cout << "Invalid option. Try again.\n";
        }
    } while (userOption != 4);
}



int _tmain(int argc, _TCHAR* argv[])
{
	    RailwayTicketSystem ticketSystem;

    int menuOption;
    do {
        cout << "\n===== Main Menu =====\n";
        cout << "1. Admin Interface\n";
        cout << "2. User Interface\n";
        cout << "3. Exit\n";
        cout << "Enter option: ";
        cin >> menuOption;

        switch (menuOption)
		{
            case 1:
                AdminInterface::adminMenu(ticketSystem);
                break;
            case 2:
                userInterface(ticketSystem);
                break;
            case 3:
                cout << "Exiting the program...\n";
                break;
            default:
                cout << "Invalid option. Try again.\n";
        }
    } while (menuOption != 3);

	system("pause");
	return 0;
}

