#ifndef MAINTENANCECENTER_H
#define MAINTENANCECENTER_H

#include <string>
#include <iostream>
#include "LinkedList.h"
#include "Product.h"
#include "Customer.h"
#include "Admin.h"
#include "Order.h"
#include "FileManager.h"
#include "InputUtils.h"
using namespace std;

class MaintenanceCenter {
private:
    LinkedList<Product> products;
    LinkedList<Customer> customers;
    LinkedList<Admin> admins;
    LinkedList<Order> orders;
    FileManager fileManager;
    Customer* currentCustomer;
    Admin* currentAdmin;

    void loadAll();
    void saveAll();

    string nextProductId();
    string nextCustomerId();
    string nextOrderId();

    void customerMenu();
    void registerCustomer();
    void signInCustomer();
    void displayAvailableProducts();
    void buyService();
    void returnItem();
    void showReceipt();
    void logoutCustomer();

    void adminMenu();
    void signInAdmin();
    void displayAllProducts();
    void addProduct();
    void adjustProduct();
    void deleteProduct();
    void lowStockReport();
    void customerOrderReport();
    void logoutAdmin();

public:
    MaintenanceCenter();
    void run();
};

#endif
