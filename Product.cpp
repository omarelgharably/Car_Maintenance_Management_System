#include "Product.h"

Product::Product() {
}

Product::Product(const string& id, const string& name, ProductType type, double price, int stock) {
    this->id = id;
    this->name = name;
    this->type = type;
    this->price = price;
    this->stock = stock;
}

string Product::getId() const {
    return id;
}

string Product::getName() const {
    return name;
}

ProductType Product::getType() const {
    return type;
}

double Product::getPrice() const {
    return price;
}

int Product::getStock() const {
    return stock;
}

void Product::setName(const string& name) {
    this-> name = name;
}

void Product::setType(ProductType type) {
    this-> type = type;
}

void Product::setPrice(double price) {
    this-> price = price;
}

void Product::setStock(int stock) {
    this -> stock = stock;
}

bool Product::isService() const {
    return type == ProductType::SERVICE;
}

void Product::display() const {
    cout << "ID: " << this->id << endl;
    cout << "Name: " << this->name << endl;
    if (type == ProductType::SERVICE) {
        cout << "Type: " << "SERVICE" << endl;
    }
    else {
        cout << "Type: " << "PART" << endl;
    }
    cout << "Price: " << this->price << endl;
    cout << "Stock: " << this->stock << endl;
}

string Product::toLine() const {
    string typeText;
    if (type == ProductType::SERVICE)
        typeText = "SERVICE";
    else
        typeText = "PART";

    return id + "|" + name + "|" + typeText + "|" + to_string(price) + "|" + to_string(stock);
}

Product Product::fromLine(const string& line) {
    int cnt = 0;
    Product p;
    string typeText;
    string priceText;
    string stockText;
    for (int i=0; i < line.size() ;i++ ) {
        if (line[i] == '|')
            cnt++;
        if (line[i] != '|' && cnt == 0) {
            p.id += line[i];
        }
        if (line[i] != '|' && cnt == 1) {
            p.name += line[i];
        }
        if (line[i] != '|' && cnt == 2) {
            typeText += line[i];
        }
        if (line[i] != '|' && cnt == 3) {
            priceText += line[i];
        }
        if (line[i] != '|' && cnt == 4) {
            stockText += line[i];
        }
    }
    if (typeText == "SERVICE")
        p.type = ProductType::SERVICE;
    else
        p.type = ProductType::PART;
    p.price = stod(priceText);
    p.stock = stoi(stockText);
    return p;
}