/**
 * @file mainwindow.cpp
 * @brief Main window implementation
 */

#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Kalkulačka");
    setFixedSize(340, 520);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // --- Displej ---
    QWidget *displayWidget = new QWidget();
    displayWidget->setObjectName("display");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayWidget);
    displayLayout->setContentsMargins(16, 12, 16, 10);
    displayLayout->setSpacing(2);

    display_operation = new QLabel("");
    display_operation->setObjectName("displayOperation");
    display_operation->setAlignment(Qt::AlignLeft);

    display_number = new QLabel("0");
    display_number->setObjectName("displayNumber");
    display_number->setAlignment(Qt::AlignRight);

    displayLayout->addWidget(display_operation);
    displayLayout->addWidget(display_number);
    root->addWidget(displayWidget);

    // --- Tlačítka ---
    QWidget *btnWidget = new QWidget();
    QVBoxLayout *btnRoot = new QVBoxLayout(btnWidget);
    btnRoot->setContentsMargins(10, 10, 10, 10);
    btnRoot->setSpacing(7);

    // Řada 1: x², √x, xʸ, ʸ√x, n!
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(7);
    row1->addWidget(makeButton("x²",  'q', "fn"));
    row1->addWidget(makeButton("√x",  's', "fn"));
    row1->addWidget(makeButton("xʸ",  '^', "fn"));
    row1->addWidget(makeButton("ʸ√x", 'r', "fn"));
    row1->addWidget(makeButton("n!",  '!', "fn"));
    btnRoot->addLayout(row1);

    // Řada 2: C, +/−, %, ⌫
    QHBoxLayout *row2 = new QHBoxLayout();
    row2->setSpacing(7);
    row2->addWidget(makeButton("C",   'c', "clear"));
    row2->addWidget(makeButton("+/−", 'n', "util"));
    row2->addWidget(makeButton("%",   '%', "util"));
    row2->addWidget(makeButton("⌫",  127, "util"));
    btnRoot->addLayout(row2);

    // Řady 3–5: číslice + operátory (grid)
    struct BtnDef { QString label; char input; QString style; };

    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(7);

    BtnDef gridBtns[3][4] = {
        { {"7",'7',"digit"}, {"8",'8',"digit"}, {"9",'9',"digit"}, {"÷",'/',"op"} },
        { {"4",'4',"digit"}, {"5",'5',"digit"}, {"6",'6',"digit"}, {"×",'*',"op"} },
        { {"1",'1',"digit"}, {"2",'2',"digit"}, {"3",'3',"digit"}, {"−",'-',"op"} },
    };

    for (int row = 0; row < 3; row++)
        for (int col = 0; col < 4; col++)
            grid->addWidget(
                makeButton(gridBtns[row][col].label,
                           gridBtns[row][col].input,
                           gridBtns[row][col].style),
                row, col
            );

    btnRoot->addLayout(grid);

    // Řada 6: 0 (wide), ',', +
    QHBoxLayout *row6 = new QHBoxLayout();
    row6->setSpacing(7);
    QPushButton *btn0 = makeButton("0", '0', "digit");
    btn0->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    row6->addWidget(btn0, 2);
    row6->addWidget(makeButton(",", '.', "digit"), 1);
    row6->addWidget(makeButton("+", '+', "op"),    1);
    btnRoot->addLayout(row6);

    // Řada 7: = (full width)
    QPushButton *btnEq = makeButton("=", '=', "equals");
    btnEq->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    btnRoot->addWidget(btnEq);

    root->addWidget(btnWidget);

    // --- Stylesheet ---
    setStyleSheet(R"(
        QWidget {
            font-family: sans-serif;
            font-size: 15px;
        }
        QWidget#display {
            background-color: #F1EFE8;
        }
        QLabel#displayOperation {
            font-size: 11px;
            color: #888780;
            min-height: 16px;
        }
        QLabel#displayNumber {
            font-size: 34px;
            font-weight: 500;
            color: #2C2C2A;
            min-height: 42px;
        }
        QPushButton {
            border-radius: 8px;
            min-height: 44px;
            font-size: 15px;
        }
        QPushButton[style-type="digit"] {
            background-color: #FFFFFF;
            border: 1px solid #D3D1C7;
            color: #2C2C2A;
        }
        QPushButton[style-type="op"] {
            background-color: #F1EFE8;
            border: 1px solid #B4B2A9;
            color: #2C2C2A;
            font-size: 17px;
        }
        QPushButton[style-type="fn"] {
            background-color: #F1EFE8;
            border: 1px solid #B4B2A9;
            color: #5F5E5A;
            font-size: 12px;
        }
        QPushButton[style-type="util"] {
            background-color: #F1EFE8;
            border: 1px solid #B4B2A9;
            color: #5F5E5A;
        }
        QPushButton[style-type="clear"] {
            background-color: #FCEBEB;
            border: 1px solid #F7C1C1;
            color: #A32D2D;
        }
        QPushButton[style-type="equals"] {
            background-color: #2C2C2A;
            border: none;
            color: #F1EFE8;
            font-size: 18px;
            font-weight: 500;
        }
        QPushButton:hover {
            opacity: 0.85;
        }
    )");
}

QPushButton *MainWindow::makeButton(const QString &label, char input,
                                    const QString &style) {
    QPushButton *btn = new QPushButton(label);
    btn->setProperty("style-type", style);
    connect(btn, &QPushButton::clicked, this, [this, input]() {
        onButtonClicked(input);
    });
    return btn;
}

void MainWindow::onButtonClicked(char input) {
    calc.action(input);
    updateDisplay();
}

void MainWindow::updateDisplay() {
    // Horní řádek: aktuální operace
    if (calc.last_operation == 0 || calc.last_operation == '=')
        display_operation->setText("");
    else
        display_operation->setText(
            QString::fromStdString(calc.display_result) + " " +
            QChar(calc.last_operation)
        );

    // Spodní řádek: zadávané číslo nebo výsledek
    if (calc.state == SHOWING_RESULT)
        display_number->setText(
            QString::fromStdString(calc.display_result)
        );
    else
        display_number->setText(
            calc.display_number.empty()
                ? "0"
                : QString::fromStdString(calc.display_number)
        );
}