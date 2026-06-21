#ifndef TOURIST_H
#define TOURIST_H

#include "User.h"
#include "DataStructures.h"

class SystemManager;  

class Tourist : public User {
private:
    string city;
    int favPlaces[10];
    int favCount;
    Stack<int> visitedPlaces;
    int totalVisits;
public:
    Tourist();
    Tourist(int i, string u, string p, string e, string c);
    void displayInfo() override;
    void addFavorite(int placeId, SystemManager* sys, bool silent = false);
    void addVisit(int placeId);
    string getCity() { 
        return city; 
    }

    int getTotalVisits() { 
        return totalVisits; 
    }
    void displayFavorites(SystemManager* system);
    void displayVisitHistory();

    int getFavCount() const {
        return favCount;
    }
    
    int getFavorite(int index) const {
        if (index >= 0 && index < favCount)
            return favPlaces[index];
        return -1; 
    }

};

#endif
