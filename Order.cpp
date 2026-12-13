#include "Order.h"
#include <iomanip>

Order::Order() {
}

Order::Order(const string& orderId, const string& customerId, const string& serviceId,
             const string& serviceName, const string& vehicleReg, const string& vehicleModel) {
    this->orderId = orderId;
    this->customerId = customerId;
    this->serviceId = serviceId;
    this->serviceName = serviceName;
    this->vehicleReg = vehicleReg;
    this->vehicleModel = vehicleModel;
}

string Order::getId() const {
    return orderId;
}

string Order::getCustomerId() const {
    return customerId;
}

string Order::getServiceId() const {
    return serviceId;
}

string Order::getServiceName() const {
    return serviceName;
}

string Order::getVehicleReg() const {
    return vehicleReg;
}

string Order::getVehicleModel() const {
    return vehicleModel;
}

void Order::addItem(const OrderItem& item) {
    items.insertLast(item);
}

OrderItem* Order::findItem(const string& productId) {
    return items.findById(productId);
}

LinkedList<OrderItem>& Order::getItems() {
    return items;
}

double Order::getTotal() {
    double total = 0;
    Node<OrderItem>* temp = items.getHead();
    while (temp != nullptr) {
        total += temp -> data.getLineTotal();
        temp = temp -> next;
    }
    return total;
}

void Order::displayReceipt() {
    cout << fixed << setprecision(2);
    cout << "----------------------------------------" << endl;
    cout << "Order ID: " << orderId << endl;
    cout << "Customer ID: " << customerId << endl;
    cout << "Service: " << serviceName << " (" << serviceId << ")" << endl;
    cout << "Vehicle: " << vehicleModel << " - " << vehicleReg << endl;
    cout << "Items:" << endl;
    Node<OrderItem>* temp = items.getHead();
    while (temp != nullptr) {
        temp -> data.display();
        temp = temp -> next;
    }
    cout << "Total: " << getTotal() << " EGP" << endl;
    cout << "----------------------------------------" << endl;
}

string Order::toLine() {
    string itemsText;
    Node<OrderItem>* temp = items.getHead();
    while (temp != nullptr) {
        if (temp != items.getHead())
            itemsText += ";";
        itemsText += temp -> data.toText();
        temp = temp -> next;
    }
    return orderId + "|" + customerId + "|" + serviceId + "|" + serviceName + "|" + vehicleReg + "|" + vehicleModel + "|" + itemsText;
}

Order Order::fromLine(const string& line) {
    int cnt = 0;
    Order o;
    string itemsText;
    for (int i=0; i < line.size() ;i++ ) {
        if (line[i] == '|')
            cnt++;
        if (line[i] != '|' && cnt == 0) {
            o.orderId += line[i];
        }
        if (line[i] != '|' && cnt == 1) {
            o.customerId += line[i];
        }
        if (line[i] != '|' && cnt == 2) {
            o.serviceId += line[i];
        }
        if (line[i] != '|' && cnt == 3) {
            o.serviceName += line[i];
        }
        if (line[i] != '|' && cnt == 4) {
            o.vehicleReg += line[i];
        }
        if (line[i] != '|' && cnt == 5) {
            o.vehicleModel += line[i];
        }
        if (line[i] != '|' && cnt == 6) {
            itemsText += line[i];
        }
    }

    string itemText;
    for (int i=0; i < itemsText.size() ;i++ ) {
        if (itemsText[i] == ';') {
            if (itemText != "")
                o.addItem(OrderItem::fromText(itemText));
            itemText = "";
        }
        else {
            itemText += itemsText[i];
        }
    }
    if (itemText != "")
        o.addItem(OrderItem::fromText(itemText));

    return o;
}
