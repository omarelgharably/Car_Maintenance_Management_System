#include "MaintenanceCenter.h"

MaintenanceCenter::MaintenanceCenter() {
    currentCustomer = nullptr;
    currentAdmin = nullptr;
}


void MaintenanceCenter::run() {
    loadAll();
    while (true) {
        cout << "\n===== Car Maintenance Center =====\n"
             << "1. Customer sign in\n2. Register\n3. Admin sign in\n0. Exit\nChoice: ";
        int choice = readInt(0, 3);
        if (choice == 1) {
            signInCustomer();
            if (currentCustomer != nullptr)
                customerMenu();
        } else if (choice == 2) {
            registerCustomer();
        } else if (choice == 3) {
            signInAdmin();
            if (currentAdmin != nullptr)
                adminMenu();
        } else {
            break;
        }
    }
    saveAll();
    cout << "Goodbye!" << endl;
}

void MaintenanceCenter::loadAll() {
    fileManager.loadProducts(products);
    fileManager.loadCustomers(customers);
    fileManager.loadAdmins(admins);
    fileManager.loadOrders(orders);
}

void MaintenanceCenter::saveAll() {
    fileManager.saveProducts(products);
    fileManager.saveCustomers(customers);
    fileManager.saveAdmins(admins);
    fileManager.saveOrders(orders);
}

string MaintenanceCenter::nextProductId() {
    int biggest = 4700;
    Node<Product>* p = products.getHead();
    while (p != nullptr) {
        int number = stoi(p->data.getId().substr(1));  
        if (number > biggest)
            biggest = number;
        p = p->next;
    }
  
    Node<Order>* o = orders.getHead();
    while (o != nullptr) {
        Node<OrderItem>* item = o->data.getItems().getHead();
        while (item != nullptr) {
            int number = stoi(item->data.getId().substr(1));
            if (number > biggest)
                biggest = number;
            item = item->next;
        }
        o = o->next;
    }
    return "P" + to_string(biggest + 1);
}

string MaintenanceCenter::nextCustomerId() {
    int biggest = 4700;
    Node<Customer>* c = customers.getHead();
    while (c != nullptr) {
        int number = stoi(c->data.getId().substr(1));
        if (number > biggest)
            biggest = number;
        c = c->next;
    }
    return "C" + to_string(biggest + 1);
}

string MaintenanceCenter::nextOrderId() {
    int biggest = 4700;
    Node<Order>* o = orders.getHead();
    while (o != nullptr) {
        int number = stoi(o->data.getId().substr(1));
        if (number > biggest)
            biggest = number;
        o = o->next;
    }
    return "O" + to_string(biggest + 1);
}

void MaintenanceCenter::customerMenu() {
    while (currentCustomer != nullptr) {
        cout << "\n----- Customer Menu -----\n"
             << "1. Available products\n2. Book a service\n3. Return a product\n"
             << "4. My receipts\n0. Log out\nChoice: ";
        int choice = readInt(0, 4);
        if (choice == 1)
            displayAvailableProducts();
        else if (choice == 2)
            buyService();
        else if (choice == 3)
            returnItem();
        else if (choice == 4)
            showReceipt();
        else
            logoutCustomer();
    }
}

void MaintenanceCenter::registerCustomer() {
    cout << "Your name: ";
    string name = readNonEmpty();
    cout << "Choose a password: ";
    string password = readNonEmpty();
    string id = nextCustomerId();
    customers.insertLast(Customer(id, name, password));
    saveAll();
    cout << "Registered successfully. Your ID is " << id << endl;
}

void MaintenanceCenter::signInCustomer() {
    cout << "Customer ID: ";
    string id = readNonEmpty();
    cout << "Password: ";
    string password = readNonEmpty();
    Customer* c = customers.findById(id);
    if (c != nullptr && c->checkPassword(password)) {
        currentCustomer = c;
        cout << "Welcome, " << c->getName() << "!" << endl;
    } else {
        cout << "Wrong ID or password." << endl;
    }
}

