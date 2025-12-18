#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QDate>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QStringConverter>
#include <QTableWidgetItem>

// ==================== КОНСТРУКТОР И ДЕСТРУКТОР ====================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , toolsDialog(nullptr)
{
    ui->setupUi(this);

    // Настройка интерфейса
    setupTables();
    setupSearchPanel();
    setupConnections();
    addSampleData();
    updateStatistics();

    // СОЗДАЁМ ПРОСТОЙ ДИАЛОГ ИНСТРУМЕНТОВ
    toolsDialog = new ToolsDialog(this);
    connect(toolsDialog, &ToolsDialog::historyRequested,
            this, &MainWindow::on_actionHistory_triggered);
    connect(toolsDialog, &ToolsDialog::exportReportRequested,
            this, &MainWindow::on_actionExportReport_triggered);

    // Начальная запись в историю
    historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                      "Программа запущена");
}

MainWindow::~MainWindow()
{
    delete toolsDialog;
    delete ui;
}

// ==================== НАСТРОЙКА ТАБЛИЦ ====================
void MainWindow::setupTables()
{
    // Таблица клиентов
    QStringList clientHeaders;
    clientHeaders << "ID" << "Имя" << "Телефон" << "Email" << "Город" << "Дата регистрации" << "Примечания";
    ui->tableClients->setColumnCount(clientHeaders.size());
    ui->tableClients->setHorizontalHeaderLabels(clientHeaders);
    ui->tableClients->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tableClients->horizontalHeader()->setStretchLastSection(true);
    ui->tableClients->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableClients->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Таблица заказов
    QStringList orderHeaders;
    orderHeaders << "ID" << "Клиент" << "Товар/Услуга" << "Кол-во" << "Цена" << "Сумма" << "Статус" << "Дата заказа";
    ui->tableOrders->setColumnCount(orderHeaders.size());
    ui->tableOrders->setHorizontalHeaderLabels(orderHeaders);
    ui->tableOrders->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tableOrders->horizontalHeader()->setStretchLastSection(true);
    ui->tableOrders->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableOrders->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Настройка ширины колонок
    ui->tableClients->setColumnWidth(0, 50);
    ui->tableClients->setColumnWidth(1, 150);
    ui->tableClients->setColumnWidth(2, 120);
    ui->tableClients->setColumnWidth(3, 180);
    ui->tableClients->setColumnWidth(4, 100);

    ui->tableOrders->setColumnWidth(0, 50);
    ui->tableOrders->setColumnWidth(1, 150);
    ui->tableOrders->setColumnWidth(2, 180);
    ui->tableOrders->setColumnWidth(3, 60);
    ui->tableOrders->setColumnWidth(4, 80);
    ui->tableOrders->setColumnWidth(5, 90);
    ui->tableOrders->setColumnWidth(6, 100);
}

// ==================== НАСТРОЙКА ПАНЕЛИ ПОИСКА ====================
void MainWindow::setupSearchPanel()
{
    // Создаем панель поиска
    QWidget *searchWidget = new QWidget(ui->centralwidget);
    searchWidget->setObjectName("searchWidget");

    searchWidget->setGeometry(width() - 550, -8, 440, 40);

    QHBoxLayout *searchLayout = new QHBoxLayout(searchWidget);
    searchLayout->setContentsMargins(10, 5, 10, 5); // Внутренние отступы
    searchLayout->setSpacing(10);

    QLabel *searchLabel = new QLabel("🔍 Поиск:", searchWidget);
    searchLabel->setStyleSheet("font-weight: bold; color: #333;");

    QLineEdit *searchLineEdit = new QLineEdit(searchWidget);
    searchLineEdit->setObjectName("searchText");
    searchLineEdit->setPlaceholderText("Поиск...");
    searchLineEdit->setMinimumWidth(200);

    QComboBox *searchComboBox = new QComboBox(searchWidget);
    searchComboBox->addItem("По имени");
    searchComboBox->addItem("По телефону");
    searchComboBox->addItem("По городу");
    searchComboBox->setMaximumWidth(120);

    searchLayout->addWidget(searchLabel);
    searchLayout->addWidget(searchLineEdit);
    searchLayout->addWidget(searchComboBox);

    // Стиль с белым фоном
    searchWidget->setStyleSheet(
        "QWidget#searchWidget {"
        "    background: white;"
        "    border: 1px solid #ddd;"
        "    border-radius: 6px;"
        "}"
        "QLineEdit {"
        "    padding: 5px 8px;"
        "    border: 1px solid #ccc;"
        "    border-radius: 3px;"
        "    font-size: 13px;"
        "}"
        "QComboBox {"
        "    padding: 5px 8px;"
        "    border: 1px solid #ccc;"
        "    border-radius: 3px;"
        "    font-size: 13px;"
        "}"
        "QComboBox::drop-down {"
        "    border: none;"
        "    width: 20px;"
        "}"
        );

    // Подключение сигналов
    connect(searchLineEdit, &QLineEdit::textChanged, this, &MainWindow::on_searchText_textChanged);
    connect(searchComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [this, searchComboBox](int index){
                this->currentSearchMode = static_cast<SearchMode>(index);
                on_searchText_textChanged();
            });
}

