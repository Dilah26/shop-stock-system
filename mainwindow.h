#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void setOwner(bool owner);
    ~MainWindow() override;

private slots:
    void onAddButtonClicked();

    void onSellButtonClicked();

    void onDeleteButtonClicked();

    void onSaveButtonClicked();

    void onEditButtonClicked();

    void onReportButtonClicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
