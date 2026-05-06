#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Store.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnAdd_clicked();
    void on_btnView_clicked();
    void on_btnSell_clicked(); // تأكد إنها هنا

private:
    Ui::MainWindow *ui;
    Store store;
};

#endif // MAINWINDOW_H