// ==================== НАСТРОЙКА ПОДКЛЮЧЕНИЙ ====================
void MainWindow::setupConnections()
{
    // Автоматические подключения уже созданы Qt
}

// ==================== ТЕСТОВЫЕ ДАННЫЕ ====================
void MainWindow::addSampleData()
{
    addClient("Иванов Иван Иванович", "+7 (999) 123-45-67",
              "ivanov@mail.ru", "Москва", "Постоянный клиент, VIP");
    addClient("Петрова Анна Сергеевна", "+7 (888) 987-65-43",
              "petrova@gmail.com", "Санкт-Петербург", "Новый клиент");
    addClient("Сидоров Алексей Петрович", "+7 (777) 555-44-33",
              "sidorov@yandex.ru", "Казань", "Корпоративный заказчик");
    addClient("Козлова Мария Владимировна", "+7 (666) 222-11-00",
              "kozlova@mail.ru", "Новосибирск", "");

    addOrder("Иванов Иван Иванович", "Разработка сайта", 1, 50000.0,
             "В работе", QDate::currentDate().addDays(-5).toString("dd.MM.yyyy"));
    addOrder("Петрова Анна Сергеевна", "Техническая поддержка", 3, 15000.0,
             "Завершен", QDate::currentDate().addDays(-10).toString("dd.MM.yyyy"));
    addOrder("Сидоров Алексей Петрович", "Мобильное приложение", 1, 120000.0,
             "На согласовании", QDate::currentDate().addDays(-2).toString("dd.MM.yyyy"));

    historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                      "Загружены тестовые данные");
}

// ==================== МЕНЮ "ФАЙЛ" ====================
void MainWindow::on_actionSave_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить данные",
                                                    "crm_data.txt", "Текстовые файлы (*.txt)");
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setEncoding(QStringConverter::Utf8);

            out << "=== ДАННЫЕ CRM СИСТЕМЫ ===\n";
            out << "Экспорт от: " << QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss") << "\n\n";

            out << "--- КЛИЕНТЫ ---\n";
            for (const auto &client : clients) {
                out << client.id << " | " << client.name << " | " << client.phone
                    << " | " << client.email << " | " << client.city << "\n";
            }

            out << "\n--- ЗАКАЗЫ ---\n";
            for (const auto &order : orders) {
                out << order.id << " | КлиентID:" << order.clientId << " | " << order.product
                    << " | " << order.quantity << " шт. | " << order.price << " руб. | "
                    << order.status << "\n";
            }

            file.close();
            QMessageBox::information(this, "Сохранение", "Данные успешно сохранены в файл:\n" + fileName);

            historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                              "Данные сохранены в файл: " + fileName);
        }
    }
}

