module;
#include <string>
#include <vector>

#include <fstream>
#include <sstream>

export module inventory;
import item;
import exceptions;

export class Inventory
{
private:
    std::vector<Item> items;

    int findIndex(const std::string& name) const
    {
        for (int i = 0; i < static_cast<int>(items.size()); i++)
        {
            if (items[i].getName() == name)
                return i;
        }
        throw ItemNotFoundException();
    }

public:
    void addItem(const Item& item) { items.push_back(item); }

    void removeItem(const std::string& name)
    {
        int index = findIndex(name);
        items.erase(items.begin() + index);
    }

    void editItem(const std::string& name, const Item& newItem)
    {
        int index = findIndex(name);
        items[index] = newItem;
    }

    void sellItem(const std::string& name, int amount)
    {
        int index = findIndex(name);
        items[index].sell(amount);
    }

    void saveToFile(const std::string& filename) const
    {
        std::ofstream file(filename);
        if (!file.is_open())
            throw FileException();

        for (int i = 0; i < static_cast<int>(items.size()); i++)
        {
            file << items[i].getName() << ","
                 << items[i].getBrand() << ","
                 << items[i].getPrice() << ","
                 << items[i].getQuantity() << ","
                 << items[i].getLowStockLevel() << "\n";
        }
    }

    void loadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
            throw FileException();

        items.clear();
        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty())
                continue;
            std::stringstream ss(line);
            std::string name, brand, priceText, quantityText, lowText;
            std::getline(ss, name, ',');
            std::getline(ss, brand, ',');
            std::getline(ss, priceText, ',');
            std::getline(ss, quantityText, ',');
            std::getline(ss, lowText, ',');
            items.push_back(Item(name, brand, std::stod(priceText),
                                 std::stoi(quantityText), std::stoi(lowText)));
        }
    }

    int getCount() const { return static_cast<int>(items.size()); }
    const Item& getItemAt(int index) const { return items[index]; }
};