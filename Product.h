#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>
using namespace std;

enum class ProductType { SERVICE, PART };

class Product {
private:
    string id;
    string name;
    ProductType type;
    double price;
    int stock;

public:
    Product();
    Product(const string& id, const string& name, ProductType type, double price, int stock);

    string getId() const;
    string getName() const;
    ProductType getType() const;
    double getPrice() const;
    int getStock() const;

    void setName(const string& name);
    void setType(ProductType type);
    void setPrice(double price);
    void setStock(int stock);

    bool isService() const;
    void display() const;

    string toLine() const;
    static Product fromLine(const string& line);
};

#endif
