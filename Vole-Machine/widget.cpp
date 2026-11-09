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


Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setupStyle();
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


    // MAIN LAYOUT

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


    // ======================================
    //                  INPUT
    // ======================================

    // ======================================
    //                  INPUT
    // ======================================

    QGroupBox *inputGroup = new QGroupBox("INPUT");

    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->setContentsMargins(8, 8, 8, 8);

    inputText = new QPlainTextEdit();

    inputText->setObjectName("inputText");

    // IMPORTANT: Allow the user to type instructions.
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

    // ======================================
    //                  OUTPUT
    // ======================================

    QGroupBox *outputGroup = new QGroupBox("OUTPUT");

    QVBoxLayout *outputLayout = new QVBoxLayout(outputGroup);
    outputLayout->setContentsMargins(8, 8, 8, 8);

    outputText = new QPlainTextEdit();

    outputText->setObjectName("outputText");
    outputText->setReadOnly(true);
    outputText->setPlaceholderText(
        "Program output..."
        );

    outputText->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
        );

    outputLayout->addWidget(outputText);


    // Both panels share the available width.

    ioLayout->addWidget(inputGroup, 1);
    ioLayout->addWidget(outputGroup, 1);

    mainLayout->addLayout(ioLayout, 1);


    // ======================================
    //         REGISTERS AND MEMORY
    // ======================================

    QHBoxLayout *dataLayout = new QHBoxLayout();
    dataLayout->setSpacing(10);


    // ======================================
    //              REGISTERS
    // ======================================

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

    // Stretch all 8 rows vertically.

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


    // Fill registers R0-R7 and R8-RF.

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


    // ======================================
    //                MEMORY
    // ======================================

    QGroupBox *memoryGroup = new QGroupBox("MEMORY");

    QVBoxLayout *memoryLayout = new QVBoxLayout(memoryGroup);
    memoryLayout->setContentsMargins(6, 8, 6, 6);

    memoryTable = new QTableWidget(16, 16);

    memoryTable->setObjectName("memoryTable");


    // Column and row headers: 0-F.

    QStringList headers;

    for (int i = 0; i < 16; i++)
    {
        headers << QString::number(i, 16).toUpper();
    }

    memoryTable->setHorizontalHeaderLabels(headers);
    memoryTable->setVerticalHeaderLabels(headers);


    // Fill all 256 memory cells.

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


    // Memory table dimensions.

    memoryTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    // Stretch all 16 rows vertically.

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


    // ======================================
    //             FINAL LAYOUT
    // ======================================

    // Registers take 1/3 of the width.
    // Memory takes 2/3 of the width.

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


                // Guide content.

                QTextBrowser *guide = new QTextBrowser();

                guide->setObjectName("helpBrowser");

                guide->setOpenExternalLinks(false);

                guide->setHtml(R"(
        <h1>VOLE MACHINE GUIDE</h1>

        <p>
        Welcome to the Vole Machine Simulator!
        This guide explains how to use the simulator
        and understand its machine language.
        </p>

        <hr>

        <h2>1. Using the Simulator</h2>

        <h3>LOAD</h3>
        <p>
        Load a program from a file into memory.
        Choose an even starting memory address:
        00, 02, 04, ... F0, F2, ... FE.
        </p>

        <h3>STEP</h3>
        <p>
        Execute one instruction at a time.
        The PC, IR, registers, memory and screen
        output are updated after each step.
        </p>

        <h3>RUN</h3>
        <p>
        Execute the entire program until it halts
        or encounters an error.
        </p>

        <h3>RESET</h3>
        <p>
        Reset the simulator state.
        </p>

        <hr>

        <h2>2. CPU Components</h2>

        <p><b>PC - Program Counter</b></p>
        <p>
        Holds the memory address of the next instruction.
        </p>

        <p><b>IR - Instruction Register</b></p>
        <p>
        Holds the instruction currently being executed.
        </p>

        <p><b>Registers (R0-RF)</b></p>
        <p>
        The machine has 16 general-purpose registers,
        each storing an 8-bit value.
        </p>

        <p><b>Memory</b></p>
        <p>
        Memory contains 256 cells, addressed from 00 to FF.
        Each cell stores one byte.
        </p>

        <hr>

        <h2>3. Machine Language</h2>

        <p>
        Every instruction consists of four hexadecimal digits:
        </p>

        <p>
        <b>OP R X Y</b>
        </p>

        <p>
        OP = Operation code<br>
        R = Register<br>
        X and Y = Operands or memory address
        </p>

        <table border="1" cellpadding="6" cellspacing="0"
               width="100%">
        <tr>
            <th>Opcode</th>
            <th>Format</th>
            <th>Operation</th>
        </tr>

        <tr>
            <td>1</td>
            <td>RXY</td>
            <td>
            LOAD register R with the contents of memory cell XY.
            </td>
        </tr>

        <tr>
            <td>2</td>
            <td>RXY</td>
            <td>
            LOAD the immediate value XY into register R.
            </td>
        </tr>

        <tr>
            <td>3</td>
            <td>RXY</td>
            <td>
            STORE the contents of register R into memory cell XY.
            </td>
        </tr>

        <tr>
            <td>3</td>
            <td>RFF</td>
            <td>
            STORE to FF, which is memory-mapped to the screen.
            </td>
        </tr>

        <tr>
            <td>4</td>
            <td>0RS</td>
            <td>
            MOVE the contents of register R into register S.
            </td>
        </tr>

        <tr>
            <td>5</td>
            <td>RST</td>
            <td>
            ADD registers S and T as two's complement values.
            Store the result in register R.
            </td>
        </tr>

        <tr>
            <td>6</td>
            <td>RST</td>
            <td>
            ADD registers S and T as floating-point values.
            Store the result in register R.
            </td>
        </tr>

        <tr>
            <td>7</td>
            <td>RST</td>
            <td>
            OR registers S and T.
            Store the result in register R.
            </td>
        </tr>

        <tr>
            <td>8</td>
            <td>RST</td>
            <td>
            AND registers S and T.
            Store the result in register R.
            </td>
        </tr>

        <tr>
            <td>9</td>
            <td>RST</td>
            <td>
            EXCLUSIVE OR registers S and T.
            Store the result in register R.
            </td>
        </tr>

        <tr>
            <td>A</td>
            <td>R0X</td>
            <td>
            Rotate the contents of register R to the right X times.
            </td>
        </tr>

        <tr>
            <td>B</td>
            <td>RXY</td>
            <td>
            JUMP to address XY if register R equals register R0.
            </td>
        </tr>

        <tr>
            <td>C</td>
            <td>000</td>
            <td>
            HALT program execution.
            </td>
        </tr>
        </table>

        <hr>

        <h2>4. Instruction Examples</h2>

        <p><b>2005</b></p>
        <p>Load value 05 into register R0.</p>

        <p><b>2107</b></p>
        <p>Load value 07 into register R1.</p>

        <p><b>5201</b></p>
        <p>Add R0 and R1 and store the result in R2.</p>

        <p><b>30FF</b></p>
        <p>
        Store the contents of R0 into memory location FF,
        which displays the value on screen.
        </p>

        <p><b>C000</b></p>
        <p>Stop program execution.</p>

        <hr>

        <h2>5. Program File Format</h2>

        <p>
        Each instruction must be written on a separate line
        and contain four hexadecimal digits.
        </p>

        <p>
        Lines beginning with semicolon (;) are comments
        and are ignored.
        Empty lines are also ignored.
        Anything after the four instruction digits is ignored.
        </p>

        <p><b>Example:</b></p>

        <pre>
; Simple addition program

2005
2107
5201
30FF
C000
        </pre>

        <p>
        The program loads 5 and 7, adds them,
        displays the result and halts.
        </p>

        <hr>

        <p>
        <b>Tip:</b> You can use STEP to observe how
        each instruction changes the machine state.
        </p>

        )");

                helpLayout->addWidget(guide);


                // Close button.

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

    /* BUTTONS */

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

    /* CPU INFORMATION */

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

    /* GROUP BOXES */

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

    /* TABLES */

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

    /* INPUT AND OUTPUT */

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
