// main.cpp
#include <iostream>
#include <memory>
#include "DatabaseManager.h"
#include "User.h"
#include "Constants.h"

using namespace std;

#ifdef _WIN32
#include <windows.h>
#endif

// Глобальна змінна для контролю виходу з програми
bool shouldExit = false;

// Функція для налаштування консолі
void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif
}

// Функції для відображення меню
void showAdminMenu() {
    cout << ADMIN_MENU_TITLE << endl;
    cout << "1. Управління товарами" << endl;
    cout << "2. Управління користувачами" << endl;
    cout << "3. Звітність" << endl;
    cout << "4. Допомога" << endl;
    cout << "0. Вихід" << endl;
    cout << "Вибір: ";
}

void showManagerMenu() {
    cout << MANAGER_MENU_TITLE << endl;
    cout << "1. Управління товарами" << endl;
    cout << "2. Звітність" << endl;
    cout << "3. Оформлення покупки" << endl;
    cout << "4. Допомога" << endl;
    cout << "0. Вихід" << endl;
    cout << "Вибір: ";
}

void showSellerMenu() {
    cout << SELLER_MENU_TITLE << endl;
    cout << "1. Перегляд товарів" << endl;
    cout << "2. Пошук товарів" << endl;
    cout << "3. Оформлення покупки" << endl;
    cout << "4. Допомога" << endl;
    cout << "0. Вихід" << endl;
    cout << "Вибір: ";
}

void showUserMenu() {
    cout << USER_MENU_TITLE << endl;
    cout << "1. Перегляд товарів" << endl;
    cout << "2. Пошук товарів" << endl;
    cout << "3. Допомога" << endl;
    cout << "0. Вихід" << endl;
    cout << "Вибір: ";
}

// Обробка меню адміністратора
void handleAdminMenu(DatabaseManager& db) {
    int choice;

    do {
        showAdminMenu();
        if (!(cin >> choice)) {
            cout << ERROR_INVALID_CHOICE << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
        case 1: db.manageProducts(); break;
        case 2: db.manageUsers(); break;
        case 3: db.generateReports(); break;
        case 4: db.showHelp(); break;
        case 0:
            db.saveAllData();
            cout << "До побачення!" << endl;
            shouldExit = true;
            return;
        default: cout << ERROR_INVALID_CHOICE << endl;
        }
    } while (true);
}

// Обробка меню менеджера
void handleManagerMenu(DatabaseManager& db) {
    int choice;

    do {
        showManagerMenu();
        if (!(cin >> choice)) {
            cout << ERROR_INVALID_CHOICE << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
        case 1: db.manageProducts(); break;
        case 2: db.generateReports(); break;
        case 3: db.processSale(); break;
        case 4: db.showHelp(); break;
        case 0:
            db.saveAllData();
            cout << "До побачення!" << endl;
            shouldExit = true;
            return;
        default: cout << ERROR_INVALID_CHOICE << endl;
        }
    } while (true);
}

// Обробка меню продавця
void handleSellerMenu(DatabaseManager& db) {
    int choice;

    do {
        showSellerMenu();
        if (!(cin >> choice)) {
            cout << ERROR_INVALID_CHOICE << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
        case 1: db.viewProducts(); break;
        case 2: db.searchProducts(); break;
        case 3: db.processSale(); break;
        case 4: db.showHelp(); break;
        case 0:
            db.saveAllData();
            cout << "До побачення!" << endl;
            shouldExit = true;
            return;
        default: cout << ERROR_INVALID_CHOICE << endl;
        }
    } while (true);
}

// Обробка меню звичайного користувача
void handleUserMenu(DatabaseManager& db) {
    int choice;

    do {
        showUserMenu();
        if (!(cin >> choice)) {
            cout << ERROR_INVALID_CHOICE << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
        case 1: db.viewProducts(); break;
        case 2: db.searchProducts(); break;
        case 3: db.showHelp(); break;
        case 0:
            db.saveAllData();
            cout << "До побачення!" << endl;
            shouldExit = true;
            return;
        default: cout << ERROR_INVALID_CHOICE << endl;
        }
    } while (true);
}

// Головна функція
int main() {
    setupConsole();

    DatabaseManager db;

    try {
        db.loadUsersFromFile();
        db.loadProductsFromFile();
        cout << SUCCESS_DATA_LOADED << endl;
    }
    catch (const exception& e) {
        cout << ERROR_LOADING_DATA << e.what() << endl;
        return 1;
    }

    string username, password;

    cout << APP_TITLE << endl;

    while (true) {
        cout << LOGIN_PROMPT;
        cin >> username;

        if (username == "exit" || username == "quit") {
            cout << "До побачення!" << endl;
            break;
        }

        cout << PASSWORD_PROMPT;
        cin >> password;

        User* user = db.authenticateUser(username, password);
        if (user != nullptr) {
            cout << WELCOME_MSG << username << "! Роль: " << user->getRole() << endl;

            string role = user->getRole();
            if (role == ROLE_ADMIN) {
                handleAdminMenu(db);
            }
            else if (role == ROLE_MANAGER) {
                handleManagerMenu(db);
            }
            else if (role == ROLE_SELLER) {
                handleSellerMenu(db);
            }
            else {
                handleUserMenu(db);
            }

            if (shouldExit) {
                break;
            }
        }
        else {
            cout << INVALID_LOGIN << endl;
        }
    }

    return 0;
}