#ifndef PLACE_H
#define PLACE_H

#include <string>
#include "DataStructures.h"
using namespace std;

class Place {
protected:
    int id;
    string name;
    string city;
    string type;
    string description;
    int rating;
    int visitCount;
    static int totalPlaces;
public:
    Place();
    Place(int i, string n, string c, string t, string d, int r);
    virtual ~Place() {}
    virtual void displayInfo();
    void incrementVisits() { visitCount++; }
    int getId() { 
        return id; 
    }

    string getName() { 
        return name; 
    }

    string getCity() { 
        return city; 
    }

    int getRating() { 
        return rating; 
    }

    int getVisitCount() { 
        return visitCount; 
    }

    void setRating(int r) { 
        rating = r; 
    }

    static int getTotalPlaces() { 
        return totalPlaces; 
    }

    static void incrementPlaces() { 
        totalPlaces++; 
    }
};

#endif
