#ifndef SYSTEMMANAGER_H
#define SYSTEMMANAGER_H

#include "User.h"
#include "Tourist.h"
#include "Admin.h"
#include "Guide.h"
#include "Place.h"
#include "HeritageSite.h"
#include "Tour.h"
#include "Booking.h"
#include "DataStructures.h"
#include <string>
using namespace std;

class SystemManager {
private:
    User* users[100];
    Place* places[100];
    Tour* tours[100];
    Booking* bookings[100];
    int userCount;
    int placeCount;
    int tourCount;
    int bookingCount;
    HashTable loginSystem;
    BST placeSearchTree;
    MaxHeap* topPlaces;
    int nextUserId;
    int nextPlaceId;
    int nextTourId;
    int nextBookingId;
public:
    SystemManager();
    ~SystemManager();
    void loadData();
    void saveData();
    bool registerUser(string role, string username, string password, string email, string extra);
    User* login(string username, string password);
    void addPlace(string name, string city, string type, string desc, int rating);
    void addHeritageSite(string name, string city, string desc, int rating, string year, string unesco);
    void viewAllPlaces();
    Place* searchPlaceByName(string name);
    void viewTopPlaces();
    void addTour(string name, int guideId, string startDate, string endDate);
    void viewAllTours();
    void bookTour(int touristId, int tourId);
    void viewBookings(int touristId);
    void displayStatistics();
    Place* getPlaceById(int id);
    Tour* getTourById(int id);
    User* getUserById(int id);
    bool guideExists(int id);
    string getPlaceNameById(int id);


    int getTourCount() const {
        return tourCount;
    }

    Tour* getTourAt(int index) const {
        if (index >= 0 && index < tourCount) 
        return tours[index];
        return nullptr;
    }
};

#endif
