#include <iostream>
#include <string>
#include "modules/SystemManager.h"
#include "modules/Tourist.h"
#include "modules/Admin.h"
#include "modules/Guide.h"
using namespace std;

void displayMainMenu() {
    cout << "\n                                      " << endl;
    cout << "  TOURISM & HERITAGE MANAGEMENT SYSTEM" << endl;
    cout << "                                        " << endl;
    cout << "1. Register" << endl;
    cout << "2. Login" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter choice: ";
}

void displayAdminMenu() {
    cout << "\n    Admin Menu    " << endl;
    cout << "1. Add Place" << endl;
    cout << "2. Add Heritage Site" << endl;
    cout << "3. View All Places" << endl;
    cout << "4. Add Tour" << endl;
    cout << "5. View All Tours" << endl;
    cout << "6. View System Statistics" << endl;
    cout << "7. View Top Places" << endl;
    cout << "8. Logout" << endl;
    cout << "Enter choice: ";
}

void displayTouristMenu() {
    cout << "\n    Tourist Menu     " << endl;
    cout << "1. View All Places" << endl;
    cout << "2. Search Place by Name" << endl;
    cout << "3. Add to Favorites" << endl;
    cout << "4. View My Favorites" << endl;
    cout << "5. View All Tours" << endl;
    cout << "6. Book Tour" << endl;
    cout << "7. View My Bookings" << endl;
    cout << "8. View Visit History" << endl;
    cout << "9. Visit a Place" << endl;
    cout << "10. View Top Places" << endl;
    cout << "11. Logout" << endl;
    cout << "Enter choice: ";
}

void displayGuideMenu() {
    cout << "\n    Guide Menu         \n";
    cout << "1. View All Tours\n";
    cout << "2. View Assigned Tours\n";
    cout << "3. View Upcoming Tours\n";
    cout << "4. Mark Tour as Completed\n";
    cout << "5. View Tourists in My Tours\n";
    cout << "6. Update Availability\n";
    cout << "7. Update Specialization\n";
    cout << "8. View Profile\n";
    cout << "9. Logout\n";
    cout << "\n";
    cout << "Enter choice: ";
}

