#ifndef ABSTRACTPRODUCT_H
#define ABSTRACTPRODUCT_H

#include <string>
#include <iostream>
#include "IPrintable.h"

using namespace std;

// Базовий клас для товарів
class AbstractProduct : public IPrintable
{
private:
    int id;
    string name;
    string unit;
    double price;
    int quantity;
    string lastRestockDate;

public:
    // Конструктори
    AbstractProduct();
    AbstractProduct(int id, const string& name, const string& unit,
        double price, int quantity, const string& date);
    AbstractProduct(const AbstractProduct& other);
    AbstractProduct(AbstractProduct&& other) noexcept;
    virtual ~AbstractProduct();

    // Оператор присвоєння
    AbstractProduct& operator=(const AbstractProduct& other);

    // Віртуальні методи
    virtual double calculateTotalValue() const = 0;
    virtual string getProductType() const = 0;
    virtual void updateQuantity(int amount) = 0;
    virtual void print() const override = 0;

    // Get методи
    int getId() const { return id; }
    string getName() const { return name; }
    string getUnit() const { return unit; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    string getLastRestockDate() const { return lastRestockDate; }

    // Set методи
    void setId(int newId) { id = newId; }
    void setName(const string& newName) { name = newName; }
    void setUnit(const string& newUnit) { unit = newUnit; }
    void setPrice(double newPrice) { price = newPrice; }
    void setQuantity(int newQuantity) { quantity = newQuantity; }
    void setLastRestockDate(const string& date) { lastRestockDate = date; }
};

#endif