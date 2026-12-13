#include "OrderItem.h"
#include <iomanip>

OrderItem::OrderItem() {
}

OrderItem::OrderItem(const string& productId, const string& productName, int qty, double unitPrice) {
    this->productId = productId;
    this->productName = productName;
    this->qty = qty;
    this->unitPrice = unitPrice;
    this->returnedQty = 0;
}

string OrderItem::getId() const {
    return productId;
}

string OrderItem::getProductName() const {
    return productName;
}

int OrderItem::getQty() const {
    return qty;
}

double OrderItem::getUnitPrice() const {
    return unitPrice;
}

int OrderItem::getReturnedQty() const {
    return returnedQty;
}

int OrderItem::getReturnableQty() const {
    return qty - returnedQty;
}

bool OrderItem::addReturned(int amount) {
    if (amount >= 1 && amount <= getReturnableQty()) {
        returnedQty += amount;
        return true;
    }
    return false;
}

double OrderItem::getLineTotal() const {
    return (qty-returnedQty)*unitPrice;
}

void OrderItem::display() const {
    cout << fixed << setprecision(2);
    cout << productId << " | " << productName
         << " | Qty: " << qty
         << " | Price: " << unitPrice << " EGP";
    if (returnedQty > 0) {
        cout << " | Returned: " << returnedQty;
    }
    cout << " | Total: " << getLineTotal() << " EGP" << endl;
}

string OrderItem::toText() const {
    return productId + ":" + productName + ":" + to_string(qty) + ":" + to_string(unitPrice) + ":" + to_string(returnedQty);
}

OrderItem OrderItem::fromText(const string& text) {
    int cnt = 0;
    OrderItem item;
    string qtyText;
    string priceText;
    string returnedText;
    for (int i=0; i < text.size() ;i++ ) {
        if (text[i] == ':')
            cnt++;
        if (text[i] != ':' && cnt == 0) {
            item.productId += text[i];
        }
        if (text[i] != ':' && cnt == 1) {
            item.productName += text[i];
        }
        if (text[i] != ':' && cnt == 2) {
            qtyText += text[i];
        }
        if (text[i] != ':' && cnt == 3) {
            priceText += text[i];
        }
        if (text[i] != ':' && cnt == 4) {
            returnedText += text[i];
        }
    }
    item.qty = stoi(qtyText);
    item.unitPrice = stod(priceText);
    item.returnedQty = stoi(returnedText);
    return item;
}