void MainWindow::on_actionExport_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Экспорт в CSV",
                                                    "crm_export.csv", "CSV файлы (*.csv)");
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setEncoding(QStringConverter::Utf8);

            // Добавляем BOM для корректного отображения в Excel
            out << "\uFEFF";  // UTF-8 BOM

            out << "ID,Имя,Телефон,Email,Город,Дата регистрации,Примечания\n";
            for (const auto &client : clients) {
                out << client.id << "," << client.name << "," << client.phone << ","
                    << client.email << "," << client.city << ","
                    << client.regDate.toString("dd.MM.yyyy") << "," << client.notes << "\n";
            }

            out << "\nЗАКАЗЫ\n";
            out << "ID,ID клиента,Товар/Услуга,Количество,Цена,Сумма,Статус,Дата заказа\n";
            for (const auto &order : orders) {
                double total = order.quantity * order.price;
                out << order.id << "," << order.clientId << "," << order.product << ","
                    << order.quantity << "," << order.price << "," << total << ","
                    << order.status << "," << order.orderDate.toString("dd.MM.yyyy") << "\n";
            }

            file.close();
            QMessageBox::information(this, "Экспорт", "Данные экспортированы в CSV файл:\n" + fileName);

            historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                              "Экспорт в CSV: " + fileName);
        }
    }
}

void MainWindow::on_actionExit_triggered()
{
    if (QMessageBox::question(this, "Выход", "Вы уверены, что хотите выйти?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        close();
    }
}

// ==================== МЕНЮ "КЛИЕНТЫ" ====================
void MainWindow::on_actionAddClient_triggered()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Добавить клиента", "ФИО клиента:",
                                         QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    QString phone = QInputDialog::getText(this, "Добавить клиента", "Телефон:",
                                          QLineEdit::Normal, "+7 ", &ok);
    if (!ok) return;

    QString email = QInputDialog::getText(this, "Добавить клиента", "Email (не обязательно):",
                                          QLineEdit::Normal, "", &ok);

    QString city = QInputDialog::getText(this, "Добавить клиента", "Город:",
                                         QLineEdit::Normal, "", &ok);
    if (!ok) return;

    QString notes = QInputDialog::getText(this, "Добавить клиента", "Примечания (не обязательно):",
                                          QLineEdit::Normal, "", &ok);

    addClient(name, phone, email, city, notes);

    historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                      "Добавлен новый клиент: " + name);
    updateStatistics();
}

void MainWindow::on_actionEditClient_triggered()
{
    int row = ui->tableClients->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Редактирование", "Выберите клиента для редактирования");
        return;
    }

    QString currentName = ui->tableClients->item(row, 1)->text();
    QString currentPhone = ui->tableClients->item(row, 2)->text();
    QString currentEmail = ui->tableClients->item(row, 3)->text();
    QString currentCity = ui->tableClients->item(row, 4)->text();
    QString currentNotes = ui->tableClients->item(row, 6)->text();

    QDialog dialog(this);
    dialog.setWindowTitle("Редактирование клиента");
    QFormLayout form(&dialog);

    QLineEdit *nameEdit = new QLineEdit(currentName, &dialog);
    QLineEdit *phoneEdit = new QLineEdit(currentPhone, &dialog);
    QLineEdit *emailEdit = new QLineEdit(currentEmail, &dialog);
    QLineEdit *cityEdit = new QLineEdit(currentCity, &dialog);
    QLineEdit *notesEdit = new QLineEdit(currentNotes, &dialog);

    form.addRow("ФИО:", nameEdit);
    form.addRow("Телефон:", phoneEdit);
    form.addRow("Email:", emailEdit);
    form.addRow("Город:", cityEdit);
    form.addRow("Примечания:", notesEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString newName = nameEdit->text().trimmed();
        QString newPhone = phoneEdit->text().trimmed();
        QString newEmail = emailEdit->text().trimmed();
        QString newCity = cityEdit->text().trimmed();
        QString newNotes = notesEdit->text().trimmed();

        if (newName.isEmpty() || newPhone.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Имя и телефон обязательны!");
            return;
        }

        ui->tableClients->item(row, 1)->setText(newName);
        ui->tableClients->item(row, 2)->setText(newPhone);
        ui->tableClients->item(row, 3)->setText(newEmail);
        ui->tableClients->item(row, 4)->setText(newCity);
        ui->tableClients->item(row, 6)->setText(newNotes);

        int clientId = ui->tableClients->item(row, 0)->text().toInt();
        for (auto &client : clients) {
            if (client.id == clientId) {
                client.name = newName;
                client.phone = newPhone;
                client.email = newEmail;
                client.city = newCity;
                client.notes = newNotes;
                break;
            }
        }

        updateStatistics();

        historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                          "Отредактирован клиент: " + currentName + " → " + newName);
    }
}

