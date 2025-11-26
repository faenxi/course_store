#ifndef FOODPRODUCT_H
#define FOODPRODUCT_H

#include "AbstractProduct.h"

// Клас для харчових товарів
class FoodProduct : public AbstractProduct
{
private:
    string expirationDate;
    string category;

public:
    // Конструктори
    FoodProduct();
    FoodProduct(int id, const string& name, const string& unit,
        double price, int quantity, const string& restockDate,
        const string& expirationDate, const string& category);
    FoodProduct(const FoodProduct& other);
    FoodProduct(FoodProduct&& other) noexcept;
    ~FoodProduct() override;

    // Оператор присвоєння
    FoodProduct& operator=(const FoodProduct& other);

    // Методи
    double calculateTotalValue() const override;
    string getProductType() const override;
    void updateQuantity(int amount) override;
    void print() const override;

    // Get методи
    string getExpirationDate() const { return expirationDate; }
    string getCategory() const { return category; }

    // Set методи
    void setExpirationDate(const string& date) { expirationDate = date; }
    void setCategory(const string& cat) { category = cat; }
};

#endif