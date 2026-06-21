#include "SystemManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

SystemManager::SystemManager() : userCount(0), placeCount(0), tourCount(0), bookingCount(0),
                                  nextUserId(1), nextPlaceId(1), nextTourId(1), nextBookingId(1) {
    for (int i = 0; i < 100; i++) {
        users[i] = nullptr;
        places[i] = nullptr;
        tours[i] = nullptr;
        bookings[i] = nullptr;
    }
    topPlaces = new MaxHeap(100);
}

SystemManager::~SystemManager() {
    saveData();
    for (int i = 0; i < userCount; i++) delete users[i];
    for (int i = 0; i < placeCount; i++) delete places[i];
    for (int i = 0; i < tourCount; i++) delete tours[i];
    for (int i = 0; i < bookingCount; i++) delete bookings[i];
    delete topPlaces;
}

void SystemManager::loadData() {
    ifstream userFile("C:\\Users\\hp\\Desktop\\TMS\\data\\users.txt");
    if (userFile.is_open()) {

        string header;
        getline(userFile, header); 

        string line;
        while (getline(userFile, line)) {

            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, role, username, password, email, extra;

            getline(ss, idStr, '|');
            getline(ss, role, '|');
            getline(ss, username, '|');
            getline(ss, password, '|');
            getline(ss, email, '|');
            getline(ss, extra, '|');

            if (idStr == "" || !isdigit(idStr[0])) continue;

            int id = stoi(idStr);
            nextUserId = max(nextUserId, id + 1);

            if (role == "Admin")
                users[userCount++] = new Admin(id, username, password, email);
            else if (role == "Tourist")
                users[userCount++] = new Tourist(id, username, password, email, extra);
            else if (role == "Guide")
                users[userCount++] = new Guide(id, username, password, email, extra);

            loginSystem.insert(username, password);
        }
        userFile.close();
    }

    ifstream placeFile("C:\\Users\\hp\\Desktop\\TMS\\data\\places.txt");
    if (placeFile.is_open()) {

        string header;
        getline(placeFile, header); 

        string line;
        while (getline(placeFile, line)) {

            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, name, city, type, desc, ratingStr;

            getline(ss, idStr, '|');
            getline(ss, name, '|');
            getline(ss, city, '|');
            getline(ss, type, '|');
            getline(ss, desc, '|');
            getline(ss, ratingStr, '|');

            if (idStr == "" || !isdigit(idStr[0])) continue;

            int id = stoi(idStr);
            int rating = stoi(ratingStr);

            nextPlaceId = max(nextPlaceId, id + 1);

            places[placeCount++] = new Place(id, name, city, type, desc, rating);
            placeSearchTree.insert(name, id);
        }
        placeFile.close();
    }

    ifstream tourFile("C:\\Users\\hp\\Desktop\\TMS\\data\\tours.txt");
    if (tourFile.is_open()) {

        string header;
        getline(tourFile, header); 

        string line;
        while (getline(tourFile, line)) {

            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, name, guideStr, start, end;

            getline(ss, idStr, '|');
            getline(ss, name, '|');
            getline(ss, guideStr, '|');
            getline(ss, start, '|');
            getline(ss, end, '|');

            if (idStr == "" || !isdigit(idStr[0])) continue;

            int id = stoi(idStr);
            int gid = stoi(guideStr);

            nextTourId = max(nextTourId, id + 1);

            tours[tourCount++] = new Tour(id, name, gid, start, end);
        }
        tourFile.close();
    }

    ifstream bookFile("C:\\Users\\hp\\Desktop\\TMS\\data\\bookings.txt");
    if (bookFile.is_open()) {

        string header;
        getline(bookFile, header); 

        string line;
        while (getline(bookFile, line)) {

            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, touristStr, tourStr, date;

            getline(ss, idStr, '|');
            getline(ss, touristStr, '|');
            getline(ss, tourStr, '|');
            getline(ss, date, '|');

            if (idStr == "" || !isdigit(idStr[0])) continue;

            int id = stoi(idStr);
            int tid = stoi(touristStr);
            int tourId = stoi(tourStr);

            nextBookingId = max(nextBookingId, id + 1);

            bookings[bookingCount++] = new Booking(id, tid, tourId, date);
        }
        bookFile.close();
    }

    ifstream favFile("C:\\Users\\hp\\Desktop\\TMS\\data\\favorites.txt");
    if (favFile.is_open()) {

        string header;
        getline(favFile, header); 

        string line;
        while (getline(favFile, line)) {

            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, favList;

            getline(ss, idStr, '|');
            getline(ss, favList, '|');

            if (idStr == "" || !isdigit(idStr[0])) continue;

            int userId = stoi(idStr);

            Tourist* t = dynamic_cast<Tourist*>(getUserById(userId));
            if (!t) continue;

            stringstream fs(favList);
            string pid;

            while (getline(fs, pid, ',')) {
                if (pid != "")
                    t->addFavorite(stoi(pid), this, true);
            }
        }
        favFile.close();
    }
}