void MainWindow::on_actionDeleteClient_triggered()
{
    int row = ui->tableClients->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Удаление", "Выберите клиента для удаления");
        return;
    }

    QString clientName = ui->tableClients->item(row, 1)->text();
    if (QMessageBox::question(this, "Удаление клиента",
                              "Удалить клиента:\n" + clientName + "?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {

        int clientId = ui->tableClients->item(row, 0)->text().toInt();

        ui->tableClients->removeRow(row);

        for (int i = 0; i < clients.size(); i++) {
            if (clients[i].id == clientId) {
                clients.removeAt(i);
                break;
            }
        }

        for (int i = orders.size() - 1; i >= 0; i--) {
            if (orders[i].clientId == clientId) {
                orders.removeAt(i);
            }
        }

        ui->tableOrders->setRowCount(0);
        for (const auto &order : orders) {
            QString clientNameForOrder = "";
            for (const auto &client : clients) {
                if (client.id == order.clientId) {
                    clientNameForOrder = client.name;
                    break;
                }
            }

            int newRow = ui->tableOrders->rowCount();
            ui->tableOrders->insertRow(newRow);

            double total = order.quantity * order.price;

            ui->tableOrders->setItem(newRow, 0, new QTableWidgetItem(QString::number(order.id)));
            ui->tableOrders->setItem(newRow, 1, new QTableWidgetItem(clientNameForOrder));
            ui->tableOrders->setItem(newRow, 2, new QTableWidgetItem(order.product));
            ui->tableOrders->setItem(newRow, 3, new QTableWidgetItem(QString::number(order.quantity)));
            ui->tableOrders->setItem(newRow, 4, new QTableWidgetItem(QString::number(order.price, 'f', 2)));
            ui->tableOrders->setItem(newRow, 5, new QTableWidgetItem(QString::number(total, 'f', 2)));
            ui->tableOrders->setItem(newRow, 6, new QTableWidgetItem(order.status));
            ui->tableOrders->setItem(newRow, 7, new QTableWidgetItem(order.orderDate.toString("dd.MM.yyyy")));
        }

        historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                          "Удален клиент: " + clientName);
        updateStatistics();
    }
}

// ==================== МЕНЮ "ЗАКАЗЫ" ====================
void MainWindow::on_actionAddOrder_triggered()
{
    QStringList clientNames;
    for (const auto &client : clients) {
        clientNames << client.name;
    }

    if (clientNames.isEmpty()) {
        QMessageBox::warning(this, "Новый заказ", "Сначала добавьте клиентов!");
        return;
    }

    bool ok;
    QString clientName = QInputDialog::getItem(this, "Новый заказ", "Выберите клиента:",
                                               clientNames, 0, false, &ok);
    if (!ok) return;

    QString product = QInputDialog::getText(this, "Новый заказ", "Товар или услуга:",
                                            QLineEdit::Normal, "", &ok);
    if (!ok || product.isEmpty()) return;

    int quantity = QInputDialog::getInt(this, "Новый заказ", "Количество:", 1, 1, 1000, 1, &ok);
    if (!ok) return;

    double price = QInputDialog::getDouble(this, "Новый заказ", "Цена за единицу:",
                                           0.0, 0.0, 1000000.0, 2, &ok);
    if (!ok) return;

    QString status = QInputDialog::getItem(this, "Новый заказ", "Статус заказа:",
                                           QStringList() << "Новый" << "В работе" << "На согласовании" << "Завершен" << "Отменен",
                                           0, false, &ok);
    if (!ok) return;

    addOrder(clientName, product, quantity, price, status, QDate::currentDate().toString("dd.MM.yyyy"));

    historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                      "Добавлен новый заказ: " + product + " для " + clientName);
    updateStatistics();
}

