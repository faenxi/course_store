#include "FoodProduct.h"
#include <iostream>

FoodProduct::FoodProduct()
    : AbstractProduct(), expirationDate(""), category("")
{
}

FoodProduct::FoodProduct(int id, const string& name, const string& unit,
    double price, int quantity, const string& restockDate,
    const string& expirationDate, const string& category)
    : AbstractProduct(id, name, unit, price, quantity, restockDate),
    expirationDate(expirationDate), category(category)
{
}

FoodProduct::FoodProduct(const FoodProduct& other)
    : AbstractProduct(other), expirationDate(other.expirationDate), category(other.category)
{
}

FoodProduct::FoodProduct(FoodProduct&& other) noexcept
    : AbstractProduct(move(other)), expirationDate(move(other.expirationDate)),
    category(move(other.category))
{
}

FoodProduct& FoodProduct::operator=(const FoodProduct& other)
{
    if (this != &other) {
        AbstractProduct::operator=(other);
        expirationDate = other.expirationDate;
        category = other.category;
    }
    return *this;
}

FoodProduct::~FoodProduct()
{
    cout << "Деструктор FoodProduct: видалено харчовий товар '" << getName() << "'" << endl;
}

double FoodProduct::calculateTotalValue() const
{
    return getPrice() * getQuantity();
}

string FoodProduct::getProductType() const
{
    return "Food";
}

void FoodProduct::updateQuantity(int amount)
{
    int newQuantity = getQuantity() + amount;
    if (newQuantity < 0) newQuantity = 0;
    setQuantity(newQuantity);
}

void FoodProduct::print() const
{
    cout << "ID: " << getId() << " | Назва: " << getName()
        << " | Категорія: " << category << " | Одиниця: " << getUnit()
        << " | Ціна: " << getPrice() << " грн" << " | Кількість: "
        << getQuantity() << " | Термін придатності: " << expirationDate
        << " | Останнє поповнення: " << getLastRestockDate() << endl;
}