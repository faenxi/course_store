#ifndef NONFOODPRODUCT_H
#define NONFOODPRODUCT_H

#include "AbstractProduct.h"

// Клас для нехарчових товарів
class NonFoodProduct : public AbstractProduct
{
private:
    int warrantyPeriod;
    string manufacturer;
    string material;

public:
    // Конструктори
    NonFoodProduct();
    NonFoodProduct(int id, const string& name, const string& unit,
        double price, int quantity, const string& restockDate,
        int warrantyPeriod, const string& manufacturer,
        const string& material);
    NonFoodProduct(const NonFoodProduct& other);
    NonFoodProduct(NonFoodProduct&& other) noexcept;
    ~NonFoodProduct() override;

    // Оператор присвоєння
    NonFoodProduct& operator=(const NonFoodProduct& other);

    // Методи
    double calculateTotalValue() const override;
    string getProductType() const override;
    void updateQuantity(int amount) override;
    void print() const override;

    // Get методи
    int getWarrantyPeriod() const { return warrantyPeriod; }
    string getManufacturer() const { return manufacturer; }
    string getMaterial() const { return material; }

    // Set методи
    void setWarrantyPeriod(int period) { warrantyPeriod = period; }
    void setManufacturer(const string& manuf) { manufacturer = manuf; }
    void setMaterial(const string& mat) { material = mat; }
};

#endif