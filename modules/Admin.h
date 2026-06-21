#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

class Admin : public User {
public:
    Admin();
    Admin(int i, string u, string p, string e);
    void displayInfo() override;
};

#endif
