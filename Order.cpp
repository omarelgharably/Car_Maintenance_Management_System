#include "Order.h"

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
    return customerId;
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
}

OrderItem* Order::findItem(const string& productId) {
    return nullptr;
}

LinkedList<OrderItem>& Order::getItems() {
    return items;
}

double Order::getTotal() {
    return 0;
}

void Order::displayReceipt() {
}

string Order::toLine() {
    return "";
}

Order Order::fromLine(const string& line) {
    return Order();
}
