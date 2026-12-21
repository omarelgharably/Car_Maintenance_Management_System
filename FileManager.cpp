#include "FileManager.h"

FileManager::FileManager() {
    productsFile = "data/products.txt";
    customersFile = "data/customers.txt";
    adminsFile = "data/admins.txt";
    ordersFile = "data/orders.txt";
}


void FileManager::loadProducts(LinkedList<Product>& products) {
    ifstream file(productsFile);
    if (!file) {
        cout << "Could not open " << productsFile << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line != "" && line.back() == '\r')   // remove Windows line ending
            line.pop_back();
        if (line != "")
            products.insertLast(Product::fromLine(line));
    }
}

void FileManager::saveProducts(LinkedList<Product>& products) {
    ofstream file(productsFile);
    if (!file) {
        cout << "Could not save " << productsFile << endl;
        return;
    }
    Node<Product>* temp = products.getHead();
    while (temp != nullptr) {
        file << temp->data.toLine() << endl;
        temp = temp->next;
    }
}


void FileManager::loadCustomers(LinkedList<Customer>& customers) {
    ifstream file(customersFile);
    if (!file) {
        cout << "Could not open " << customersFile << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line != "" && line.back() == '\r')   // remove Windows line ending
            line.pop_back();
        if (line != "")
            customers.insertLast(Customer::fromLine(line));
    }
}

void FileManager::saveCustomers(LinkedList<Customer>& customers) {
    ofstream file(customersFile);
    if (!file) {
        cout << "Could not save " << customersFile << endl;
        return;
    }
    Node<Customer>* temp = customers.getHead();
    while (temp != nullptr) {
        file << temp->data.toLine() << endl;
        temp = temp->next;
    }
}


void FileManager::loadAdmins(LinkedList<Admin>& admins) {
    ifstream file(adminsFile);
    if (!file) {
        cout << "Could not open " << adminsFile << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line != "" && line.back() == '\r')   // remove Windows line ending
            line.pop_back();
        if (line != "")
            admins.insertLast(Admin::fromLine(line));
    }
}

void FileManager::saveAdmins(LinkedList<Admin>& admins) {
    ofstream file(adminsFile);
    if (!file) {
        cout << "Could not save " << adminsFile << endl;
        return;
    }
    Node<Admin>* temp = admins.getHead();
    while (temp != nullptr) {
        file << temp->data.toLine() << endl;
        temp = temp->next;
    }
}

void FileManager::loadOrders(LinkedList<Order>& orders) {
    ifstream file(ordersFile);
    if (!file) {
        cout << "Could not open " << ordersFile << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line != "" && line.back() == '\r')   // remove Windows line ending
            line.pop_back();
        if (line != "")
            orders.insertLast(Order::fromLine(line));
    }
}

void FileManager::saveOrders(LinkedList<Order>& orders) {
    ofstream file(ordersFile);
    if (!file) {
        cout << "Could not save " << ordersFile << endl;
        return;
    }
    Node<Order>* temp = orders.getHead();
    while (temp != nullptr) {
        file << temp->data.toLine() << endl;
        temp = temp->next;
    }
}
