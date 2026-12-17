module;
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <ctime>

export module sale;
import exceptions;

export class Sale
{
private:
    std::string itemName;
    int amount;
    double unitPrice;
    std::string date;
public:
    Sale(const std::string& n, int a, double p, const std::string& d)
        : itemName(n), amount(a), unitPrice(p), date(d) {}

    std::string getItemName() const { return itemName; }
    int getAmount() const { return amount; }
    double getUnitPrice() const { return unitPrice; }
    std::string getDate() const { return date; }
    double getTotal() const { return amount * unitPrice; }
};

export class SalesLog
{
private:
    std::vector<Sale> sales;

    static std::string today()
    {
        std::time_t now = std::time(nullptr);
        char buffer[11];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", std::localtime(&now));
        return std::string(buffer);
    }

public:
    void addSale(const std::string& name, int amount, double price)
    {
        sales.push_back(Sale(name, amount, price, today()));
    }

    void saveToFile(const std::string& filename) const
    {
        std::ofstream file(filename);
        if (!file.is_open())
            throw FileException();
        for (int i = 0; i < static_cast<int>(sales.size()); i++)
        {
            file << sales[i].getItemName() << ","
                 << sales[i].getAmount() << ","
                 << sales[i].getUnitPrice() << ","
                 << sales[i].getDate() << "\n";
        }
    }

    void loadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
            throw FileException();
        sales.clear();
        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty())
                continue;
            std::stringstream ss(line);
            std::string name, amountText, priceText, date;
            std::getline(ss, name, ',');
            std::getline(ss, amountText, ',');
            std::getline(ss, priceText, ',');
            std::getline(ss, date, ',');
            sales.push_back(Sale(name, std::stoi(amountText), std::stod(priceText), date));
        }
    }

    int getCount() const { return static_cast<int>(sales.size()); }
    double getTotalSales() const
    {
        double total = 0;
        for (int i = 0; i < static_cast<int>(sales.size()); i++)
            total += sales[i].getTotal();
        return total;
    }
};