void MaintenanceCenter::displayAvailableProducts() {
    Node<Product>* p = products.getHead();
    while (p != nullptr) {
        if (p->data.getStock() > 0) {
            cout << "--------------------" << endl;
            p->data.display();
        }
        p = p->next;
    }
}

void MaintenanceCenter::buyService() {
    displayAvailableProducts();

    cout << "\nService ID: ";
    string serviceId = readNonEmpty();
    Product* service = products.findById(serviceId);
    if (service == nullptr || !service->isService()) {
        cout << "There is no service with this ID." << endl;
        return;
    }
    cout << "Quantity: ";
    int qty = readInt(1, 100000);
    if (qty > service->getStock()) {
        cout << "Not enough stock. Available: " << service->getStock() << endl;
        return;
    }

    cout << "Vehicle registration (3-10 characters, with a number): ";
    string reg = readNonEmpty();
    while (!isValidPlate(reg)) {
        cout << "Invalid registration. Try again: ";
        reg = readNonEmpty();
    }
    cout << "Vehicle model: ";
    string model = readNonEmpty();

    Order order(nextOrderId(), currentCustomer->getId(), serviceId,
                service->getName(), reg, model);
    order.addItem(OrderItem(serviceId, service->getName(), qty, service->getPrice()));
    service->setStock(service->getStock() - qty);

    while (true) {
        cout << "Spare part ID (or 0 to finish): ";
        string partId = readNonEmpty();
        if (partId == "0")
            break;
        Product* part = products.findById(partId);
        if (part == nullptr || part->isService()) {
            cout << "There is no spare part with this ID." << endl;
            continue;
        }
        if (order.findItem(partId) != nullptr) {
            cout << "This part is already in the order." << endl;
            continue;
        }
        cout << "Quantity: ";
        int partQty = readInt(1, 100000);
        if (partQty > part->getStock()) {
            cout << "Not enough stock. Available: " << part->getStock() << endl;
            continue;
        }
        order.addItem(OrderItem(partId, part->getName(), partQty, part->getPrice()));
        part->setStock(part->getStock() - partQty);
        cout << "Part added." << endl;
    }

    orders.insertLast(order);
    saveAll();
    cout << "Order saved successfully." << endl;
    order.displayReceipt();
}

void MaintenanceCenter::returnItem() {
    showReceipt();
    cout << "Order ID: ";
    string orderId = readNonEmpty();
    Order* order = orders.findById(orderId);
    if (order == nullptr || order->getCustomerId() != currentCustomer->getId()) {
        cout << "You have no order with this ID." << endl;
        return;
    }
    cout << "Product ID: ";
    string productId = readNonEmpty();
    OrderItem* item = order->findItem(productId);
    if (item == nullptr) {
        cout << "This product is not in that order." << endl;
        return;
    }
    if (item->getReturnableQty() == 0) {
        cout << "This product was already fully returned." << endl;
        return;
    }
    cout << "Quantity to return: ";
    int qty = readInt(1, 100000);
    if (!item->addReturned(qty)) {
        cout << "You can return at most " << item->getReturnableQty() << endl;
        return;
    }
    Product* product = products.findById(productId);
    if (product != nullptr) {
        product->setStock(product->getStock() + qty);
        cout << "Returned. New stock: " << product->getStock() << endl;
    } else {
        cout << "Returned. (This product is no longer in the catalogue.)" << endl;
    }
    saveAll();
}

void MaintenanceCenter::showReceipt() {
    bool found = false;
    Node<Order>* o = orders.getHead();
    while (o != nullptr) {
        if (o->data.getCustomerId() == currentCustomer->getId()) {
            o->data.displayReceipt();
            found = true;
        }
        o = o->next;
    }
    if (!found)
        cout << "You have no orders yet." << endl;
}

