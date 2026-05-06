#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QInputDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ربط الزراير يدويًا لضمان التنفيذ
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainWindow::on_btnAdd_clicked);
    connect(ui->btnView, &QPushButton::clicked, this, &MainWindow::on_btnView_clicked);
    connect(ui->btnSell, &QPushButton::clicked, this, &MainWindow::on_btnSell_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// دالة إضافة أداة - الترتيب هنا اتعدل عشان يطابق ملف Store.cpp
void MainWindow::on_btnAdd_clicked()
{
    bool ok;
    int id = QInputDialog::getInt(this, "Add Tool", "Enter ID:", 0, 0, 100000, 1, &ok);
    if (!ok) return;

    QString name = QInputDialog::getText(this, "Add Tool", "Enter Name:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    // 👇 الترتيب الصح حسب ملف Store.cpp بتاعك:
    // (id, name, category, price, quantity, minStock)
    double price = 50.0;
    int quantity = 10;   // دي الكمية اللي هتظهر في أول عمود
    int minStock = 5;

    Tool newTool(id, name.toStdString(), "General", price, quantity, minStock);
    store.addTool(newTool);

    QMessageBox::information(this, "Success", "Tool Added! Quantity: 10");
}

// دالة عرض الجدول
void MainWindow::on_btnView_clicked()
{
    auto tools = store.getTools();
    ui->tableWidget->setRowCount(0);

    for (int i = 0; i < (int)tools.size(); ++i) {
        ui->tableWidget->insertRow(i);

        // عمود 0: الكمية، عمود 1: الاسم، عمود 2: الـ ID
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(tools[i].getQuantity())));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(tools[i].getName())));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(tools[i].getId())));
    }
}

// دالة البيع
void MainWindow::on_btnSell_clicked()
{
    bool ok;
    int id = QInputDialog::getInt(this, "Sell Tool", "Enter Tool ID to Sell:", 0, 0, 100000, 1, &ok);
    if (!ok) return;

    // بننقص 1 من الكمية
    if (store.sellTool(id, 1)) {
        QMessageBox::information(this, "Success", "Sold 1 unit!");
        on_btnView_clicked(); // تحديث الجدول فوراً
    } else {
        QMessageBox::warning(this, "Error", "Tool not found or Out of Stock!");
    }
}