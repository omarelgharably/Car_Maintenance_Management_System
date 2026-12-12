#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <iostream>
#include "LinkedList.h"
#include "OrderItem.h"
using namespace std;

class Order {
private:
    string orderId;
    string customerId;
    string serviceId;
    string serviceName;
    string vehicleReg;
    string vehicleModel;
    LinkedList<OrderItem> items;

public:
    Order();
    Order(const string& orderId, const string& customerId, const string& serviceId,
          const string& serviceName, const string& vehicleReg, const string& vehicleModel);

    string getId() const;
    string getCustomerId() const;
    string getServiceId() const;
    string getServiceName() const;
    string getVehicleReg() const;
    string getVehicleModel() const;

    void addItem(const OrderItem& item);
    OrderItem* findItem(const string& productId);
    LinkedList<OrderItem>& getItems();
    double getTotal();

    void displayReceipt();

    string toLine();
    static Order fromLine(const string& line);
};

#endif
