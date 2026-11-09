#ifndef WIDGET_H
#define WIDGET_H
#include "Simulator.h"
#include <QTableWidgetItem>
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

    QTableWidget *registerTable;
    QTableWidget *memoryTable;

    // Setup functions
    void setupUI();
    void setupStyle();
};

#endif // WIDGET_H