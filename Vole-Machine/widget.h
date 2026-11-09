#ifndef WIDGET_H
#define WIDGET_H

#include "Simulator.h"

#include <QWidget>

class QLabel;
class QPushButton;
class QTableWidget;
class QPlainTextEdit;

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    // Simulator instance
    Simulator simulator;

    // Buttons
    QPushButton *loadButton;
    QPushButton *stepButton;
    QPushButton *runButton;
    QPushButton *resetButton;

    // CPU information
    QLabel *pcValue;
    QLabel *irValue;
    QLabel *statusValue;

    // Display areas
    QPlainTextEdit *inputText;
    QPlainTextEdit *outputText;

    // Tables
    QTableWidget *registerTable;
    QTableWidget *memoryTable;

    // Setup functions
    void setupUI();
    void setupStyle();

    // Simulator integration
    void connectButtons();
    void refreshGUI();
    void updateCPUInfo();
    void updateRegisters();
    void updateMemory();
    void updateOutput();
    void updateButtonStates();
};

#endif // WIDGET_H
