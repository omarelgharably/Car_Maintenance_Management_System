#include "Admin.h"

Admin::Admin() {
}

Admin::Admin(const string& id, const string& username, const string& password) {
    this -> id = id;
    this -> username = username;
    this -> password = password;
}

string Admin::getId() const {
    return id;
}

string Admin::getUsername() const {
    return username;
}

bool Admin::checkPassword(const string& password) const {
    return this-> password == password;
}

string Admin::toLine() const {
    return id + "|" + username + "|" + password;
}

Admin Admin::fromLine(const string& line) {
    int cnt = 0;
    Admin a;
    for (int i=0; i < line.size() ;i++ ) {
        if (line[i] == '|')
            cnt++;
        if (line[i] != '|' && cnt == 0) {
            a.id += line[i];
        }
        if (line[i] != '|' && cnt == 1) {
            a.username += line[i];
        }
        if (line[i] != '|' && cnt == 2) {
            a.password += line[i];
        }
    }
    return a;
}
