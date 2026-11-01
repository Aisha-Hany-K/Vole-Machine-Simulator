#include "vole/MainWindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>

namespace vole {
static QString hx(int value, int width = 2) {
    return QString("%1").arg(value, width, 16, QChar('0')).toUpper();
}
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Vole Machine Simulator");
    resize(950, 700);
    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);

    auto* controls = new QHBoxLayout();
    auto* load = new QPushButton("Load");
    auto* step = new QPushButton("Step");
    auto* run = new QPushButton("Run");
    auto* reset = new QPushButton("Reset");
    startAddressEdit_ = new QLineEdit("00");
    startAddressEdit_->setMaximumWidth(70);
    controls->addWidget(new QLabel("Start address (hex):"));
    controls->addWidget(startAddressEdit_);
    controls->addWidget(load); controls->addWidget(step);
    controls->addWidget(run); controls->addWidget(reset);
    root->addLayout(controls);

    statusLabel_ = new QLabel("Status: NoProgram");
    pcIrLabel_ = new QLabel("PC: 00    IR: 0000");
    outputLabel_ = new QLabel("Screen: ");
    root->addWidget(statusLabel_);
    root->addWidget(pcIrLabel_);

    auto* tables = new QHBoxLayout();
    registersTable_ = new QTableWidget(16, 2);
    registersTable_->setHorizontalHeaderLabels({"Register", "Value"});
    registersTable_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memoryTable_ = new QTableWidget(16, 17);
    QStringList headers; headers << "Addr";
    for (int i = 0; i < 16; ++i) headers << hx(i, 1);
    memoryTable_->setHorizontalHeaderLabels(headers);
    memoryTable_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    tables->addWidget(registersTable_, 1);
    tables->addWidget(memoryTable_, 3);
    root->addLayout(tables);
    root->addWidget(outputLabel_);
    setCentralWidget(central);

    connect(load, &QPushButton::clicked, this, &MainWindow::loadProgram);
    connect(step, &QPushButton::clicked, this, &MainWindow::stepProgram);
    connect(run, &QPushButton::clicked, this, &MainWindow::runProgram);
    connect(reset, &QPushButton::clicked, this, &MainWindow::resetProgram);
    refresh();
}
void MainWindow::loadProgram() {
    QString path = QFileDialog::getOpenFileName(this, "Open Vole program", {}, "Text files (*.txt);;All files (*)");
    if (path.isEmpty()) return;
    bool ok = false;
    int start = startAddressEdit_->text().toInt(&ok, 16);
    if (!ok) { QMessageBox::warning(this, "Invalid address", "Enter a hexadecimal start address."); return; }
    try {
        simulator_.loadProgram(path.toStdString(), start);
        refresh();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Program loading failed", e.what());
    }
}
void MainWindow::stepProgram() { simulator_.step(); refresh(); }
void MainWindow::runProgram() { simulator_.run(); refresh(); }
void MainWindow::resetProgram() {
    try { simulator_.reset(); refresh(); }
    catch (const std::exception& e) { QMessageBox::critical(this, "Reset failed", e.what()); }
}
void MainWindow::refresh() {
    const char* names[] = {"NoProgram", "Ready", "Paused", "Halted", "Error"};
    statusLabel_->setText(QString("Status: %1").arg(names[static_cast<int>(simulator_.status())]));
    pcIrLabel_->setText(QString("PC: %1    IR: %2").arg(hx(simulator_.pc())).arg(hx(simulator_.ir(), 4)));
    outputLabel_->setText("Screen: " + QString::fromStdString(simulator_.screenOutput()));

    const auto& regs = simulator_.registers();
    for (int i = 0; i < 16; ++i) {
        registersTable_->setItem(i, 0, new QTableWidgetItem("R" + hx(i, 1)));
        registersTable_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(hexByte(regs[i]))));
    }
    const auto& mem = simulator_.memory();
    for (int row = 0; row < 16; ++row) {
        registersTable_->setVerticalHeaderItem(row, new QTableWidgetItem(""));
        memoryTable_->setItem(row, 0, new QTableWidgetItem(hx(row * 16)));
        for (int col = 0; col < 16; ++col)
            memoryTable_->setItem(row, col + 1, new QTableWidgetItem(QString::fromStdString(hexByte(mem[row * 16 + col]))));
    }
}
}
