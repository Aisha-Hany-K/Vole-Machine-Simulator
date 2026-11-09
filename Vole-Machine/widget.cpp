
#include "widget.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QPlainTextEdit>
#include <QAbstractItemView>
#include <QFrame>
#include <QStringList>
#include <QTableWidgetItem>
#include <QSizePolicy>
#include <QDialog>
#include <QTextBrowser>
#include <QMessageBox>
#include <QFile>
#include <QFileDialog>

#include <string>
#include <exception>
#include <cstdint>

// ==========================================
//               CONSTRUCTOR
// ==========================================

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setupStyle();
    connectButtons();
    refreshGUI();
}

Widget::~Widget()
{
}


// ==========================================
//              CREATE INTERFACE
// ==========================================

void Widget::setupUI()
{
    setWindowTitle("Vole Machine Simulator");

    resize(1250, 720);
    setMinimumSize(1000, 650);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(16, 10, 16, 10);
    mainLayout->setSpacing(7);

    // ======================================
    //                  TITLE
    // ======================================

    QHBoxLayout *titleLayout = new QHBoxLayout();

    QLabel *title = new QLabel("VOLE MACHINE SIMULATOR");
    title->setObjectName("mainTitle");

    QPushButton *helpButton = new QPushButton("?");
    helpButton->setObjectName("helpButton");
    helpButton->setFixedSize(30, 30);
    helpButton->setToolTip("Open the Vole Machine guide");

    titleLayout->addWidget(title);
    titleLayout->addStretch();
    titleLayout->addWidget(helpButton);

    mainLayout->addLayout(titleLayout);

    QLabel *subtitle = new QLabel(":3");
    subtitle->setObjectName("subtitle");

    mainLayout->addWidget(subtitle);

    // ======================================
    //                 BUTTONS
    // ======================================

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(8);

    loadButton = new QPushButton("LOAD");
    stepButton = new QPushButton("STEP");
    runButton = new QPushButton("RUN");
    resetButton = new QPushButton("RESET");

    loadButton->setObjectName("loadButton");
    stepButton->setObjectName("stepButton");
    runButton->setObjectName("runButton");
    resetButton->setObjectName("resetButton");

    QPushButton *buttons[] = {
        loadButton, stepButton, runButton, resetButton
    };

    for (auto button : buttons)
    {
        button->setFixedHeight(34);
        buttonLayout->addWidget(button);
    }

    mainLayout->addLayout(buttonLayout);

    // ======================================
    //             CPU INFORMATION
    // ======================================

    QHBoxLayout *infoLayout = new QHBoxLayout();
    infoLayout->setSpacing(8);

    auto createInfoCard = [&](QString heading,
                              QString value,
                              QString objectName,
                              QLabel **valueLabel)
    {
        QFrame *card = new QFrame();
        card->setObjectName("infoCard");

        QHBoxLayout *layout = new QHBoxLayout(card);
        layout->setContentsMargins(10, 3, 10, 3);
        layout->setSpacing(8);

        QLabel *label = new QLabel(heading);
        label->setObjectName("infoTitle");

        *valueLabel = new QLabel(value);
        (*valueLabel)->setObjectName(objectName);

        layout->addWidget(label);
        layout->addStretch();
        layout->addWidget(*valueLabel);

        return card;
    };

    infoLayout->addWidget(
        createInfoCard("PC", "00", "infoValue", &pcValue)
        );

    infoLayout->addWidget(
        createInfoCard("IR", "0000", "infoValue", &irValue)
        );

    infoLayout->addWidget(
        createInfoCard("STATUS", "READY", "statusValue", &statusValue)
        );

    mainLayout->addLayout(infoLayout);

    // ======================================
    //             INPUT AND OUTPUT
    // ======================================

    QHBoxLayout *ioLayout = new QHBoxLayout();
    ioLayout->setSpacing(10);

    // INPUT

    QGroupBox *inputGroup = new QGroupBox("INPUT");

    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->setContentsMargins(8, 8, 8, 8);

    inputText = new QPlainTextEdit();

    inputText->setObjectName("inputText");
    inputText->setReadOnly(false);

    inputText->setPlaceholderText(
        "; Enter your Vole Machine instructions here...\n"
        "2005\n"
        "2107\n"
        "5201\n"
        "30FF\n"
        "C000"
        );

    inputText->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    inputLayout->addWidget(inputText);

    // OUTPUT

    QGroupBox *outputGroup = new QGroupBox("OUTPUT");

    QVBoxLayout *outputLayout = new QVBoxLayout(outputGroup);
    outputLayout->setContentsMargins(8, 8, 8, 8);

    outputText = new QPlainTextEdit();

    outputText->setObjectName("outputText");
    outputText->setReadOnly(true);
    outputText->setPlaceholderText("Program output...");

    outputText->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    outputLayout->addWidget(outputText);

    ioLayout->addWidget(inputGroup, 1);
    ioLayout->addWidget(outputGroup, 1);

    mainLayout->addLayout(ioLayout, 1);

    // ======================================
    //         REGISTERS AND MEMORY
    // ======================================

    QHBoxLayout *dataLayout = new QHBoxLayout();
    dataLayout->setSpacing(10);

    // REGISTERS

    QGroupBox *registerGroup = new QGroupBox("REGISTERS");

    QVBoxLayout *registerLayout = new QVBoxLayout(registerGroup);
    registerLayout->setContentsMargins(6, 8, 6, 6);

    registerTable = new QTableWidget(8, 4);

    registerTable->setObjectName("registerTable");

    registerTable->setHorizontalHeaderLabels(
        {"REG", "VALUE", "REG", "VALUE"}
        );

    registerTable->verticalHeader()->setVisible(false);

    registerTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    registerTable->horizontalHeader()->setFixedHeight(25);

    registerTable->verticalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    registerTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    registerTable->setSelectionBehavior(
        QAbstractItemView::SelectItems
        );

    registerTable->setVerticalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
        );

    registerTable->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
        );

    for (int i = 0; i < 8; i++)
    {
        QString firstRegister =
            QString("R%1").arg(i, 1, 16).toUpper();

        QString secondRegister =
            QString("R%1").arg(i + 8, 1, 16).toUpper();

        QTableWidgetItem *firstName =
            new QTableWidgetItem(firstRegister);

        QTableWidgetItem *firstValue =
            new QTableWidgetItem("00");

        QTableWidgetItem *secondName =
            new QTableWidgetItem(secondRegister);

        QTableWidgetItem *secondValue =
            new QTableWidgetItem("00");

        firstName->setTextAlignment(Qt::AlignCenter);
        firstValue->setTextAlignment(Qt::AlignCenter);

        secondName->setTextAlignment(Qt::AlignCenter);
        secondValue->setTextAlignment(Qt::AlignCenter);

        registerTable->setItem(i, 0, firstName);
        registerTable->setItem(i, 1, firstValue);

        registerTable->setItem(i, 2, secondName);
        registerTable->setItem(i, 3, secondValue);
    }

    registerLayout->addWidget(registerTable);

    // MEMORY

    QGroupBox *memoryGroup = new QGroupBox("MEMORY");

    QVBoxLayout *memoryLayout = new QVBoxLayout(memoryGroup);
    memoryLayout->setContentsMargins(6, 8, 6, 6);

    memoryTable = new QTableWidget(16, 16);

    memoryTable->setObjectName("memoryTable");

    QStringList headers;

    for (int i = 0; i < 16; i++)
    {
        headers << QString::number(i, 16).toUpper();
    }

    memoryTable->setHorizontalHeaderLabels(headers);
    memoryTable->setVerticalHeaderLabels(headers);

    for (int row = 0; row < 16; row++)
    {
        for (int col = 0; col < 16; col++)
        {
            QTableWidgetItem *item =
                new QTableWidgetItem("00");

            item->setTextAlignment(Qt::AlignCenter);

            memoryTable->setItem(row, col, item);
        }
    }

    memoryTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    memoryTable->verticalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    memoryTable->horizontalHeader()->setFixedHeight(22);
    memoryTable->verticalHeader()->setFixedWidth(25);

    memoryTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    memoryTable->setSelectionBehavior(
        QAbstractItemView::SelectItems
        );

    memoryTable->setVerticalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
        );

    memoryTable->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
        );

    memoryLayout->addWidget(memoryTable);

    // FINAL LAYOUT

    dataLayout->addWidget(registerGroup, 1);
    dataLayout->addWidget(memoryGroup, 2);

    mainLayout->addLayout(dataLayout, 3);

    // ======================================
    //                 HELP DIALOG
    // ======================================

    connect(helpButton, &QPushButton::clicked,
            this, [this]()
            {
                QDialog *helpDialog = new QDialog(this);

                helpDialog->setWindowTitle("Vole Machine - User Guide");
                helpDialog->resize(700, 650);
                helpDialog->setMinimumSize(550, 450);
                helpDialog->setAttribute(Qt::WA_DeleteOnClose);

                QVBoxLayout *helpLayout = new QVBoxLayout(helpDialog);

                helpLayout->setContentsMargins(15, 15, 15, 15);
                helpLayout->setSpacing(10);

                QTextBrowser *guide = new QTextBrowser();

                guide->setObjectName("helpBrowser");
                guide->setOpenExternalLinks(false);

                guide->setHtml(R"(
<h1>VOLE MACHINE GUIDE</h1>

<p>Welcome to the Vole Machine Simulator!</p>

<hr>

<h2>1. Using the Simulator</h2>

<h3>LOAD</h3>
<p>Select a TXT file containing your instructions, or type
instructions manually in the INPUT area before pressing LOAD.</p>

<h3>STEP</h3>
<p>Execute one instruction at a time.</p>

<h3>RUN</h3>
<p>Execute the entire program until it halts or finishes.</p>

<h3>RESET</h3>
<p>Reset the simulator state.</p>

<hr>

<h2>2. CPU Components</h2>

<p><b>PC:</b> Holds the address of the next instruction.</p>
<p><b>IR:</b> Holds the current instruction.</p>
<p><b>Registers:</b> R0-RF, each storing an 8-bit value.</p>
<p><b>Memory:</b> 256 cells, addressed from 00 to FF.</p>

<hr>

<h2>3. Machine Language</h2>

<p>Every instruction consists of four hexadecimal digits.</p>

<table border="1" cellpadding="6" cellspacing="0" width="100%">
<tr><th>Opcode</th><th>Operation</th></tr>
<tr><td>1</td><td>Load memory value into register.</td></tr>
<tr><td>2</td><td>Load immediate value into register.</td></tr>
<tr><td>3</td><td>Store register value in memory.</td></tr>
<tr><td>4</td><td>Move register contents.</td></tr>
<tr><td>5</td><td>Add using two's complement.</td></tr>
<tr><td>6</td><td>Add floating-point values.</td></tr>
<tr><td>7</td><td>Bitwise OR.</td></tr>
<tr><td>8</td><td>Bitwise AND.</td></tr>
<tr><td>9</td><td>Bitwise XOR.</td></tr>
<tr><td>A</td><td>Rotate register right.</td></tr>
<tr><td>B</td><td>Conditional jump.</td></tr>
<tr><td>C</td><td>Halt execution.</td></tr>
</table>

<hr>

<h2>4. Example Program</h2>

<pre>
; Simple addition program

2005
2107
5201
30FF
C000
</pre>

<p>Each instruction must contain four hexadecimal digits.</p>
<p>Lines beginning with semicolon (;) are comments.</p>
<p>Empty lines are ignored.</p>
)");

                helpLayout->addWidget(guide);

                QPushButton *closeButton = new QPushButton("CLOSE");
                closeButton->setFixedHeight(35);

                helpLayout->addWidget(closeButton);

                connect(closeButton, &QPushButton::clicked,
                        helpDialog, &QDialog::accept);

                helpDialog->exec();
            });
}


