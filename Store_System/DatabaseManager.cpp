// DatabaseManager.cpp
#include "DatabaseManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

DatabaseManager::DatabaseManager() : nextProductId(1) {}

DatabaseManager::DatabaseManager(const DatabaseManager& other)
    : nextProductId(other.nextProductId)
{
    for (const auto& user : other.users) {
        users.push_back(user);
    }
    for (const auto& product : other.products) {
        // Копіювання продуктів (спрощено)
        if (product->getProductType() == "Food") {
            auto foodProduct = dynamic_cast<FoodProduct*>(product.get());
            if (foodProduct) {
                products.push_back(make_unique<FoodProduct>(*foodProduct));
            }
        }
        else {
            auto nonFoodProduct = dynamic_cast<NonFoodProduct*>(product.get());
            if (nonFoodProduct) {
                products.push_back(make_unique<NonFoodProduct>(*nonFoodProduct));
            }
        }
    }
}

DatabaseManager::DatabaseManager(DatabaseManager&& other) noexcept
    : products(move(other.products)), users(move(other.users)), nextProductId(other.nextProductId)
{
    other.nextProductId = 1;
}

DatabaseManager::~DatabaseManager()
{
    cout << "Деструктор DatabaseManager: очищено базу даних" << endl;
}

User* DatabaseManager::authenticateUser(const string& username, const string& password)
{
    for (auto& user : users)
    {
        if (user.getUsername() == username && user.authenticate(password))
        {
            return &user;
        }
    }
    return nullptr;
}

void DatabaseManager::loadUsersFromFile()
{
    ifstream file(USERS_FILE);
    if (!file.is_open())
    {
        users.emplace_back("admin", "admin123", "admin");
        cout << "Створено адміністратора за замовчуванням: admin / admin123" << endl;
        saveUsersToFile();
        return;
    }

    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        string username, password, role;

        if (getline(ss, username, ':') &&
            getline(ss, password, ':') &&
            getline(ss, role, ':')) {

            users.emplace_back(username, password, role);
        }
    }
    file.close();

    bool hasAdmin = false;
    for (const auto& user : users) {
        if (user.getRole() == "admin") {
            hasAdmin = true;
            break;
        }
    }

    if (!hasAdmin) {
        users.emplace_back("admin", "admin123", "admin");
        cout << "Створено адміністратора за замовчуванням: admin / admin123" << endl;
        saveUsersToFile();
    }
}

void DatabaseManager::addUser(const string& username, const string& password, const string& role)
{
    for (const auto& user : users)
    {
        if (user.getUsername() == username)
        {
            cout << ERROR_USER_EXISTS << endl;
            return;
        }
    }

    if (password.length() < MIN_PASSWORD_LENGTH)
    {
        cout << ERROR_SHORT_PASSWORD << MIN_PASSWORD_LENGTH << " символів." << endl;
        return;
    }

    users.emplace_back(username, password, role);
    cout << SUCCESS_USER_ADDED << endl;
    saveUsersToFile();
}

void DatabaseManager::removeUser(const string& username)
{
    if (username == "admin")
    {
        cout << ERROR_CANNOT_DELETE_ADMIN << endl;
        return;
    }

    for (auto it = users.begin(); it != users.end(); ++it)
    {
        if (it->getUsername() == username)
        {
            users.erase(it);
            cout << SUCCESS_USER_DELETED << endl;
            saveUsersToFile();
            return;
        }
    }
    cout << ERROR_USER_NOT_FOUND << endl;
}

void DatabaseManager::viewUsers() const
{
    cout << "\n=== СПИСОК КОРИСТУВАЧІВ ===" << endl;
    if (users.empty())
    {
        cout << "Користувачів не знайдено!" << endl;
        return;
    }

    cout << "------------------------------------" << endl;
    cout << "| Логін             | Роль         |" << endl;
    cout << "|-------------------|---------------" << endl;

    for (const auto& user : users)
    {
        cout << "| " << setw(17) << left << user.getUsername()
            << " | " << setw(12) << left << user.getRole() << " |" << endl;
    }
    cout << "|----------------------------------|" << endl;
}