void MaintenanceCenter::logoutCustomer() {
    currentCustomer = nullptr;
    cout << "Logged out." << endl;
}


void MaintenanceCenter::adminMenu() {
    while (currentAdmin != nullptr) {
        cout << "\n----- Admin Menu -----\n"
             << "1. All products\n2. Add product\n3. Adjust product\n4. Delete product\n"
             << "5. Low-stock report\n6. Customer order count\n0. Log out\nChoice: ";
        int choice = readInt(0, 6);
        if (choice == 1)
            displayAllProducts();
        else if (choice == 2)
            addProduct();
        else if (choice == 3)
            adjustProduct();
        else if (choice == 4)
            deleteProduct();
        else if (choice == 5)
            lowStockReport();
        else if (choice == 6)
            customerOrderReport();
        else
            logoutAdmin();
    }
}

void MaintenanceCenter::signInAdmin() {
    cout << "Username: ";
    string username = readNonEmpty();
    cout << "Password: ";
    string password = readNonEmpty();
    Node<Admin>* a = admins.getHead();
    while (a != nullptr) {
        if (a->data.getUsername() == username && a->data.checkPassword(password)) {
            currentAdmin = &a->data;
            cout << "Admin signed in." << endl;
            return;
        }
        a = a->next;
    }
    cout << "Wrong username or password." << endl;
}

void MaintenanceCenter::displayAllProducts() {
    Node<Product>* p = products.getHead();
    while (p != nullptr) {
        cout << "--------------------" << endl;
        p->data.display();
        p = p->next;
    }
}

void MaintenanceCenter::addProduct() {
    cout << "Name: ";
    string name = readNonEmpty();
    cout << "Type (1 = service, 2 = spare part): ";
    ProductType type = ProductType::PART;
    if (readInt(1, 2) == 1)
        type = ProductType::SERVICE;
    cout << "Price: ";
    double price = readDouble(0);
    cout << "Stock: ";
    int stock = readInt(0, 100000);
    string id = nextProductId();
    products.insertLast(Product(id, name, type, price, stock));
    saveAll();
    cout << "Product added with ID " << id << endl;
}

void MaintenanceCenter::adjustProduct() {
    cout << "Product ID: ";
    Product* p = products.findById(readNonEmpty());
    if (p == nullptr) {
        cout << "Product not found." << endl;
        return;
    }
    p->display();
    cout << "New name: ";
    p->setName(readNonEmpty());
    cout << "New price: ";
    p->setPrice(readDouble(0));
    cout << "New stock: ";
    p->setStock(readInt(0, 100000));
    saveAll();
    cout << "Product updated." << endl;
}

void MaintenanceCenter::deleteProduct() {
    cout << "Product ID: ";
    if (products.RemoveById(readNonEmpty())) {
        saveAll();
        cout << "Product deleted." << endl;
    } else {
        cout << "Product not found." << endl;
    }
}

void MaintenanceCenter::lowStockReport() {
    cout << "Show products with stock below: ";
    int limit = readInt(0, 100000);
    bool found = false;
    Node<Product>* p = products.getHead();
    while (p != nullptr) {
        if (p->data.getStock() < limit) {
            cout << "--------------------" << endl;
            p->data.display();
            found = true;
        }
        p = p->next;
    }
    if (!found)
        cout << "No low-stock products." << endl;
}

void MaintenanceCenter::customerOrderReport() {
    cout << "Customer ID: ";
    string id = readNonEmpty();
    if (customers.findById(id) == nullptr) {
        cout << "Customer not found." << endl;
        return;
    }
    int count = 0;
    Node<Order>* o = orders.getHead();
    while (o != nullptr) {
        if (o->data.getCustomerId() == id)
            count++;
        o = o->next;
    }
    cout << id << " has " << count << " order(s)." << endl;
}

void MaintenanceCenter::logoutAdmin() {
    currentAdmin = nullptr;
    cout << "Logged out." << endl;
}
