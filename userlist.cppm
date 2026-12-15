module;
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

export module userlist;
import user;
import exceptions;

export class UserList
{
private:
    std::vector<User> users;
public:
    void loadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
            throw FileException();

        users.clear();
        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty())
                continue;
            std::stringstream ss(line);
            std::string username, password, role;
            std::getline(ss, username, ',');
            std::getline(ss, password, ',');
            std::getline(ss, role, ',');
            users.push_back(User(username, password, role));
        }
    }

    User login(const std::string& username, const std::string& password) const
    {
        for (int i = 0; i < static_cast<int>(users.size()); i++)
        {
            if (users[i].getUsername() == username && users[i].checkPassword(password))
                return users[i];
        }
        throw LoginException();
    }
};