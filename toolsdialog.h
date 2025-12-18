#ifndef TOOLSDIALOG_H
#define TOOLSDIALOG_H

#include <QDialog>

namespace Ui {
class ToolsDialog;
}

class ToolsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ToolsDialog(QWidget *parent = nullptr);
    ~ToolsDialog();

signals:
    void historyRequested();
    void exportReportRequested();

private slots:
    void on_btnHistory_clicked();
    void on_btnExportReport_clicked();

private:
    Ui::ToolsDialog *ui;
};

#endif // TOOLSDIALOG_H
