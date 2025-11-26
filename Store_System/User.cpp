#include "User.h"

User::User()
    : username(""), password(""), role("user")
{
}

User::User(const string& username, const string& password, const string& role)
    : username(username), password(password), role(role)
{
}

User::User(const User& other)
    : username(other.username), password(other.password), role(other.role)
{
}

User::User(User&& other) noexcept
    : username(move(other.username)), password(move(other.password)), role(move(other.role))
{
    other.username = "";
    other.password = "";
    other.role = "user";
}

User& User::operator=(const User& other)
{
    if (this != &other) {
        username = other.username;
        password = other.password;
        role = other.role;
    }
    return *this;
}

User::~User()
{
    cout << "Деструктор User: видалено користувача '" << username << "'" << endl;
}

bool User::authenticate(const string& inputPassword) const
{
    return password == inputPassword;
}