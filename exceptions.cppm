module;
#include <string>

export module exceptions;

export class StockException
{
private:
    std::string message;
public:
    StockException(const std::string& msg) : message(msg) {}
    std::string getMessage() const { return message; }
};

export class OutOfStockException : public StockException
{
public:
    OutOfStockException() : StockException("Not enough stock to complete this sale.") {}
};

export class ItemNotFoundException : public StockException
{
public:
    ItemNotFoundException() : StockException("Item not found.") {}
};

export class FileException : public StockException
{
public:
    FileException() : StockException("Could not read or write the file.") {}
};

export class LoginException : public StockException
{
public:
    LoginException() : StockException("Wrong username or password.") {}
};