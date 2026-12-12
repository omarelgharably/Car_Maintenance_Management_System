#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <fstream>
#include "LinkedList.h"
#include "Product.h"
#include "Customer.h"
#include "Admin.h"
#include "Order.h"
using namespace std;

class FileManager {
private:
    string productsFile;
    string customersFile;
    string adminsFile;
    string ordersFile;

public:
    FileManager();

    void loadProducts(LinkedList<Product>& products);
    void saveProducts(LinkedList<Product>& products);

    void loadCustomers(LinkedList<Customer>& customers);
    void saveCustomers(LinkedList<Customer>& customers);

    void loadAdmins(LinkedList<Admin>& admins);
    void saveAdmins(LinkedList<Admin>& admins);

    void loadOrders(LinkedList<Order>& orders);
    void saveOrders(LinkedList<Order>& orders);
};

#endif
