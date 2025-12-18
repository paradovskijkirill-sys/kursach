#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QList>
#include <QDate>
#include <QFormLayout>      // Для QFormLayout
#include <QSpinBox>         // Для QSpinBox
#include <QDoubleSpinBox>   // Для QDoubleSpinBox
#include <QDateEdit>        // Для QDateEdit
#include <QDialog>          // Для QDialog
#include <QDialogButtonBox> // Для QDialogButtonBox
#include "toolsdialog.h"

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
    ~MainWindow();

private slots:
    // Меню "Файл"
    void on_actionSave_triggered();
    void on_actionExport_triggered();
    void on_actionExit_triggered();

    // Меню "Клиенты"
    void on_actionAddClient_triggered();
    void on_actionEditClient_triggered();
    void on_actionDeleteClient_triggered();

    // Меню "Заказы"
    void on_actionAddOrder_triggered();
    void on_actionEditOrder_triggered();

    // Меню "Инструменты" - 3 ДОПОЛНИТЕЛЬНЫЕ ФУНКЦИИ
    void on_actionSearch_triggered();        // 1. Поиск с фильтрами
    void on_actionHistory_triggered();       // 2. История изменений
    void on_actionExportReport_triggered();  // 3. Экспорт отчетов
    void on_actionTools_triggered();

    // Поиск при вводе текста
    void on_searchText_textChanged();

private:
    Ui::MainWindow *ui;

    ToolsDialog *toolsDialog;

    // Вспомогательные методы
    void setupTables();
    void setupConnections();
    void addSampleData();
    void updateStatistics();
    void addClient(const QString &name, const QString &phone,
                   const QString &email, const QString &city, const QString &notes = "");
    void addOrder(const QString &client, const QString &product,
                  int quantity, double price, const QString &status, const QString &date);


    // Дополнительные функции
    void setupSearchPanel();          // Панель поиска
    void setupHistorySystem();        // Система истории
    void setupExportSystem();         // Система экспорта

    // Данные
    struct Client {
        int id;
        QString name;
        QString phone;
        QString email;
        QString city;
        QString notes;
        QDate regDate;
    };

    struct Order {
        int id;
        int clientId;
        QString product;
        int quantity;
        double price;
        QString status;
        QDate orderDate;
    };

    QList<Client> clients;
    QList<Order> orders;
    QStringList historyLog;
    int nextClientId = 1;
    int nextOrderId = 1;

    // Для поиска
    enum SearchMode { SearchByName, SearchByPhone, SearchByCity };
    SearchMode currentSearchMode = SearchByName;
};

#endif // MAINWINDOW_H