// ==================== МЕНЮ "ИНСТРУМЕНТЫ" ====================
void MainWindow::on_actionSearch_triggered()
{
    QMessageBox::information(this, "Поиск с фильтрами",
                             "Панель поиска уже доступна над таблицей клиентов.\n\n"
                             "Используйте текстовое поле для ввода и выпадающий список "
                             "для выбора критерия поиска.");
}

void MainWindow::on_actionHistory_triggered()
{
    QString historyText = "📋 ИСТОРИЯ ИЗМЕНЕНИЙ CRM СИСТЕМЫ\n";
    historyText += QString("=").repeated(50) + "\n\n";

    if (historyLog.isEmpty()) {
        historyText += "История изменений пуста.\n";
    } else {
        for (const QString &record : historyLog) {
            historyText += record + "\n";
        }
    }

    historyText += "\n" + QString("=").repeated(50);
    historyText += "\nВсего записей: " + QString::number(historyLog.size());

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("История изменений");
    msgBox.setText(historyText);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}

void MainWindow::on_actionExportReport_triggered()
{
    QStringList reportTypes;
    reportTypes << "Отчет по клиентам"
                << "Отчет по заказам"
                << "Сводный отчет (клиенты + заказы)"
                << "Статистика за текущий месяц";

    bool ok;
    QString reportType = QInputDialog::getItem(this, "Экспорт отчета",
                                               "Выберите тип отчета:", reportTypes, 0, false, &ok);
    if (!ok) return;

    QString defaultName;
    if (reportType == "Отчет по клиентам") defaultName = "clients_report.csv";
    else if (reportType == "Отчет по заказам") defaultName = "orders_report.csv";
    else if (reportType == "Сводный отчет (клиенты + заказы)") defaultName = "full_report.csv";
    else defaultName = "monthly_stats.csv";

    QString fileName = QFileDialog::getSaveFileName(this, "Экспорт отчета",
                                                    defaultName, "CSV файлы (*.csv)");
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setEncoding(QStringConverter::Utf8);
            out << "\uFEFF";  // UTF-8 BOM для Excel

            if (reportType == "Отчет по клиентам") {
                out << "ОТЧЕТ ПО КЛИЕНТАМ\n";
                out << "Сформирован: " << QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm") << "\n\n";
                out << "ID,ФИО,Телефон,Email,Город,Дата регистрации,Примечания\n";

                for (const auto &client : clients) {
                    out << client.id << "," << client.name << "," << client.phone << ","
                        << client.email << "," << client.city << ","
                        << client.regDate.toString("dd.MM.yyyy") << "," << client.notes << "\n";
                }

                out << "\nВсего клиентов: " << clients.size();

            } else if (reportType == "Отчет по заказам") {
                out << "ОТЧЕТ ПО ЗАКАЗАМ\n";
                out << "Сформирован: " << QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm") << "\n\n";
                out << "ID,Клиент,Товар/Услуга,Количество,Цена,Сумма,Статус,Дата заказа\n";

                double totalRevenue = 0;
                for (const auto &order : orders) {
                    QString clientName = "";
                    for (const auto &client : clients) {
                        if (client.id == order.clientId) {
                            clientName = client.name;
                            break;
                        }
                    }

                    double total = order.quantity * order.price;
                    totalRevenue += total;

                    out << order.id << "," << clientName << "," << order.product << ","
                        << order.quantity << "," << order.price << "," << total << ","
                        << order.status << "," << order.orderDate.toString("dd.MM.yyyy") << "\n";
                }

                out << "\nВсего заказов: " << orders.size();
                out << "\nОбщая выручка: " << QString::number(totalRevenue, 'f', 2) << " руб.";

            } else if (reportType == "Сводный отчет (клиенты + заказы)") {
                out << "СВОДНЫЙ ОТЧЕТ CRM СИСТЕМЫ\n";
                out << "Сформирован: " << QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm") << "\n\n";

                out << "=== КЛИЕНТЫ ===\n";
                out << "Всего клиентов: " << clients.size() << "\n\n";

                out << "=== ЗАКАЗЫ ===\n";
                out << "Всего заказов: " << orders.size() << "\n";

                int newOrders = 0, inProgress = 0, onApproval = 0, completed = 0, cancelled = 0;
                double totalRevenue = 0;

                for (const auto &order : orders) {
                    if (order.status == "Новый") newOrders++;
                    else if (order.status == "В работе") inProgress++;
                    else if (order.status == "На согласовании") onApproval++;
                    else if (order.status == "Завершен") completed++;
                    else if (order.status == "Отменен") cancelled++;

                    totalRevenue += order.quantity * order.price;
                }

                out << "Новые: " << newOrders << "\n";
                out << "В работе: " << inProgress << "\n";
                out << "На согласовании: " << onApproval << "\n";
                out << "Завершенные: " << completed << "\n";
                out << "Отмененные: " << cancelled << "\n";
                out << "Общая выручка: " << QString::number(totalRevenue, 'f', 2) << " руб.";

            } else {
                QDate currentDate = QDate::currentDate();
                QDate monthStart = QDate(currentDate.year(), currentDate.month(), 1);

                out << "СТАТИСТИКА ЗА " << monthStart.toString("MMMM yyyy").toUpper() << "\n";
                out << "Сформирован: " << QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm") << "\n\n";

                int newClientsThisMonth = 0;
                for (const auto &client : clients) {
                    if (client.regDate >= monthStart) {
                        newClientsThisMonth++;
                    }
                }

                out << "НОВЫЕ КЛИЕНТЫ В ЭТОМ МЕСЯЦЕ: " << newClientsThisMonth << "\n\n";

                double monthlyRevenue = 0;
                int monthlyOrders = 0;

                for (const auto &order : orders) {
                    if (order.orderDate >= monthStart) {
                        monthlyOrders++;
                        monthlyRevenue += order.quantity * order.price;
                    }
                }

                out << "ЗАКАЗЫ В ЭТОМ МЕСЯЦЕ: " << monthlyOrders << "\n";
                out << "ВЫРУЧКА ЗА МЕСЯЦ: " << QString::number(monthlyRevenue, 'f', 2) << " руб.";
            }

            file.close();

            QMessageBox::information(this, "Экспорт отчета",
                                     "Отчет '" + reportType + "' успешно экспортирован:\n" + fileName);

            historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                              "Экспорт отчета: " + reportType + " → " + fileName);
        }
    }
}

