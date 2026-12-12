#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <iostream>
using namespace std;

class Admin {
private:
    string id;
    string username;
    string password;

public:
    Admin();
    Admin(const string& id, const string& username, const string& password);

    string getId() const;
    string getUsername() const;

    bool checkPassword(const string& password) const;

    string toLine() const;
    static Admin fromLine(const string& line);
};

#endif
