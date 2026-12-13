module;
#include <string>

export module item;
import exceptions;

export class Item
{
private:
    std::string name;
    std::string brand;
    double price;
    int quantity;
    int lowStockLevel;
public:
    Item(const std::string& n, const std::string& b, double p, int q, int low)
        : name(n), brand(b), price(p), quantity(q), lowStockLevel(low) {}

    std::string getName() const { return name; }
    std::string getBrand() const { return brand; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    int getLowStockLevel() const { return lowStockLevel; }

    void sell(int amount)
    {
        if (amount > quantity)
            throw OutOfStockException();
        quantity -= amount;
    }

    bool isLowStock() const { return quantity <= lowStockLevel; }
};