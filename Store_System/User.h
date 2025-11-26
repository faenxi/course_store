#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

using namespace std;

// Клас для користувача
class User
{
private:
    string username;
    string password;
    string role;

public:
    // Конструктори
    User();
    User(const string& username, const string& password, const string& role);
    User(const User& other);
    User(User&& other) noexcept;
    ~User();

    // Оператор присвоєння
    User& operator=(const User& other);

    // Методи
    bool authenticate(const string& inputPassword) const;

    // Get методи
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getRole() const { return role; }

    // Set методи
    void setUsername(const string& name) { username = name; }
    void setPassword(const string& pass) { password = pass; }
    void setRole(const string& r) { role = r; }
};

#endif