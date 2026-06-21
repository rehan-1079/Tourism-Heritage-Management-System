#ifndef TOUR_H
#define TOUR_H

#include <string>
#include "DataStructures.h"
using namespace std;

class Tour {
private:
    int id;
    string name;
    int guideId;
    SinglyLinkedList<int> placeIds;
    string startDate;
    string endDate;
    string status;
    int bookingCount;
    static int totalTours;
    int favCount;
public:
    Tour();
    Tour(int i, string n, int g, string sd, string ed);
    void addPlace(int placeId);
    void displayInfo();
    void operator++() { 
        bookingCount++; 
    }

    int getId() { 
        return id; 
    }

    string getName() { 
        return name; 
    }

    string getStatus() { 
        return status; 
    }

    void setStatus(string s) { 
        status = s; 
    }

    int getBookingCount() { 
        return bookingCount; 
    }

    static int getTotalTours() { 
        return totalTours; 
    }

    static void incrementTours() { 
        totalTours++; 
    }

    int getGuideID() {
        return guideId;
    }

    int getFavCount() const { 
        return favCount; 
    }


};

#endif
