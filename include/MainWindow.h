#pragma once
#include <QMainWindow>
#include "vole/Simulator.h"

class QLabel;
class QTableWidget;
class QPushButton;
class QLineEdit;

namespace vole {
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
private slots:
    void loadProgram();
    void stepProgram();
    void runProgram();
    void resetProgram();
    void refresh();
private:
    Simulator simulator_;
    QLabel* statusLabel_ = nullptr;
    QLabel* pcIrLabel_ = nullptr;
    QLabel* outputLabel_ = nullptr;
    QTableWidget* registersTable_ = nullptr;
    QTableWidget* memoryTable_ = nullptr;
    QLineEdit* startAddressEdit_ = nullptr;
};
}