// ==================== ПОИСК ПРИ ВВОДЕ ТЕКСТА ====================

void MainWindow::on_searchText_textChanged()
{
    QLineEdit* searchLineEdit = ui->centralwidget->findChild<QLineEdit*>("searchText");
    if (!searchLineEdit) return;

    QString text = searchLineEdit->text();

    for (int row = 0; row < ui->tableClients->rowCount(); ++row) {
        bool match = false;
        QString searchText = text.toLower();

        switch (currentSearchMode) {
        case SearchByName:
            if (ui->tableClients->item(row, 1)->text().toLower().contains(searchText))
                match = true;
            break;
        case SearchByPhone:
            if (ui->tableClients->item(row, 2)->text().toLower().contains(searchText))
                match = true;
            break;
        case SearchByCity:
            if (ui->tableClients->item(row, 4)->text().toLower().contains(searchText))
                match = true;
            break;
        }

        ui->tableClients->setRowHidden(row, !match);
    }
}

void MainWindow::on_actionEditOrder_triggered()
{
    int row = ui->tableOrders->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Редактирование заказа", "Выберите заказ для редактирования");
        return;
    }

    QString currentClient = ui->tableOrders->item(row, 1)->text();
    QString currentProduct = ui->tableOrders->item(row, 2)->text();
    QString currentQuantity = ui->tableOrders->item(row, 3)->text();
    QString currentPrice = ui->tableOrders->item(row, 4)->text();
    QString currentStatus = ui->tableOrders->item(row, 6)->text();
    QString currentDate = ui->tableOrders->item(row, 7)->text();

    QDialog dialog(this);
    dialog.setWindowTitle("Редактирование заказа");
    QFormLayout form(&dialog);

    QLineEdit *productEdit = new QLineEdit(currentProduct, &dialog);
    QSpinBox *quantitySpin = new QSpinBox(&dialog);
    quantitySpin->setMinimum(1);
    quantitySpin->setMaximum(1000);
    quantitySpin->setValue(currentQuantity.toInt());

    QDoubleSpinBox *priceSpin = new QDoubleSpinBox(&dialog);
    priceSpin->setMinimum(0);
    priceSpin->setMaximum(1000000);
    priceSpin->setDecimals(2);
    priceSpin->setValue(currentPrice.toDouble());

    QComboBox *statusCombo = new QComboBox(&dialog);
    statusCombo->addItems(QStringList() << "Новый" << "В работе" << "На согласовании" << "Завершен" << "Отменен");
    statusCombo->setCurrentText(currentStatus);

    QDateEdit *dateEdit = new QDateEdit(&dialog);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDate(QDate::fromString(currentDate, "dd.MM.yyyy"));

    form.addRow("Товар/Услуга:", productEdit);
    form.addRow("Количество:", quantitySpin);
    form.addRow("Цена за единицу:", priceSpin);
    form.addRow("Статус:", statusCombo);
    form.addRow("Дата заказа:", dateEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString newProduct = productEdit->text().trimmed();
        int newQuantity = quantitySpin->value();
        double newPrice = priceSpin->value();
        QString newStatus = statusCombo->currentText();
        QDate newDate = dateEdit->date();
        double newTotal = newQuantity * newPrice;

        if (newProduct.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Название товара обязательно!");
            return;
        }

        ui->tableOrders->item(row, 2)->setText(newProduct);
        ui->tableOrders->item(row, 3)->setText(QString::number(newQuantity));
        ui->tableOrders->item(row, 4)->setText(QString::number(newPrice, 'f', 2));
        ui->tableOrders->item(row, 5)->setText(QString::number(newTotal, 'f', 2));
        ui->tableOrders->item(row, 6)->setText(newStatus);
        ui->tableOrders->item(row, 7)->setText(newDate.toString("dd.MM.yyyy"));

        int orderId = ui->tableOrders->item(row, 0)->text().toInt();
        for (auto &order : orders) {
            if (order.id == orderId) {
                order.product = newProduct;
                order.quantity = newQuantity;
                order.price = newPrice;
                order.status = newStatus;
                order.orderDate = newDate;
                break;
            }
        }

        updateStatistics();

        historyLog.append(QDateTime::currentDateTime().toString("[dd.MM.yyyy HH:mm] ") +
                          "Отредактирован заказ: " + currentProduct + " → " + newProduct);
        updateStatistics();
    }
}
void MainWindow::updateStatistics()
{
    int clientCount = ui->tableClients->rowCount();
    int orderCount = ui->tableOrders->rowCount();

    // Считаем только НЕ отмененные заказы
    double totalRevenue = 0;
    int activeOrdersCount = 0;

    for (int row = 0; row < orderCount; ++row) {
        QString status = ui->tableOrders->item(row, 6)->text();
        if (status != "Отменен") {
            double total = ui->tableOrders->item(row, 5)->text().toDouble();
            totalRevenue += total;
            activeOrdersCount++;
        }
    }

    double averageCheck = activeOrdersCount > 0 ? totalRevenue / activeOrdersCount : 0;

    QString statsText = QString(
                            "📊 СТАТИСТИКА CRM СИСТЕМЫ\n"
                            "==============================\n"
                            "Всего клиентов: %1\n"
                            "Всего заказов: %2\n"
                            "Активных заказов: %3\n"
                            "Общая выручка: %4 руб.\n"
                            "Средний чек: %5 руб.\n"
                            "==============================\n"
                            "Обновлено: %6"
                            ).arg(clientCount)
                            .arg(orderCount)
                            .arg(activeOrdersCount)
                            .arg(QString::number(totalRevenue, 'f', 2))
                            .arg(QString::number(averageCheck, 'f', 2))
                            .arg(QDateTime::currentDateTime().toString("HH:mm:ss"));

    QLabel *label = ui->tabStats->findChild<QLabel*>("labelStats");
    if (label) {
        label->setText(statsText);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("font-family: 'Segoe UI'; font-size: 14px; padding: 15px;");
    }
}

