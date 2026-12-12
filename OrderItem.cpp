#include "OrderItem.h"

OrderItem::OrderItem() {
}

OrderItem::OrderItem(const string& productId, const string& productName, int qty, double unitPrice) {
}

string OrderItem::getId() const {
    return "";
}

string OrderItem::getProductName() const {
    return "";
}

int OrderItem::getQty() const {
    return 0;
}

double OrderItem::getUnitPrice() const {
    return 0;
}

int OrderItem::getReturnedQty() const {
    return 0;
}

int OrderItem::getReturnableQty() const {
    return 0;
}

bool OrderItem::addReturned(int amount) {
    return false;
}

double OrderItem::getLineTotal() const {
    return 0;
}

void OrderItem::display() const {
}

string OrderItem::toText() const {
    return "";
}

OrderItem OrderItem::fromText(const string& text) {
    return OrderItem();
}