// ==========================================
//                   THEME
// ==========================================

void Widget::setupStyle()
{
    QString style = R"(

    QWidget {
        background-color: #0B0A10;
        color: #E8E6F0;
        font-family: "Segoe UI";
        font-size: 9pt;
    }

    QLabel {
        background-color: transparent;
        border: none;
    }

    QLabel#mainTitle {
        color: #A99CEB;
        font-size: 17pt;
        font-weight: bold;
    }

    QLabel#subtitle {
        color: #89849D;
        font-size: 8pt;
    }

    QPushButton {
        background-color: #1C192A;
        color: #E8E6F0;
        border: 1px solid #38305E;
        border-radius: 6px;
        font-weight: bold;
        font-size: 9pt;
    }

    QPushButton:hover {
        background-color: #29214D;
        border: 1px solid #6554C4;
    }

    QPushButton:pressed {
        background-color: #3C2E97;
    }

    QPushButton#runButton {
        background-color: #3C2E97;
        color: white;
        border: none;
    }

    QPushButton#runButton:hover {
        background-color: #5141B5;
    }

    QPushButton#resetButton {
        color: #D99BAF;
    }

    QPushButton#helpButton {
        background-color: #201B36;
        color: #A99CEB;
        border: 1px solid #6554C4;
        border-radius: 15px;
        font-size: 12pt;
        font-weight: bold;
    }

    QPushButton#helpButton:hover {
        background-color: #3C2E97;
        color: white;
    }

    QFrame#infoCard {
        background-color: #14121D;
        border: 1px solid #302957;
        border-radius: 6px;
    }

    QLabel#infoTitle {
        color: #9A91B9;
        font-size: 9pt;
        font-weight: bold;
    }

    QLabel#infoValue {
        color: #A99CEB;
        font-size: 12pt;
        font-weight: bold;
    }

    QLabel#statusValue {
        color: #80D6A9;
        font-size: 11pt;
        font-weight: bold;
    }

    QGroupBox {
        background-color: #14121D;
        border: 1px solid #302957;
        border-radius: 7px;
        margin-top: 12px;
        padding: 5px;
        font-size: 10pt;
        font-weight: bold;
        color: #A99CEB;
    }

    QGroupBox::title {
        subcontrol-origin: margin;
        subcontrol-position: top left;
        left: 10px;
        padding: 0 5px;
    }

    QTableWidget {
        background-color: #0E0D14;
        alternate-background-color: #191624;
        color: #E8E6F0;
        border: 1px solid #302957;
        border-radius: 4px;
        gridline-color: #302957;
        selection-background-color: #3C2E97;
        selection-color: white;
        font-size: 9pt;
    }

    QHeaderView::section {
        background-color: #201B36;
        color: #A99CEB;
        padding: 2px;
        border: none;
        border-bottom: 1px solid #38305E;
        font-weight: bold;
        font-size: 8pt;
    }

    QPlainTextEdit#inputText {
        background-color: #08070D;
        color: #E8E6F0;
        border: 1px solid #302957;
        border-radius: 5px;
        padding: 5px;
        font-family: Consolas;
        font-size: 9pt;
    }

    QPlainTextEdit#inputText:focus {
        border: 1px solid #6554C4;
    }

    QPlainTextEdit#outputText {
        background-color: #08070D;
        color: #A8DDBB;
        border: 1px solid #302957;
        border-radius: 5px;
        padding: 5px;
        font-family: Consolas;
        font-size: 9pt;
    }

    )";

    setStyleSheet(style);
}


