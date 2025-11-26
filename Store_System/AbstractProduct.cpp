#include "AbstractProduct.h"

AbstractProduct::AbstractProduct()
    : id(0), name(""), unit(""), price(0.0), quantity(0), lastRestockDate("")
{
}

AbstractProduct::AbstractProduct(int id, const string& name, const string& unit,
    double price, int quantity, const string& date)
    : id(id), name(name), unit(unit), price(price), quantity(quantity), lastRestockDate(date)
{
}

AbstractProduct::AbstractProduct(const AbstractProduct& other)
    : id(other.id), name(other.name), unit(other.unit), price(other.price),
    quantity(other.quantity), lastRestockDate(other.lastRestockDate)
{
}

AbstractProduct::AbstractProduct(AbstractProduct&& other) noexcept
    : id(other.id), name(move(other.name)), unit(move(other.unit)), price(other.price),
    quantity(other.quantity), lastRestockDate(move(other.lastRestockDate))
{
    other.id = 0;
    other.price = 0.0;
    other.quantity = 0;
}

AbstractProduct& AbstractProduct::operator=(const AbstractProduct& other)
{
    if (this != &other) {
        id = other.id;
        name = other.name;
        unit = other.unit;
        price = other.price;
        quantity = other.quantity;
        lastRestockDate = other.lastRestockDate;
    }
    return *this;
}

AbstractProduct::~AbstractProduct()
{
    cout << "Деструктор AbstractProduct: видалено товар '" << name << "'" << endl;
}