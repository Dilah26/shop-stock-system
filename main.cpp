#include "mainwindow.h"

#include <QApplication>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
import user;
import userlist;
import exceptions;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    UserList users;
    try
    {
        users.loadFromFile("users.txt");
    }
    catch (const StockException& e)
    {
        QMessageBox::critical(nullptr, "Login", QString::fromStdString(e.getMessage()));
        return 1;
    }

    bool loggedIn = false;
    bool isOwner = false;
    while (!loggedIn)
    {
        bool ok;
        QString name = QInputDialog::getText(nullptr, "Login", "Username:",
                                             QLineEdit::Normal, "", &ok);
        if (!ok) return 0;
        QString pass = QInputDialog::getText(nullptr, "Login", "Password:",
                                             QLineEdit::Password, "", &ok);
        if (!ok) return 0;

        try
        {
            User current = users.login(name.toStdString(), pass.toStdString());
            isOwner = current.isOwner();
            loggedIn = true;
        }
        catch (const LoginException& e)
        {
            QMessageBox::warning(nullptr, "Login", QString::fromStdString(e.getMessage()));
        }
    }

    MainWindow w;
    w.setOwner(isOwner);
    w.show();
    return a.exec();
}