int main() {
    SystemManager system;
    system.loadData();

    bool running = true;
    User* currentUser = nullptr;

    while (running) {
        if (!currentUser) {
            displayMainMenu();
            int choice;
            cin >> choice;
            cin.ignore();

            if (choice == 1) {
                cout << "\n     Registration     " << endl;
                cout << "Select Role:\n1. Tourist\n2. Guide\n3. Admin\nChoice: ";
                int roleChoice;
                cin >> roleChoice;
                cin.ignore();

                string role, username, password, email, extra;
                if (roleChoice == 1) {
                    role = "Tourist";
                
                } else if (roleChoice == 2) {
                    role = "Guide";
                } else if (roleChoice == 3) {
                    role = "Admin";
                } else {
                    cout << "Invalid role!" << endl;
                    continue;
                }

                cout << "Username: ";
                getline(cin, username);
                cout << "Password: ";
                getline(cin, password);
                cout << "Email: ";
                getline(cin, email);

                if (role == "Tourist") {
                    cout << "City: ";
                    getline(cin, extra);
                } else if (role == "Guide") {
                    cout << "Specialization: ";
                    getline(cin, extra);
                }

                system.registerUser(role, username, password, email, extra);

            } else if (choice == 2) {
                cout << "\n    Login    " << endl;
                string username, password;
                cout << "Username: ";
                getline(cin, username);
                cout << "Password: ";
                getline(cin, password);

                currentUser = system.login(username, password);
                if (currentUser) {
                    cout << "Login successful! Welcome, " << currentUser->getUsername() << endl;
                } else {
                    cout << "Invalid credentials!" << endl;
                }

            } else if (choice == 3) {
                running = false;
                cout << "Thank you for using the system!" << endl;
            }

        } else {
            if (currentUser->getRole() == "Admin") {
                displayAdminMenu();
                int choice;
                cin >> choice;
                cin.ignore();

                if (choice == 1) {
                    string name, city, type, desc;
                    int rating;
                    cout << "Place Name: ";
                    getline(cin, name);
                    cout << "City: ";
                    getline(cin, city);
                    cout << "Type (Historical/Cultural/Natural): ";
                    getline(cin, type);
                    cout << "Description: ";
                    getline(cin, desc);
                    cout << "Rating (1-5): ";
                    cin >> rating;
                    system.addPlace(name, city, type, desc, rating);

                } else if (choice == 2) {
                    string name, city, desc, year, unesco;
                    int rating;
                    cout << "Heritage Site Name: ";
                    getline(cin, name);
                    cout << "City: ";
                    getline(cin, city);
                    cout << "Description: ";
                    getline(cin, desc);
                    cout << "Rating (1-5): ";
                    cin >> rating;
                    cin.ignore();
                    cout << "Built Year: ";
                    getline(cin, year);
                    cout << "UNESCO Status: ";
                    getline(cin, unesco);
                    system.addHeritageSite(name, city, desc, rating, year, unesco);

                } else if (choice == 3) {
                    system.viewAllPlaces();

                } else if (choice == 4) {

                    string name, startDate, endDate;
                    int guideId;

                    cin.ignore(); 
                    cout << "Tour Name: ";
                    getline(cin, name);

                    while (true) {
                        cout << "Guide ID: ";
                        cin >> guideId;

                        if (system.guideExists(guideId)) {
                            break;  
                        }

                        cout << "Guide not found! Please enter again.\n";
                    }

                    cin.ignore(); 

                    cout << "Start Date (YYYY-MM-DD): ";
                    getline(cin, startDate);

                    cout << "End Date (YYYY-MM-DD): ";
                    getline(cin, endDate);

                    system.addTour(name, guideId, startDate, endDate);
                } else if (choice == 5) {
                    system.viewAllTours();

                } else if (choice == 6) {
                    system.displayStatistics();

                } else if (choice == 7) {
                    system.viewTopPlaces();

                } else if (choice == 8) {
                    currentUser = nullptr;
                    cout << "Logged out successfully!" << endl;
                }

            } else if (currentUser->getRole() == "Tourist") {
                Tourist* tourist = dynamic_cast<Tourist*>(currentUser);
                displayTouristMenu();
                int choice;
                cin >> choice;
                cin.ignore();

                if (choice == 1) {
                    system.viewAllPlaces();

                } else if (choice == 2) {
                    string name;
                    cout << "Enter place name: ";
                    getline(cin, name);
                    Place* place = system.searchPlaceByName(name);
                    if (place) {
                        place->displayInfo();
                    } else {
                        cout << "Place not found!" << endl;
                    }

                } else if (choice == 3) {
                    int placeId;
                    cout << "Enter Place ID: ";
                    cin >> placeId;
                    tourist->addFavorite(placeId, &system);
                } else if (choice == 4) {
                    tourist->displayFavorites(&system);

                } else if (choice == 5) {
                    system.viewAllTours();

                } else if (choice == 6) {
                    int tourId;
                    cout << "Enter Tour ID: ";
                    cin >> tourId;
                    system.bookTour(currentUser->getId(), tourId);

                } else if (choice == 7) {
                    system.viewBookings(currentUser->getId());

                } else if (choice == 8) {
                    tourist->displayVisitHistory();

                } else if (choice == 9) {
                    int placeId;
                    cout << "Enter Place ID to visit: ";
                    cin >> placeId;
                    Place* place = system.getPlaceById(placeId);
                    if (place) {
                        place->incrementVisits();
                        tourist->addVisit(placeId);
                        cout << "Visit recorded!" << endl;
                    } else {
                        cout << "Place not found!" << endl;
                    }

                } else if (choice == 10) {
                    system.viewTopPlaces();

                } else if (choice == 11) {
                    currentUser = nullptr;
                    cout << "Logged out successfully!" << endl;
                }

                } else if (currentUser->getRole() == "Guide") {

            displayGuideMenu();
            int choice;
            cin >> choice;
            cin.ignore();

            Guide* guide = dynamic_cast<Guide*>(currentUser);
            int gid = guide->getId();

            if (choice == 1) {
                system.viewAllTours();
            }

            else if (choice == 2) {
                cout << "\nAssigned Tours:\n";
                bool found = false;

                for (int i = 0; i < system.getTourCount(); i++) {
                    Tour* t = system.getTourAt(i);
                    if (t && t->getGuideID() == gid) {
                        t->displayInfo();
                        found = true;
                    }
                }
                if (!found) {
                    cout << "No tours assigned to you.\n";
                }

            }

            else if (choice == 3) {
            cout << "\nUpcoming Tours:\n";
            bool found = false;

            for (int i = 0; i < system.getTourCount(); i++) {
                Tour* t = system.getTourAt(i);
                if (t && t->getGuideID() == gid && t->getStatus() == "Upcoming") {
                    t->displayInfo();
                    found = true;
                }
            }

            if (!found) {
                cout << "You have no upcoming tours.\n";
            }

            }
                else if (choice == 4) {
                    int tid;
                    cout << "Enter Tour ID to mark as completed: ";
                    cin >> tid;
                    cin.ignore();

                    bool marked = false;

                    for (int i = 0; i < system.getTourCount(); i++) {
                        Tour* t = system.getTourAt(i);
                        if (t && t->getId() == tid && t->getGuideID() == gid) {
                            t->setStatus("Completed");
                            cout << "Tour marked as completed!\n";
                            marked = true;
                            break;
                        }
                    }

                    if (!marked) {
                        cout << "Invalid Tour ID or this tour is not assigned to you.\n";
                    }

                }

                else if (choice == 5) {
                    cout << "\nTourists booked in your tours:\n";
                    bool found = false;

                    for (int i = 0; i < system.getTourCount(); i++) {
                        Tour* t = system.getTourAt(i);
                        if (t && t->getGuideID() == gid) {
                            cout << "Tour: " << t->getName()
                                << " | Bookings: " << t->getBookingCount()
                                << endl;
                            found = true;
                        }
                    }

                    if (!found) {
                        cout << "No tourists found in your tours.\n";
                    }

                }

               else if (choice == 6) {
                string availability;
                cout << "Enter your availability (Available / Busy / On Leave): ";
                getline(cin, availability);

                bool isAvailable = false;
                if (availability == "Available" || availability == "available") {
                    isAvailable = true;
                }

                guide->setAvailability(isAvailable);
                cout << "Availability updated successfully!\n";
            }
                 
                else if (choice == 7) {
                    string spec;
                    cout << "Enter new specialization: ";
                    getline(cin, spec);

                    guide->setSpecialization(spec);
                    cout << "Specialization updated successfully!\n";
                }

                else if (choice == 8) {
                    guide->displayInfo();
                }

                else if (choice == 9) {
                    currentUser = nullptr;
                    cout << "Logged out successfully!\n";
                }

                else {
                    cout << "Invalid choice! Try again.\n";
                }
            }

        }
    }

    return 0;
}
