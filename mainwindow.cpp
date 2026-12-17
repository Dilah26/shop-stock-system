#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPixmap>
#include <QPainter>
#include <QColor>
#include <QGraphicsDropShadowEffect>


import item;
import exceptions;
import inventory;
import sale;

Inventory shopInventory;
SalesLog salesLog;


#include <QTableWidget>
#include <QString>

void refreshTable(QTableWidget* table, const Inventory& inv)
{
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Name", "Brand", "Price", "Quantity", "Low level"});
    table->setRowCount(inv.getCount());
    for (int i = 0; i < inv.getCount(); i++)
    {
        const Item& item = inv.getItemAt(i);
        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(item.getName())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(item.getBrand())));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(item.getPrice())));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(item.getQuantity())));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(item.getLowStockLevel())));
        if (item.isLowStock())
        {
            for (int col = 0; col < 5; col++){
                table->item(i, col)->setBackground(QColor(255, 200, 200));
                table->item(i, col)->setForeground(Qt::black);
            }
        }
    }
}

static QIcon makeWhiteIcon(const QString &path)
{
    QPixmap pix(path);
    QPainter p(&pix);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.fillRect(pix.rect(), Qt::white);
    p.end();
    return QIcon(pix);
}

static void styleButton(QPushButton *b, const QString &path, const QColor &glow)
{
    b->setIcon(makeWhiteIcon(path));
    QGraphicsDropShadowEffect *fx = new QGraphicsDropShadowEffect(b);
    fx->setBlurRadius(25);
    fx->setOffset(0, 0);
    fx->setColor(glow);
    b->setGraphicsEffect(fx);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->reportButton, &QPushButton::clicked, this, &MainWindow::onReportButtonClicked);
    connect(ui->editButton, &QPushButton::clicked, this, &MainWindow::onEditButtonClicked);
    connect(ui->saveButton, &QPushButton::clicked, this, &MainWindow::onSaveButtonClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteButtonClicked);
    connect(ui->sellButton, &QPushButton::clicked, this, &MainWindow::onSellButtonClicked);
    connect(ui->AddButton, &QPushButton::clicked, this, &MainWindow::onAddButtonClicked);
    ui->itemTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    styleButton(ui->sellButton, ":/icons/cart.png.png", QColor("#5ab0ff"));
    styleButton(ui->AddButton, ":/icons/plus.png.png", QColor("#2fe0c3"));
    styleButton(ui->deleteButton, ":/icons/trash.png.png", QColor("#ff5c7a"));
    styleButton(ui->editButton, ":/icons/edit.png.png", QColor("#ffae4d"));
    styleButton(ui->saveButton, ":/icons/save.png.png", QColor("#3ddc84"));
    styleButton(ui->reportButton, ":/icons/chart.png.png", QColor("#a672ff"));
    try
    {
        shopInventory.loadFromFile("stock.txt");
        salesLog.loadFromFile("sales.txt");
    }
    catch (const FileException&)
    {
        // no saved file yet, start with an empty list
    }
    refreshTable(ui->itemTable, shopInventory);
}

