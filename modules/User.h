#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
protected:
    int id;
    string role;
    string username;
    string password;
    string email;
    string status;
    static int totalUsers;
public:
    User();
    User(int i, string r, string u, string p, string e);
    virtual ~User() {}
    virtual void displayInfo();
    int getId() { 
        return id; 
    }

    string getRole() { 
        return role; 
    }

    string getUsername() { 
        return username; 
    }
    
    string getPassword() { 
        return password; 
    }
    
    string getEmail() { 
        return email; 
    }
    
    void setEmail(string e) { 
        email = e; 
    }
    
    void setPassword(string p) { 
        password = p; 
    }
    
    static int getTotalUsers() { 
        return totalUsers; 
    }
    
    static void incrementUsers() { 
        totalUsers++; 
    }
};

#endif
