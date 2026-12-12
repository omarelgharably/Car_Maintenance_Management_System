#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <string>
#include <iostream>
using namespace std;

class OrderItem {
private:
    string productId;
    string productName;
    int qty;
    double unitPrice;
    int returnedQty;

public:
    OrderItem();
    OrderItem(const string& productId, const string& productName, int qty, double unitPrice);

    string getId() const;
    string getProductName() const;
    int getQty() const;
    double getUnitPrice() const;
    int getReturnedQty() const;

    int getReturnableQty() const;
    bool addReturned(int amount);
    double getLineTotal() const;

    void display() const;

    string toText() const;
    static OrderItem fromText(const string& text);
};

#endif