void SystemManager::saveData() {
    ofstream userFile("C:\\Users\\hp\\Desktop\\TMS\\data\\users.txt");
    for (int i = 0; i < userCount; i++) {
        userFile << users[i]->getId() << "|" << users[i]->getRole() << "|"
                 << users[i]->getUsername() << "|" << users[i]->getPassword() << "|"
                 << users[i]->getEmail() << "|";

        if (users[i]->getRole() == "Tourist") {
            Tourist* t = dynamic_cast<Tourist*>(users[i]);
            if (t) userFile << t->getCity();
        } else if (users[i]->getRole() == "Guide") {
            userFile << "General";
        }
        userFile << "\n";
    }
    userFile.close();

    ofstream placeFile("C:\\Users\\hp\\Desktop\\TMS\\data\\places.txt");
    for (int i = 0; i < placeCount; i++) {
        placeFile << places[i]->getId() << "|" << places[i]->getName() << "|"
                  << places[i]->getCity() << "|General|" << places[i]->getName() << "|"
                  << places[i]->getRating()
                  << "\n";
    }
    placeFile.close();

    ofstream tourFile("data/tours.txt");
    for (int i = 0; i < tourCount; i++) {
        tourFile << tours[i]->getId() << "|" << tours[i]->getName() << "|1|2025-12-01|2025-12-05" << endl;
    }
    tourFile.close();

    ofstream bookFile("C:\\Users\\hp\\Desktop\\TMS\\data\\bookings.txt");
    for (int i = 0; i < bookingCount; i++) {
        Booking* b = bookings[i];
        bookFile << b->getId() << "|" << b->getTouristId() << "|"
                 << b->getTourId() << "|" << b->getDateBooked()
                 << "\n";
    }
    bookFile.close();

    ofstream favFile("C:\\Users\\hp\\Desktop\\TMS\\data\\favorites.txt");
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getRole() == "Tourist") {
            Tourist* t = (Tourist*)users[i];

            favFile << t->getId() << "|";

            for (int j = 0; j < t->getFavCount(); j++) {
                favFile << t->getFavorite(j);
                if (j < t->getFavCount() - 1) favFile << ",";
            }
            favFile << "\n";
        }
    }
    favFile.close();
}

bool SystemManager::registerUser(string role, string username, string password, string email, string extra) {
    if (userCount >= 100) return false;
    if (loginSystem.search(username) != "") {
        cout << "Username already exists!" << endl;
        return false;
    }
    int id = nextUserId++;
    if (role == "Admin") {
        users[userCount++] = new Admin(id, username, password, email);
    } else if (role == "Tourist") {
        users[userCount++] = new Tourist(id, username, password, email, extra);
    } else if (role == "Guide") {
        users[userCount++] = new Guide(id, username, password, email, extra);
    } else return false;
    loginSystem.insert(username, password);
    cout << "Registration successful! User ID: " << id << endl;
    return true;
}

User* SystemManager::login(string username, string password) {
    string storedPass = loginSystem.search(username);
    if (storedPass == "" || storedPass != password) return nullptr;
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getUsername() == username) return users[i];
    }
    return nullptr;
}

void SystemManager::addPlace(string name, string city, string type, string desc, int rating) {
    if (placeCount >= 100) return;
    int id = nextPlaceId++;
    places[placeCount++] = new Place(id, name, city, type, desc, rating);
    placeSearchTree.insert(name, id);
    cout << "Place added successfully! ID: " << id << endl;
}

