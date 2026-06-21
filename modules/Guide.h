#ifndef GUIDE_H
#define GUIDE_H

#include "User.h"
#include <string>
using namespace std;

class Guide : public User {
private:
    string specialization;
    bool availability;       
    int toursAssigned;

public:
    Guide();
    Guide(int i, string u, string p, string e, string s);

    void displayInfo() override;

    void assignTour() { 
        toursAssigned++; 
    }

    int getToursAssigned() { 
        return toursAssigned; 
    }

    void setAvailability(bool a) { 
        availability = a; 
    }

    bool getAvailability() const { 
        return availability; 
    }

    void setSpecialization(const string& s) { 
        specialization = s; 
    }

    string getSpecialization() const { 
        return specialization; 
    }

};

#endif
