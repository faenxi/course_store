#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

using namespace std;

// Шляхи до файлів
const string USERS_FILE = "users.txt";
const string PRODUCTS_FILE = "products.csv";

// Тексти для інтерфейсу
const string APP_TITLE = "=== СИСТЕМА УПРАВЛІННЯ МАГАЗИНОМ ===";
const string LOGIN_PROMPT = "Логін: ";
const string PASSWORD_PROMPT = "Пароль: ";
const string WELCOME_MSG = "Вітаємо, ";
const string INVALID_LOGIN = "! Невірний логін або пароль!"; // Видалено емодзі

// Ролі користувачів
const string ROLE_ADMIN = "admin";
const string ROLE_MANAGER = "manager";
const string ROLE_SELLER = "seller";
const string ROLE_USER = "user";

// Тексти меню
const string ADMIN_MENU_TITLE = "=== МЕНЮ АДМІНІСТРАТОРА ===";
const string MANAGER_MENU_TITLE = "=== МЕНЮ МЕНЕДЖЕРА ===";
const string SELLER_MENU_TITLE = "=== МЕНЮ ПРОДАВЦЯ ===";
const string USER_MENU_TITLE = "=== МЕНЮ КОРИСТУВАЧА ===";
const string PRODUCT_MENU_TITLE = "=== УПРАВЛІННЯ ТОВАРАМИ ===";
const string USER_MANAGEMENT_TITLE = "=== УПРАВЛІННЯ КОРИСТУВАЧАМИ ===";

// Повідомлення про помилки
const string ERROR_LOADING_DATA = " Помилка завантаження даних: ";
const string ERROR_INVALID_CHOICE = " Невірний вибір!";
const string ERROR_PRODUCT_NOT_FOUND = " Товар не знайдено!";
const string ERROR_USER_NOT_FOUND = " Користувача не знайдено!";
const string ERROR_INSUFFICIENT_STOCK = " Недостатньо товару на складі!";
const string ERROR_CANNOT_DELETE_ADMIN = " Не можна видалити адміністратора!";
const string ERROR_USER_EXISTS = " Користувач з таким іменем вже існує!";
const string ERROR_SHORT_PASSWORD = " Пароль занадто короткий! Мінімум ";
const string ERROR_EMPTY_NAME = " Назва товару не може бути порожньою!";
const string ERROR_INVALID_PRICE = " Ціна має бути додатним числом!";
const string ERROR_INVALID_QUANTITY = " Кількість не може бути від'ємною!";

// Повідомлення про успіх
const string SUCCESS_DATA_LOADED = " Дані успішно завантажено";
const string SUCCESS_PRODUCT_ADDED = " Товар додано успішно!";
const string SUCCESS_PRODUCT_DELETED = " Товар видалено успішно!";
const string SUCCESS_PRODUCT_UPDATED = " Товар оновлено успішно!";
const string SUCCESS_USER_ADDED = " Користувач успішно доданий!";
const string SUCCESS_USER_DELETED = " Користувача видалено!";
const string SUCCESS_DATA_SAVED = " Всі дані успішно збережено!";

// Інші константи
const int MIN_PASSWORD_LENGTH = 3;
const int MAX_NAME_LENGTH = 100;
const int LOW_STOCK_THRESHOLD = 10;

#endif