void SystemManager::addHeritageSite(string name, string city, string desc, int rating, string year, string unesco) {
    if (placeCount >= 100) return;
    int id = nextPlaceId++;
    places[placeCount++] = new HeritageSite(id, name, city, desc, rating, year, unesco);
    placeSearchTree.insert(name, id);
    cout << "Heritage site added successfully! ID: " << id << endl;
}

void SystemManager::viewAllPlaces() {
    if (placeCount == 0) {
        cout << "No places available." << endl;
        return;
    }
    for (int i = 0; i < placeCount; i++) {
        places[i]->displayInfo();
        cout << "                    " << endl;
    }
}

Place* SystemManager::searchPlaceByName(string name) {
    int id = placeSearchTree.search(name);
    if (id == -1) return nullptr;
    return getPlaceById(id);
}

void SystemManager::viewTopPlaces() {
    MaxHeap tempHeap(100);
    for (int i = 0; i < placeCount; i++) {
        tempHeap.insert(places[i]->getId(), places[i]->getVisitCount(), places[i]->getName());
    }
    cout << "\n    Top 3 Most Visited Places    " << endl;
    for (int i = 0; i < 3 && !tempHeap.isEmpty(); i++) {
        HeapNode node = tempHeap.extractMax();
        Place* p = getPlaceById(node.id);
        if (p) {
            cout << (i+1) << ". " << p->getName() << " - " << node.priority << " visits" << endl;
        }
    }
}

void SystemManager::addTour(string name, int guideId, string startDate, string endDate) {
    if (!guideExists(guideId)) {
        cout << "Error: Guide with ID " << guideId << " does not exist!" << endl;
        return;
    }

    if (tourCount >= 100) return;

    int id = nextTourId++;
    tours[tourCount++] = new Tour(id, name, guideId, startDate, endDate);
    cout << "Tour added successfully! ID: " << id << endl;
}


void SystemManager::viewAllTours() {
    if (tourCount == 0) {
        cout << "No tours available." << endl;
        return;
    }
    for (int i = 0; i < tourCount; i++) {
        tours[i]->displayInfo();
        cout << "                   " << endl;
    }
}

void SystemManager::bookTour(int touristId, int tourId) {
    if (bookingCount >= 100) return;
    Tour* tour = getTourById(tourId);
    if (!tour) {
        cout << "Tour not found!" << endl;
        return;
    }
    int id = nextBookingId++;
    bookings[bookingCount++] = new Booking(id, touristId, tourId, "2025-11-16");
    ++(*tour);
    cout << "Booking successful! Booking ID: " << id << endl;
}

void SystemManager::viewBookings(int touristId) {
    bool found = false;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i]->getTouristId() == touristId) {
            bookings[i]->displayInfo();
            found = true;
        }
    }
    if (!found) cout << "No bookings found." << endl;
}

void SystemManager::displayStatistics() {
    cout << "\n     System Statistics    " << endl;
    cout << "Total Users: " << User::getTotalUsers() << endl;
    cout << "Total Places: " << Place::getTotalPlaces() << endl;
    cout << "Total Tours: " << Tour::getTotalTours() << endl;
    cout << "Total Bookings: " << Booking::getTotalBookings() << endl;
}

Place* SystemManager::getPlaceById(int id) {
    for (int i = 0; i < placeCount; i++) {
        if (places[i]->getId() == id) return places[i];
    }
    return nullptr;
}

Tour* SystemManager::getTourById(int id) {
    for (int i = 0; i < tourCount; i++) {
        if (tours[i]->getId() == id) return tours[i];
    }
    return nullptr;
}

User* SystemManager::getUserById(int id) {
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getId() == id) return users[i];
    }
    return nullptr;
}

bool SystemManager::guideExists(int id) {
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getRole() == "Guide" && users[i]->getId() == id) {
            return true;
        }
    }
    return false;
}

string SystemManager::getPlaceNameById(int id) {
    Place* p = getPlaceById(id);
    if (p) return p->getName();
    return "Unknown Place";
}
