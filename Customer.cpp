#include "Customer.h"

Customer::Customer() {
}

Customer::Customer(const string& id, const string& name, const string& password) {
    this -> id = id;
    this -> name = name;
    this -> password = password;
}

string Customer::getId() const {
    return id;
}

string Customer::getName() const {
    return name;
}

bool Customer::checkPassword(const string& password) const {
    return this-> password == password;
}

void Customer::display() const {
    cout << "ID: " <<this-> id<<endl;
    cout << "Name: " <<this->name<<endl;
}

string Customer::toLine() const {
    return id + "|" + name + "|" + password;
}

Customer Customer::fromLine(const string& line) {
    int cnt = 0;
    Customer c;
    for (int i=0; i < line.size() ;i++ ) {
        if (line[i] == '|')
            cnt++;
        if (line[i] != '|' && cnt == 0) {
            c.id += line[i];
        }
        if (line[i] != '|' && cnt == 1) {
            c.name += line[i];
        }
        if (line[i] != '|' && cnt == 2) {
            c.password += line[i];
        }
    }
    return c;
}