// ==================== РЕАЛИЗАЦИЯ addClient И addOrder ====================
void MainWindow::addClient(const QString &name, const QString &phone,
                           const QString &email, const QString &city, const QString &notes)
{
    Client client;
    client.id = nextClientId++;
    client.name = name;
    client.phone = phone;
    client.email = email;
    client.city = city;
    client.notes = notes;
    client.regDate = QDate::currentDate();

    clients.append(client);

    // Добавляем клиента в таблицу
    int row = ui->tableClients->rowCount();
    ui->tableClients->insertRow(row);

    ui->tableClients->setItem(row, 0, new QTableWidgetItem(QString::number(client.id)));
    ui->tableClients->setItem(row, 1, new QTableWidgetItem(client.name));
    ui->tableClients->setItem(row, 2, new QTableWidgetItem(client.phone));
    ui->tableClients->setItem(row, 3, new QTableWidgetItem(client.email));
    ui->tableClients->setItem(row, 4, new QTableWidgetItem(client.city));
    ui->tableClients->setItem(row, 5, new QTableWidgetItem(client.regDate.toString("dd.MM.yyyy")));
    ui->tableClients->setItem(row, 6, new QTableWidgetItem(client.notes));
}

void MainWindow::addOrder(const QString &clientName, const QString &product,
                          int quantity, double price, const QString &status, const QString &date)
{
    // Находим ID клиента по имени
    int clientId = -1;
    for (const auto &client : clients) {
        if (client.name == clientName) {
            clientId = client.id;
            break;
        }
    }

    if (clientId == -1) {
        QMessageBox::warning(this, "Ошибка", "Клиент не найден!");
        return;
    }

    Order order;
    order.id = nextOrderId++;
    order.clientId = clientId;
    order.product = product;
    order.quantity = quantity;
    order.price = price;
    order.status = status;
    order.orderDate = QDate::fromString(date, "dd.MM.yyyy");

    orders.append(order);

    // Добавляем заказ в таблицу
    int row = ui->tableOrders->rowCount();
    ui->tableOrders->insertRow(row);

    double total = quantity * price;

    ui->tableOrders->setItem(row, 0, new QTableWidgetItem(QString::number(order.id)));
    ui->tableOrders->setItem(row, 1, new QTableWidgetItem(clientName));
    ui->tableOrders->setItem(row, 2, new QTableWidgetItem(order.product));
    ui->tableOrders->setItem(row, 3, new QTableWidgetItem(QString::number(order.quantity)));
    ui->tableOrders->setItem(row, 4, new QTableWidgetItem(QString::number(order.price, 'f', 2)));
    ui->tableOrders->setItem(row, 5, new QTableWidgetItem(QString::number(total, 'f', 2)));
    ui->tableOrders->setItem(row, 6, new QTableWidgetItem(order.status));
    ui->tableOrders->setItem(row, 7, new QTableWidgetItem(order.orderDate.toString("dd.MM.yyyy")));
}

// ==================== СИСТЕМА ИСТОРИИ И ЭКСПОРТА ====================
void MainWindow::setupHistorySystem()
{
    // Базовая инициализация истории
    historyLog.clear();
}

void MainWindow::setupExportSystem()
{
    // Базовая инициализация системы экспорта
}
void MainWindow::on_actionTools_triggered()
{
    toolsDialog->exec();
}
