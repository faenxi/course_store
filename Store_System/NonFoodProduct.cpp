#include "NonFoodProduct.h"
#include <iostream>

NonFoodProduct::NonFoodProduct()
    : AbstractProduct(), warrantyPeriod(0), manufacturer(""), material("")
{
}

NonFoodProduct::NonFoodProduct(int id, const string& name, const string& unit,
    double price, int quantity, const string& restockDate,
    int warrantyPeriod, const string& manufacturer,
    const string& material)
    : AbstractProduct(id, name, unit, price, quantity, restockDate),
    warrantyPeriod(warrantyPeriod), manufacturer(manufacturer), material(material)
{
}

NonFoodProduct::NonFoodProduct(const NonFoodProduct& other)
    : AbstractProduct(other), warrantyPeriod(other.warrantyPeriod),
    manufacturer(other.manufacturer), material(other.material)
{
}

NonFoodProduct::NonFoodProduct(NonFoodProduct&& other) noexcept
    : AbstractProduct(move(other)), warrantyPeriod(other.warrantyPeriod),
    manufacturer(move(other.manufacturer)), material(move(other.material))
{
    other.warrantyPeriod = 0;
}

NonFoodProduct& NonFoodProduct::operator=(const NonFoodProduct& other)
{
    if (this != &other) {
        AbstractProduct::operator=(other);
        warrantyPeriod = other.warrantyPeriod;
        manufacturer = other.manufacturer;
        material = other.material;
    }
    return *this;
}

NonFoodProduct::~NonFoodProduct()
{
    cout << "Деструктор NonFoodProduct: видалено нехарчовий товар '" << getName() << "'" << endl;
}

double NonFoodProduct::calculateTotalValue() const
{
    return getPrice() * getQuantity();
}

string NonFoodProduct::getProductType() const
{
    return "NonFood";
}

void NonFoodProduct::updateQuantity(int amount)
{
    int newQuantity = getQuantity() + amount;
    if (newQuantity < 0) newQuantity = 0;
    setQuantity(newQuantity);
}

void NonFoodProduct::print() const
{
    cout << "ID: " << getId() << " | Назва: " << getName()
        << " | Виробник: " << manufacturer << " | Одиниця: " << getUnit()
        << " | Ціна: " << getPrice() << " грн" << " | Кількість: "
        << getQuantity() << " | Гарантія: " << warrantyPeriod << " міс."
        << " | Матеріал: " << material
        << " | Останнє поповнення: " << getLastRestockDate() << endl;
}