module;
#include <string>

export module user;

export class User
{
private:
    std::string username;
    std::string password;
    std::string role;
public:
    User(const std::string& u, const std::string& p, const std::string& r)
        : username(u), password(p), role(r) {}

    std::string getUsername() const { return username; }
    std::string getRole() const { return role; }
    bool checkPassword(const std::string& p) const { return password == p; }
    bool isOwner() const { return role == "owner"; }
};