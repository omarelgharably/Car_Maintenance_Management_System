#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <iostream>
using namespace std;

class Customer {
private:
    string id;
    string name;
    string password;

public:
    Customer();
    Customer(const string& id, const string& name, const string& password);

    string getId() const;
    string getName() const;

    bool checkPassword(const string& password) const;
    void display() const;

    string toLine() const;
    static Customer fromLine(const string& line);
};

#endif