void MainWindow::setOwner(bool owner)
{
    ui->AddButton->setEnabled(owner);
    ui->editButton->setEnabled(owner);
    ui->deleteButton->setEnabled(owner);
    ui->reportButton->setEnabled(owner);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onAddButtonClicked()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Add item", "Name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    QString brand = QInputDialog::getText(this, "Add item", "Brand:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    double price = QInputDialog::getDouble(this, "Add item", "Price:", 0, 0, 1000000000, 2, &ok);
    if (!ok) return;

    int quantity = QInputDialog::getInt(this, "Add item", "Quantity:", 0, 0, 1000000, 1, &ok);
    if (!ok) return;

    int low = QInputDialog::getInt(this, "Add item", "Low stock level:", 5, 0, 1000000, 1, &ok);
    if (!ok) return;

    shopInventory.addItem(Item(name.toStdString(), brand.toStdString(), price, quantity, low));
    refreshTable(ui->itemTable, shopInventory);
}


void MainWindow::onSellButtonClicked()
{
    int row = ui->itemTable->currentRow();
    if (row < 0)
    {
        QMessageBox::information(this, "Sell item", "Please select an item first.");
        return;
    }

    std::string name = ui->itemTable->item(row, 0)->text().toStdString();

    bool ok;
    int amount = QInputDialog::getInt(this, "Sell item", "Amount to sell:", 1, 1, 1000000, 1, &ok);
    if (!ok) return;

    try
    {
        double price = shopInventory.getItemAt(row).getPrice();
        shopInventory.sellItem(name, amount);
        salesLog.addSale(name, amount, price);
        salesLog.saveToFile("sales.txt");
        refreshTable(ui->itemTable, shopInventory);
        shopInventory.saveToFile("stock.txt");
    }
    catch (const OutOfStockException& e)
    {
        QMessageBox::warning(this, "Sell item", QString::fromStdString(e.getMessage()));
    }
    catch (const ItemNotFoundException& e)
    {
        QMessageBox::warning(this, "Sell item", QString::fromStdString(e.getMessage()));
    }
    catch (const StockException& e)
    {
        QMessageBox::warning(this, "Sell item", QString::fromStdString(e.getMessage()));
    }
    catch (...)
    {
        QMessageBox::warning(this, "Sell item", "Something went wrong.");
    }
}


void MainWindow::onDeleteButtonClicked()
{
    int row = ui->itemTable->currentRow();
    if (row < 0)
    {
        QMessageBox::information(this, "Delete item", "Please select an item first.");
        return;
    }

    std::string name = ui->itemTable->item(row, 0)->text().toStdString();

    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete item", "Delete " + QString::fromStdString(name) + "?");
    if (answer != QMessageBox::Yes)
        return;

    try
    {
        shopInventory.removeItem(name);
        refreshTable(ui->itemTable, shopInventory);
    }
    catch (const ItemNotFoundException& e)
    {
        QMessageBox::warning(this, "Delete item", QString::fromStdString(e.getMessage()));
    }
    catch (const StockException& e)
    {
        QMessageBox::warning(this, "Delete item", QString::fromStdString(e.getMessage()));
    }
    catch (...)
    {
        QMessageBox::warning(this, "Delete item", "Something went wrong.");
    }
}


void MainWindow::onSaveButtonClicked()
{
    try
    {
        shopInventory.saveToFile("stock.txt");
        QMessageBox::information(this, "Save", "Stock saved.");
    }
    catch (const FileException& e)
    {
        QMessageBox::warning(this, "Save", QString::fromStdString(e.getMessage()));
    }
    catch (const StockException& e)
    {
        QMessageBox::warning(this, "Save", QString::fromStdString(e.getMessage()));
    }
    catch (...)
    {
        QMessageBox::warning(this, "Save", "Something went wrong.");
    }
}


void MainWindow::onEditButtonClicked()
{
    int row = ui->itemTable->currentRow();
    if (row < 0)
    {
        QMessageBox::information(this, "Edit item", "Please select an item first.");
        return;
    }

    std::string oldName = ui->itemTable->item(row, 0)->text().toStdString();
    const Item& current = shopInventory.getItemAt(row);

    bool ok;
    QString name = QInputDialog::getText(this, "Edit item", "Name:", QLineEdit::Normal,
                                         QString::fromStdString(current.getName()), &ok);
    if (!ok || name.isEmpty()) return;

    QString brand = QInputDialog::getText(this, "Edit item", "Brand:", QLineEdit::Normal,
                                          QString::fromStdString(current.getBrand()), &ok);
    if (!ok) return;

    double price = QInputDialog::getDouble(this, "Edit item", "Price:", current.getPrice(),
                                           0, 1000000000, 2, &ok);
    if (!ok) return;

    int quantity = QInputDialog::getInt(this, "Edit item", "Quantity:", current.getQuantity(),
                                        0, 1000000, 1, &ok);
    if (!ok) return;

    int low = QInputDialog::getInt(this, "Edit item", "Low stock level:", current.getLowStockLevel(),
                                   0, 1000000, 1, &ok);
    if (!ok) return;

    try
    {
        shopInventory.editItem(oldName, Item(name.toStdString(), brand.toStdString(),
                                             price, quantity, low));
        refreshTable(ui->itemTable, shopInventory);
        shopInventory.saveToFile("stock.txt");
    }
    catch (const ItemNotFoundException& e)
    {
        QMessageBox::warning(this, "Edit item", QString::fromStdString(e.getMessage()));
    }
    catch (const StockException& e)
    {
        QMessageBox::warning(this, "Edit item", QString::fromStdString(e.getMessage()));
    }
    catch (...)
    {
        QMessageBox::warning(this, "Edit item", "Something went wrong.");
    }
}


void MainWindow::onReportButtonClicked()
{
    int totalItems = shopInventory.getCount();
    double stockValue = 0;
    QString lowList = "";
    for (int i = 0; i < totalItems; i++)
    {
        Item it = shopInventory.getItemAt(i);
        stockValue += it.getPrice() * it.getQuantity();
        if (it.isLowStock())
            lowList += QString::fromStdString(it.getName()) + "\n";
    }

    QString report = "Items: " + QString::number(totalItems)
                     + "\nStock value: " + QString::number(stockValue)
                     + "\nTotal sales: " + QString::number(salesLog.getTotalSales())
                     + "\n\nLow stock:\n" + lowList;
    QMessageBox::information(this, "Report", report);
}

