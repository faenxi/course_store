// DatabaseManager.h
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <vector>
#include <memory>
#include "AbstractProduct.h"
#include "FoodProduct.h"
#include "NonFoodProduct.h"
#include "User.h"
#include "Constants.h"

using namespace std;

class DatabaseManager
{
private:
    vector<unique_ptr<AbstractProduct>> products;
    vector<User> users;
    int nextProductId;

public:
    DatabaseManager();
    DatabaseManager(const DatabaseManager& other);
    DatabaseManager(DatabaseManager&& other) noexcept;
    ~DatabaseManager();

    // Основні методи
    User* authenticateUser(const string& username, const string& password);
    void addUser(const string& username, const string& password, const string& role = "user");
    void removeUser(const string& username);
    void viewUsers() const;

    void addProduct(unique_ptr<AbstractProduct> product);
    void removeProduct(int id);
    void editProduct(int id);
    void viewProducts() const;
    void searchProducts() const;
    void sortProducts();
    void filterProducts() const;

    void processSale();
    void generateReports() const;

    void manageProducts();
    void manageUsers();
    void showHelp() const;

    void loadUsersFromFile();
    void loadProductsFromFile();
    void saveUsersToFile() const;
    void saveProductsToFile() const;
    void saveAllData();

    // Публічні методи для додавання товарів
    void addFoodProduct();
    void addNonFoodProduct();

private:
    int getNextProductId();
    AbstractProduct* findProductById(int id);
    bool validateProductData(const string& name, double price, int quantity) const;
};

#endif