// ==========================================
//              CONNECT BUTTONS
// ==========================================

void Widget::connectButtons()
{
    // LOAD

    connect(loadButton, &QPushButton::clicked,
            this, [this]()
            {
                QString filePath = QFileDialog::getOpenFileName(
                    this,
                    "Open Vole Machine Program",
                    "",
                    "Text Files (*.txt)"
                    );

                if (filePath.isEmpty())
                    return;

                QFile file(filePath);

                if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
                {
                    QMessageBox::critical(
                        this,
                        "File Error",
                        "Could not open the selected file."
                        );
                    return;
                }

                QString instructions =
                    QString::fromUtf8(file.readAll());

                file.close();

                if (instructions.trimmed().isEmpty())
                {
                    QMessageBox::warning(
                        this,
                        "Load Error",
                        "The selected file is empty."
                        );
                    return;
                }

                try
                {
                    bool success = simulator.loadProgram(
                        filePath.toStdString(), 0
                        );

                    if (!success)
                    {
                        QMessageBox::critical(
                            this,
                            "Load Error",
                            QString::fromStdString(
                                simulator.getLastError()
                                )
                            );

                        refreshGUI();
                        return;
                    }

                    inputText->setPlainText(instructions);
                    outputText->clear();

                    refreshGUI();

                    QMessageBox::information(
                        this,
                        "Success",
                        "Program loaded successfully!"
                        );
                }
                catch (const std::exception &e)
                {
                    QMessageBox::critical(
                        this,
                        "Load Error",
                        e.what()
                        );

                    refreshGUI();
                }
            });


    // STEP

    connect(stepButton, &QPushButton::clicked,
            this, [this]()
            {
                try
                {
                    simulator.step();
                }
                catch (const std::exception &e)
                {
                    QMessageBox::critical(
                        this,
                        "Execution Error",
                        e.what()
                        );
                }

                refreshGUI();
            });


    // RUN

    connect(runButton, &QPushButton::clicked,
            this, [this]()
            {
                try
                {
                    simulator.run();
                }
                catch (const std::exception &e)
                {
                    QMessageBox::critical(
                        this,
                        "Execution Error",
                        e.what()
                        );
                }

                refreshGUI();
            });


    // RESET

    connect(resetButton, &QPushButton::clicked,
            this, [this]()
            {
                try
                {
                    simulator.reset();
                    outputText->clear();
                    refreshGUI();
                }
                catch (const std::exception &e)
                {
                    QMessageBox::critical(
                        this,
                        "Reset Error",
                        e.what()
                        );
                }
            });
}