void DatabaseManager::addProduct(unique_ptr<AbstractProduct> product)
{
    product->setId(getNextProductId());
    products.push_back(move(product));
    cout << SUCCESS_PRODUCT_ADDED << endl;
}

void DatabaseManager::addFoodProduct()
{
    string name, unit, restockDate, expirationDate, category;
    double price;
    int quantity;

    cin.ignore();

    cout << "|--------------------------------------|" << endl;
    cout << "|        ДОДАВАННЯ ХАРЧОВОГО ТОВАРУ    |" << endl;
    cout << "|--------------------------------------|" << endl;

    cout << "Назва товару: ";
    getline(cin, name);

    cout << "Одиниця виміру: ";
    getline(cin, unit);

    cout << "Ціна: ";
    if (!(cin >> price) || price <= 0) {
        cout << " Помилка: Ціна має бути додатним числом!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "Кількість: ";
    if (!(cin >> quantity) || quantity < 0) {
        cout << " Помилка: Кількість не може бути від'ємною!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore();

    cout << "Дата останнього завозу (дд.мм.рррр): ";
    getline(cin, restockDate);

    cout << "Термін придатності (дд.мм.рррр): ";
    getline(cin, expirationDate);

    cout << "Категорія: ";
    getline(cin, category);

    if (!validateProductData(name, price, quantity)) return;

    auto product = make_unique<FoodProduct>(0, name, unit, price, quantity, restockDate, expirationDate, category);
    addProduct(move(product));
}

void DatabaseManager::addNonFoodProduct()
{
    string name, unit, restockDate, manufacturer, material;
    double price;
    int quantity, warrantyPeriod;

    cin.ignore();

    cout << "|--------------------------------------|" << endl;
    cout << "|     ДОДАВАННЯ НЕХАРЧОВОГО ТОВАРУ     |" << endl;
    cout << "|--------------------------------------|" << endl;

    cout << "Назва товару: ";
    getline(cin, name);

    cout << "Одиниця виміру: ";
    getline(cin, unit);

    cout << "Ціна: ";
    if (!(cin >> price) || price <= 0) {
        cout << " Помилка: Ціна має бути додатним числом!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "Кількість: ";
    if (!(cin >> quantity) || quantity < 0) {
        cout << " Помилка: Кількість не може бути від'ємною!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "Гарантія (місяців): ";
    if (!(cin >> warrantyPeriod) || warrantyPeriod < 0) {
        cout << " Помилка: Гарантія не може бути від'ємною!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore();

    cout << "Дата останнього завозу (дд.мм.рррр): ";
    getline(cin, restockDate);

    cout << "Виробник: ";
    getline(cin, manufacturer);

    cout << "Матеріал: ";
    getline(cin, material);

    if (!validateProductData(name, price, quantity)) return;

    auto product = make_unique<NonFoodProduct>(0, name, unit, price, quantity, restockDate, warrantyPeriod, manufacturer, material);
    addProduct(move(product));
}

void DatabaseManager::removeProduct(int id)
{
    for (auto it = products.begin(); it != products.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            products.erase(it);
            cout << SUCCESS_PRODUCT_DELETED << endl;
            return;
        }
    }
    cout << ERROR_PRODUCT_NOT_FOUND << endl;
}

void DatabaseManager::editProduct(int id)
{
    AbstractProduct* product = findProductById(id);
    if (product)
    {
        cout << "|--------------------------------------|" << endl;
        cout << "|           РЕДАГУВАННЯ ТОВАРУ         |" << endl;
        cout << "|--------------------------------------|" << endl;

        cout << "Поточні дані товару:" << endl;
        product->print();
        cout << endl;

        string newName, newUnit, newDate;
        double newPrice;
        int newQuantity;

        cout << "НОВІ ДАНІ:" << endl;
        cin.ignore();

        cout << "Нова назва: ";
        getline(cin, newName);

        cout << "Нова одиниця виміру: ";
        getline(cin, newUnit);

        cout << "Нова ціна: ";
        if (!(cin >> newPrice) || newPrice <= 0) {
            cout << " Помилка: Ціна має бути додатним числом!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        cout << "Нова кількість: ";
        if (!(cin >> newQuantity) || newQuantity < 0) {
            cout << " Помилка: Кількість не може бути від'ємною!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        cin.ignore();
        cout << "Нова дата завозу (дд.мм.рррр): ";
        getline(cin, newDate);

        if (auto foodProduct = dynamic_cast<FoodProduct*>(product)) {
            string newExpDate, newCategory;
            cout << "Новий термін придатності (дд.мм.рррр): ";
            getline(cin, newExpDate);
            cout << "Нова категорія: ";
            getline(cin, newCategory);

            foodProduct->setExpirationDate(newExpDate);
            foodProduct->setCategory(newCategory);
        }
        else if (auto nonFoodProduct = dynamic_cast<NonFoodProduct*>(product)) {
            string newManufacturer, newMaterial;
            int newWarranty;

            cout << "Новий виробник: ";
            getline(cin, newManufacturer);
            cout << "Новий матеріал: ";
            getline(cin, newMaterial);
            cout << "Нова гарантія (місяців): ";
            if (!(cin >> newWarranty) || newWarranty < 0) {
                cout << " Помилка: Гарантія не може бути від'ємною!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                return;
            }
            cin.ignore();

            nonFoodProduct->setManufacturer(newManufacturer);
            nonFoodProduct->setMaterial(newMaterial);
            nonFoodProduct->setWarrantyPeriod(newWarranty);
        }

        if (validateProductData(newName, newPrice, newQuantity))
        {
            product->setName(newName);
            product->setUnit(newUnit);
            product->setPrice(newPrice);
            product->setQuantity(newQuantity);
            product->setLastRestockDate(newDate);
            cout << "Товар успішно оновлено!" << endl;
        }
    }
    else
    {
        cout << ERROR_PRODUCT_NOT_FOUND << endl;
    }
}

void DatabaseManager::viewProducts() const
{
    cout << "\n=== СПИСОК ТОВАРІВ ===" << endl;
    if (products.empty())
    {
        cout << "Товарів не знайдено!" << endl;
        return;
    }

    for (const auto& product : products)
    {
        product->print();
        cout << "------------------------------------------------------------------" << endl;
    }
}

void DatabaseManager::searchProducts() const
{
    string searchTerm;
    cout << "Введіть назву для пошуку: ";
    cin.ignore();
    getline(cin, searchTerm);

    cout << "\n=== РЕЗУЛЬТАТИ ПОШУКУ ===" << endl;
    bool found = false;

    for (const auto& product : products)
    {
        if (product->getName().find(searchTerm) != string::npos)
        {
            product->print();
            cout << "------------------------------------------------------------------" << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << " Товарів не знайдено!" << endl;
    }
}

void DatabaseManager::sortProducts()
{
    int choice;
    cout << "Сортувати за:\n1. Назвою\n2. Ціною\n3. Кількістю\nВибір: ";

    if (!(cin >> choice)) {
        cout << " Помилка: Введіть коректне число!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    if (choice == 1)
    {
        for (size_t i = 0; i < products.size() - 1; i++) {
            for (size_t j = 0; j < products.size() - i - 1; j++) {
                if (products[j]->getName() > products[j + 1]->getName()) {
                    swap(products[j], products[j + 1]);
                }
            }
        }
    }
    else if (choice == 2)
    {
        for (size_t i = 0; i < products.size() - 1; i++) {
            for (size_t j = 0; j < products.size() - i - 1; j++) {
                if (products[j]->getPrice() > products[j + 1]->getPrice()) {
                    swap(products[j], products[j + 1]);
                }
            }
        }
    }
    else if (choice == 3)
    {
        for (size_t i = 0; i < products.size() - 1; i++) {
            for (size_t j = 0; j < products.size() - i - 1; j++) {
                if (products[j]->getQuantity() > products[j + 1]->getQuantity()) {
                    swap(products[j], products[j + 1]);
                }
            }
        }
    }
    else
    {
        cout << "Помилка: Невірний вибір!" << endl;
        return;
    }

    cout << "Товари відсортовано!" << endl;
    viewProducts();
}

void DatabaseManager::filterProducts() const
{
    int minQuantity;
    cout << "Введіть мінімальну кількість: ";

    if (!(cin >> minQuantity)) {
        cout << "Помилка: Введіть коректне число!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "\n=== ТОВАРИ (кількість >= " << minQuantity << ") ===" << endl;
    bool found = false;

    for (const auto& product : products)
    {
        if (product->getQuantity() >= minQuantity)
        {
            product->print();
            cout << "--------------------------------------------------------------------" << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << " Товарів не знайдено!" << endl;
    }
}

void DatabaseManager::processSale()
{
    viewProducts();

    if (products.empty())
    {
        cout << " Немає товарів для продажу!" << endl;
        return;
    }

    int productId, quantity;
    cout << "Введіть ID товару: ";

    if (!(cin >> productId)) {
        cout << "Помилка: Введіть коректний ID!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "Введіть кількість: ";
    if (!(cin >> quantity) || quantity <= 0) {
        cout << "Помилка: Кількість має бути додатним числом!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    AbstractProduct* product = findProductById(productId);
    if (product && product->getQuantity() >= quantity)
    {
        double total = product->getPrice() * quantity;
        product->updateQuantity(-quantity);

        cout << "|------------------------------|" << endl;
        cout << "|            ЧЕК               |" << endl;
        cout << "|                              |" << endl;
        cout << "| Товар: " << setw(19) << left << product->getName() << "|" << endl;
        cout << "| Кількість: " << setw(15) << left << quantity << "|" << endl;
        cout << "| Ціна: " << setw(20) << left << product->getPrice() << " грн|" << endl;
        cout << "| Сума: " << setw(20) << left << total << " грн|" << endl;
        cout << "|------------------------------|" << endl;
    }
    else
    {
        cout << ERROR_INSUFFICIENT_STOCK << endl;
    }
}

void DatabaseManager::generateReports() const
{
    cout << "\n|----------------------------------------|" << endl;
    cout << "|               ЗВІТ                     |" << endl;
    cout << "|----------------------------------------|" << endl;

    double totalValue = 0.0;
    for (const auto& product : products)
    {
        totalValue += product->calculateTotalValue();
    }

    cout << " Кількість товарів: " << products.size() << endl;
    cout << " Загальна вартість: " << totalValue << " грн" << endl;

    cout << "\n ТОВАРИ З МАЛИМИ ЗАПАСАМИ:" << endl;
    bool found = false;
    for (const auto& product : products)
    {
        if (product->getQuantity() < LOW_STOCK_THRESHOLD)
        {
            product->print();
            cout << "---------------------------------------------------------------------" << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "Всі товари в достатній кількості!" << endl;
    }
}

void DatabaseManager::manageProducts()
{
    int choice;

    do
    {
        cout << PRODUCT_MENU_TITLE << endl;
        cout << "1. Додати товар" << endl;
        cout << "2. Видалити товар" << endl;
        cout << "3. Редагувати товар" << endl;
        cout << "4. Перегляд товарів" << endl;
        cout << "5. Пошук" << endl;
        cout << "6. Сортування" << endl;
        cout << "7. Фільтрація" << endl;
        cout << "0. Назад" << endl;
        cout << "Вибір: ";

        if (!(cin >> choice)) {
            cout << "Помилка: Введіть коректне число!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            int type;
            cout << "Тип товару (1 - Їжа, 2 - Неїжа): ";

            if (!(cin >> type)) {
                cout << "Помилка: Введіть коректне число!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }

            if (type == 1) addFoodProduct();
            else if (type == 2) addNonFoodProduct();
            else cout << "Помилка: Невірний тип товару!" << endl;
            break;
        }
        case 2:
        {
            int id;
            cout << "ID товару для видалення: ";

            if (!(cin >> id)) {
                cout << "Помилка: Введіть коректний ID!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }

            removeProduct(id);
            break;
        }
        case 3:
        {
            int id;
            cout << "ID товару для редагування: ";

            if (!(cin >> id)) {
                cout << " Помилка: Введіть коректний ID!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }

            editProduct(id);
            break;
        }
        case 4: viewProducts(); break;
        case 5: searchProducts(); break;
        case 6: sortProducts(); break;
        case 7: filterProducts(); break;
        case 0: break;
        default: cout << " Помилка: Невірний вибір!" << endl;
        }
    } while (choice != 0);
}

void DatabaseManager::manageUsers()
{
    int choice;

    do
    {
        cout << USER_MANAGEMENT_TITLE << endl;
        cout << "1. Перегляд користувачів" << endl;
        cout << "2. Додати користувача" << endl;
        cout << "3. Видалити користувача" << endl;
        cout << "0. Назад" << endl;
        cout << "Вибір: ";

        if (!(cin >> choice)) {
            cout << " Помилка: Введіть коректне число!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1: viewUsers(); break;
        case 2:
        {
            string username, password, role;
            cout << "Логін: ";
            cin >> username;
            cout << "Пароль: ";
            cin >> password;

            cout << "Оберіть роль (1 - Адмін, 2 - Менеджер, 3 - Продавець, 4 - Користувач): ";
            int roleChoice;
            if (!(cin >> roleChoice)) {
                cout << " Помилка: Введіть коректне число!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }

            switch (roleChoice) {
            case 1: role = "admin"; break;
            case 2: role = "manager"; break;
            case 3: role = "seller"; break;
            case 4: role = "user"; break;
            default:
                cout << " Помилка: Невірний вибір ролі!" << endl;
                return;
            }

            addUser(username, password, role);
            break;
        }
        case 3:
        {
            string username;
            cout << "Логін для видалення: ";
            cin >> username;
            removeUser(username);
            break;
        }
        case 0: break;
        default: cout << " Помилка: Невірний вибір!" << endl;
        }
    } while (choice != 0);
}

void DatabaseManager::showHelp() const
{
    cout << "\n|---------------------------------------|" << endl;
    cout << "|             ДОПОМОГА                |" << endl;
    cout << "|_____________________________________|" << endl;

    cout << "\nОСНОВНІ МОЖЛИВОСТІ СИСТЕМИ:" << endl;
    cout << "---------------------------------------" << endl;
    cout << "• Управління товарами - додавання, редагування, видалення" << endl;
    cout << "• Пошук товарів за назвою" << endl;
    cout << "• Сортування за назвою, ціною або кількістю" << endl;
    cout << "• Фільтрація товарів за рівнем запасів" << endl;
    cout << "• Оформлення продажів з автоматичним обліком" << endl;
    cout << "• Генерація звітів про стан інвентарю" << endl;
    cout << "• Управління користувачами з різними ролями" << endl;

    cout << "\nРОЛІ КОРИСТУВАЧІВ:" << endl;
    cout << "---------------------------------------" << endl;
    cout << "• Адміністратор - повний доступ до всіх функцій" << endl;
    cout << "• Менеджер - перегляд, пошук, сортування, продажі" << endl;
    cout << "• Продавець - перегляд товарів та оформлення продажів" << endl;
    cout << "• Користувач - тільки перегляд товарів" << endl;

    cout << "\nПОРАДИ ПО ВИКОРИСТАННЮ:" << endl;
    cout << "---------------------------------------" << endl;
    cout << "• Для додавання товару оберіть тип (їжа/неїжа)" << endl;
    cout << "• При редагуванні можна змінити всі характеристики" << endl;
    cout << "• Для пошуку введіть частину назви товару" << endl;
    cout << "• Система автоматично зберігає дані при виході" << endl;
    cout << "• При помилці введення - з'явиться відповідне повідомлення" << endl;
}

void DatabaseManager::loadProductsFromFile()
{
    ifstream file(PRODUCTS_FILE);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ','))
        {
            tokens.push_back(token);
        }

        if (tokens.size() >= 7)
        {
            int id = stoi(tokens[0]);
            string type = tokens[1];
            string name = tokens[2];
            string unit = tokens[3];
            double price = stod(tokens[4]);
            int quantity = stoi(tokens[5]);
            string date = tokens[6];

            if (type == "Food")
            {
                string expDate = tokens.size() > 7 ? tokens[7] : "";
                string category = tokens.size() > 8 ? tokens[8] : "";
                products.push_back(make_unique<FoodProduct>(id, name, unit, price, quantity, date, expDate, category));
            }
            else
            {
                int warranty = tokens.size() > 7 ? stoi(tokens[7]) : 0;
                string manufacturer = tokens.size() > 8 ? tokens[8] : "";
                string material = tokens.size() > 9 ? tokens[9] : "";
                products.push_back(make_unique<NonFoodProduct>(id, name, unit, price, quantity, date, warranty, manufacturer, material));
            }

            if (id >= nextProductId) nextProductId = id + 1;
        }
    }
    file.close();
}

void DatabaseManager::saveUsersToFile() const
{
    ofstream file(USERS_FILE);
    for (const auto& user : users)
    {
        file << user.getUsername() << ":" << user.getPassword() << ":" << user.getRole() << endl;
    }
    file.close();
}

void DatabaseManager::saveProductsToFile() const
{
    ofstream file(PRODUCTS_FILE);
    for (const auto& product : products)
    {
        file << product->getId() << "," << product->getProductType() << ","
            << product->getName() << "," << product->getUnit() << ","
            << product->getPrice() << "," << product->getQuantity() << ","
            << product->getLastRestockDate();

        if (auto foodProduct = dynamic_cast<FoodProduct*>(product.get()))
        {
            file << "," << foodProduct->getExpirationDate() << "," << foodProduct->getCategory();
        }
        else if (auto nonFoodProduct = dynamic_cast<NonFoodProduct*>(product.get()))
        {
            file << "," << nonFoodProduct->getWarrantyPeriod() << ","
                << nonFoodProduct->getManufacturer() << "," << nonFoodProduct->getMaterial();
        }
        file << endl;
    }
    file.close();
}

void DatabaseManager::saveAllData()
{
    saveUsersToFile();
    saveProductsToFile();
    cout << SUCCESS_DATA_SAVED << endl;
}

int DatabaseManager::getNextProductId()
{
    return nextProductId++;
}

AbstractProduct* DatabaseManager::findProductById(int id)
{
    for (auto& product : products)
    {
        if (product->getId() == id)
        {
            return product.get();
        }
    }
    return nullptr;
}

bool DatabaseManager::validateProductData(const string& name, double price, int quantity) const
{
    if (name.empty())
    {
        cout << ERROR_EMPTY_NAME << endl;
        return false;
    }

    if (price <= 0)
    {
        cout << ERROR_INVALID_PRICE << endl;
        return false;
    }

    if (quantity < 0)
    {
        cout << ERROR_INVALID_QUANTITY << endl;
        return false;
    }

    return true;
}