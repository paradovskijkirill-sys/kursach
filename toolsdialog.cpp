#include "toolsdialog.h"
#include "ui_toolsdialog.h"
#include <QDialogButtonBox>

ToolsDialog::ToolsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ToolsDialog)
{
    ui->setupUi(this);

    // Настройки окна
    setWindowTitle("Дополнительные инструменты CRM");
    setFixedSize(350, 250);

    // Подключаем кнопку "Закрыть"
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &ToolsDialog::reject);

    // Простые стили
    setStyleSheet(
        "QDialog { background-color: #f8f9fa; }"
        "QGroupBox { "
        "    font-weight: bold; "
        "    border: 1px solid #dee2e6; "
        "    border-radius: 6px; "
        "    margin-top: 10px;"
        "}"
        "QGroupBox::title { "
        "    subcontrol-origin: margin; "
        "    left: 10px; "
        "    padding: 0 8px;"
        "    color: #495057;"
        "}"
        "QPushButton { "
        "    padding: 10px 15px; "
        "    border: 1px solid #ced4da; "
        "    border-radius: 4px; "
        "    background: white;"
        "    font-size: 14px;"
        "    text-align: left;"
        "}"
        "QPushButton:hover { "
        "    background-color: #e9ecef; "
        "    border-color: #adb5bd;"
        "}"
        );
}

ToolsDialog::~ToolsDialog()
{
    delete ui;
}

void ToolsDialog::on_btnHistory_clicked()
{
    emit historyRequested();
    accept(); // Закрываем окно после выбора
}

void ToolsDialog::on_btnExportReport_clicked()
{
    emit exportReportRequested();
    accept(); // Закрываем окно после выбора
}