// ==========================================
//              REFRESH GUI
// ==========================================

void Widget::refreshGUI()
{
    updateCPUInfo();
    updateRegisters();
    updateMemory();
    updateOutput();
    updateButtonStates();
}


// ==========================================
//              CPU INFORMATION
// ==========================================

void Widget::updateCPUInfo()
{
    const CPU &cpu = simulator.getCPU();

    pcValue->setText(
        QString("%1")
            .arg(cpu.pc(), 2, 16, QChar('0'))
            .toUpper()
        );

    irValue->setText(
        QString("%1")
            .arg(cpu.ir(), 4, 16, QChar('0'))
            .toUpper()
        );

    QString statusText;

    switch (simulator.getStatus())
    {
    case Status::NoProgram:
        statusText = "NO PROGRAM";
        break;

    case Status::Ready:
        statusText = "READY";
        break;

    case Status::Paused:
        statusText = "PAUSED";
        break;

    case Status::Halted:
        statusText = "HALTED";
        break;

    case Status::Error:
        statusText = "ERROR";
        break;

    default:
        statusText = "UNKNOWN";
        break;
    }

    statusValue->setText(statusText);
}


// ==========================================
//              REGISTER TABLE
// ==========================================

void Widget::updateRegisters()
{
    const CPU &cpu = simulator.getCPU();

    const RegisterFile &registers = cpu.registers();

    for (int i = 0; i < 8; i++)
    {
        int firstRegisterValue = registers.read(i);
        int secondRegisterValue = registers.read(i + 8);

        QString firstValue = QString("%1")
                                 .arg(firstRegisterValue, 2, 16, QChar('0'))
                                 .toUpper();

        QString secondValue = QString("%1")
                                  .arg(secondRegisterValue, 2, 16, QChar('0'))
                                  .toUpper();

        registerTable->item(i, 1)->setText(firstValue);
        registerTable->item(i, 3)->setText(secondValue);
    }
}


