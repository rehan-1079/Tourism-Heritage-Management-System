#include "Tourist.h"
#include "SystemManager.h"

#include <iostream>
using namespace std;

Tourist::Tourist() : User(), city(""), favCount(0), totalVisits(0) {
    for (int i = 0; i < 10; i++) favPlaces[i] = -1;
}

Tourist::Tourist(int i, string u, string p, string e, string c)
    : User(i, "Tourist", u, p, e), city(c), favCount(0), totalVisits(0) {
    for (int j = 0; j < 10; j++) favPlaces[j] = -1;
}

void Tourist::displayInfo() {
    User::displayInfo();
    cout << "City: " << city << " | Total Visits: " << totalVisits << endl;
}

void Tourist::addFavorite(int placeId, SystemManager* sys, bool silent) {
    if (favCount < 10) {

        Place* p = sys->getPlaceById(placeId);

        if (p != nullptr) {
            favPlaces[favCount++] = placeId;

            if (!silent) {
                cout << "Place added to favorites: " << p->getName() << endl;
            }

        } else {
            if (!silent) cout << "Place not found!" << endl;
        }

    } else {
        if (!silent) cout << "Favorites list is full!" << endl;
    }
}

void Tourist::addVisit(int placeId) {
    visitedPlaces.push(placeId);
    totalVisits++;
}

void Tourist::displayFavorites(SystemManager* system) {
    if (favCount == 0) {
        cout << "\n You have no favorite places yet.\n";
        return;
    }

    cout << "\n         Favorite Places               \n";
    for (int i = 0; i < favCount; i++) {
        int id = favPlaces[i];
        cout << "   " << system->getPlaceNameById(id) << "\n";
    }
    cout << "                                               \n";
}

void Tourist::displayVisitHistory() {
    if (visitedPlaces.isEmpty()) {
        cout << "\nNo visit history found.\n";
        return;
    }

    cout << "\n      Visit History (Recent First)     \n";

    Stack<int> temp;

    while (!visitedPlaces.isEmpty()) {
        int placeId = visitedPlaces.pop();
        cout << "Place ID: " << placeId << "\n";
        temp.push(placeId);
    }

    while (!temp.isEmpty()) {
        visitedPlaces.push(temp.pop());
    }

    cout << "\n";
}