// ==========================================
//              MEMORY TABLE
// ==========================================

void Widget::updateMemory()
{
    const MainMemory &memory = simulator.getMemory();

    for (int address = 0; address < 256; address++)
    {
        int row = address / 16;
        int col = address % 16;

        int value = memory.read(address);

        QString hexValue = QString("%1")
                               .arg(value & 0xFF, 2, 16, QChar('0'))
                               .toUpper();

        QTableWidgetItem *item = memoryTable->item(row, col);

        if (item != nullptr)
        {
            item->setText(hexValue);
        }
    }

    memoryTable->viewport()->update();
}

// ==========================================
//              SCREEN OUTPUT
// ==========================================

void Widget::updateOutput()
{
    const Screen &screen = simulator.getScreen();

    QString output = QString::fromStdString(
        screen.toHexString()
        );

    outputText->setPlainText(output);
}


// ==========================================
//              BUTTON STATES
// ==========================================

void Widget::updateButtonStates()
{
    Status currentStatus = simulator.getStatus();

    bool hasProgram =
        currentStatus != Status::NoProgram;

    bool canExecute =
        currentStatus == Status::Ready ||
        currentStatus == Status::Paused;

    stepButton->setEnabled(canExecute);
    runButton->setEnabled(canExecute);
    resetButton->setEnabled(hasProgram);

    loadButton->setEnabled(true);
}
