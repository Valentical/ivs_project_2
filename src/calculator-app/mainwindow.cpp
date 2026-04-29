/**
 * @file mainwindow.cpp
 * @author Matouš Pekař (xpekarm00)
 * @brief Main window implementation
 */

#include "mainwindow.h"
#include "helpdialog.h"
#include <QFile>
#include <QApplication>
#include <QMessageBox>
#include "quitdialog.h"

/**
 * @brief Constructs the main window, initializes UI components and loads stylesheet.
 * @param parent Parent widget, nullptr if top-level window.
 */
MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Kamkumačka");
    setFixedSize(340, 575);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowCloseButtonHint);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // --- Display ---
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

    // --- Buttons ---
    QWidget *btnWidget = new QWidget();
    QVBoxLayout *btnRoot = new QVBoxLayout(btnWidget);
    btnRoot->setContentsMargins(10, 10, 10, 10);
    btnRoot->setSpacing(7);

    // Row mem: X Y Z x y z
    QHBoxLayout *rowMem = new QHBoxLayout();
    rowMem->setSpacing(7);

    auto makeMemButton = [&](const QString &label, char input) -> QPushButton* {
        QPushButton *btn = new QPushButton();
        btn->setProperty("style-type", "mem-write");
        btn->setLayout(new QGridLayout());

        QGridLayout *l = qobject_cast<QGridLayout*>(btn->layout());
        l->setContentsMargins(4, 4, 4, 4);

         QLabel *dot = new QLabel("●");
        dot->setObjectName("memDot");
        dot->setVisible(false);
        dot->setStyleSheet("font-size: 8px; color: #0C447C; background: transparent; margin-left: 2px;");
        l->addWidget(dot, 0, 0, Qt::AlignTop | Qt::AlignLeft);

        QLabel *lbl = new QLabel(label);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet("font-size: 12px; color: #0C447C; background: transparent;");
        l->addWidget(lbl, 0, 0, Qt::AlignCenter);

        connect(btn, &QPushButton::clicked, this, [this, input]() {
            onButtonClicked(input);
        });
        return btn;
    };

    btnMemX = makeMemButton("X", 'X');
    btnMemY = makeMemButton("Y", 'Y');
    btnMemZ = makeMemButton("Z", 'Z');
    rowMem->addWidget(btnMemX);
    rowMem->addWidget(btnMemY);
    rowMem->addWidget(btnMemZ);
    rowMem->addWidget(makeButton("x", 'x', "mem-read"));
    rowMem->addWidget(makeButton("y", 'y', "mem-read"));
    rowMem->addWidget(makeButton("z", 'z', "mem-read"));
    btnRoot->addLayout(rowMem);

    // Divider
    QFrame *divider = new QFrame();
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("color: #D3D1C7;");
    divider->setFixedHeight(1);
    btnRoot->addWidget(divider);

    // Row 1: x², √x, xʸ, ʸ√x, n!
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(7);
    row1->addWidget(makeButton("x²",  'q', "fn"));
    row1->addWidget(makeButton("√x",  's', "fn"));
    row1->addWidget(makeButton("xʸ",  '^', "fn"));
    row1->addWidget(makeButton("ʸ√x", 'r', "fn"));
    row1->addWidget(makeButton("n!",  '!', "fn"));
    btnRoot->addLayout(row1);

    // Row 2: C, +/−, %mod, ⌫
    QHBoxLayout *row2 = new QHBoxLayout();
    row2->setSpacing(7);
    row2->addWidget(makeButton("C",   'c', "clear"));
    row2->addWidget(makeButton("+/−", 'n', "util"));

    // %mod
    QPushButton *btnMod = new QPushButton();
    btnMod->setProperty("style-type", "util");
    QVBoxLayout *modLayout = new QVBoxLayout(btnMod);
    modLayout->setContentsMargins(0, 4, 0, 4);
    modLayout->setSpacing(0);
    QLabel *modMain = new QLabel("%");
    modMain->setAlignment(Qt::AlignCenter);
    modMain->setStyleSheet("font-size: 15px; color: #1A3A5C; background: transparent;");
    QLabel *modSub = new QLabel("mod");
    modSub->setAlignment(Qt::AlignCenter);
    modSub->setStyleSheet("font-size: 8px; color: #1A3A5C; background: transparent;");
    modLayout->addWidget(modMain);
    modLayout->addWidget(modSub);
    connect(btnMod, &QPushButton::clicked, this, [this]() {
        onButtonClicked('%');
    });

    row2->addWidget(btnMod);
    row2->addWidget(makeButton("⌫", 127, "util"));
    btnRoot->addLayout(row2);

    // Row 3–5: nums + basic math operators (grid)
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

    // Row 6: 0 (wide), ',', +
    QHBoxLayout *row6 = new QHBoxLayout();
    row6->setSpacing(7);
    QPushButton *btn0 = makeButton("0", '0', "digit");
    btn0->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    row6->addWidget(btn0, 2);
    row6->addWidget(makeButton(",", '.', "digit"), 1);
    row6->addWidget(makeButton("+", '+', "op"),    1);
    btnRoot->addLayout(row6);

    // Row 7: = (full width)
    QPushButton *btnEq = makeButton("=", '=', "equals");
    btnEq->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    btnRoot->addWidget(btnEq);

    root->addWidget(btnWidget);

    // --- Footer ---
    QWidget *footerWidget = new QWidget();
    QVBoxLayout *footerLayout = new QVBoxLayout(footerWidget);
    footerLayout->setContentsMargins(0, 2, 0, 2);
    footerLayout->setSpacing(0);

    QPushButton *helpBtn = new QPushButton("? nápověda");
    helpBtn->setObjectName("helpBtn");
    connect(helpBtn, &QPushButton::clicked, this, [this]() {
        HelpDialog dialog(this);
        dialog.exec();
    });

    QLabel *footer = new QLabel("© 2026 KBKprofi s. r. o. Kamkumačky Bany Kondenzátorek");
    footer->setObjectName("footer");
    footer->setAlignment(Qt::AlignCenter);

    footerLayout->addWidget(helpBtn);
    footerLayout->addWidget(footer);
    root->addWidget(footerWidget);

    // --- Stylesheet ---
    QFile styleFile(":/styles/mainwindow.qss");
    styleFile.open(QFile::ReadOnly);
    setStyleSheet(styleFile.readAll());
}

/**
 * @brief Creates a styled QPushButton connected to onButtonClicked.
 * @param label Text shown on the button.
 * @param input Character sent to onButtonClicked on click.
 * @param style Style type property used for QSS styling.
 * @return Pointer to the created QPushButton.
 */
QPushButton *MainWindow::makeButton(const QString &label, char input,
                                    const QString &style) {
    QPushButton *btn = new QPushButton(label);
    btn->setProperty("style-type", style);
    connect(btn, &QPushButton::clicked, this, [this, input]() {
        onButtonClicked(input);
    });
    return btn;
}

/**
 * @brief Handles button click and updates calculator state.
 *
 * Processes input character, handles special cases for memory write
 * synchronization, x² and √x shortcuts, memory read display fix,
 * and updates memory fill indicators.
 *
 * @param input Character representing the button action.
 */
void MainWindow::onButtonClicked(char input) {
    std::string saved_result = calc.display_result;

    if ((input == 'X' || input == 'Y' || input == 'Z') && calc.has_new_number) {
        calc.result = calc.current_number;
    }

    // x²
    if (input == 'q') {
        calc.action('^');
        calc.action('2');
        calc.action('=');
    }
    // √x
    else if (input == 's') {
        calc.action('r');
        calc.action('2');
        calc.action('=');
    }
    else {
        calc.action(input);
    }

    if (input == 'x' || input == 'y' || input == 'z') {
        calc.display_result = saved_result;
        std::string &dn = calc.display_number;
        dn.erase(std::remove(dn.begin(), dn.end(), ' '), dn.end());
    }

    auto updateMemBtn = [](QPushButton *btn, bool filled) {
        QGridLayout *l = qobject_cast<QGridLayout*>(btn->layout());
        if (l) {
            for (int i = 0; i < l->count(); i++) {
                QLabel *lbl = qobject_cast<QLabel*>(l->itemAt(i)->widget());
                if (lbl && lbl->objectName() == "memDot")
                    lbl->setVisible(filled);
            }
        }
    };

    updateMemBtn(btnMemX, calc.mem.count('x') && calc.mem.at('x') != 0);
    updateMemBtn(btnMemY, calc.mem.count('y') && calc.mem.at('y') != 0);
    updateMemBtn(btnMemZ, calc.mem.count('z') && calc.mem.at('z') != 0);

    updateDisplay();
}

/**
 * @brief Handles keyboard input and maps keys to calculator actions.
 *
 * Maps keyboard keys to corresponding calculator operations.
 * Shift+X/Y/Z writes to memory, X/Y/Z reads from memory.
 *
 * @param event Keyboard event from Qt.
 */
void MainWindow::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
        // digits 0-9
        case Qt::Key_0: case Qt::Key_1: case Qt::Key_2:
        case Qt::Key_3: case Qt::Key_4: case Qt::Key_5:
        case Qt::Key_6: case Qt::Key_7: case Qt::Key_8:
        case Qt::Key_9:
            onButtonClicked('0' + (event->key() - Qt::Key_0));
            break;

        // basic operators
        case Qt::Key_Plus:      onButtonClicked('+'); break;  // addition
        case Qt::Key_Minus:     onButtonClicked('-'); break;  // subtraction
        case Qt::Key_Asterisk:  onButtonClicked('*'); break;  // multiplication
        case Qt::Key_Slash:     onButtonClicked('/'); break;  // division
        case Qt::Key_Percent:   onButtonClicked('%'); break;  // modulo

        // equals / confirm
        case Qt::Key_Return:
        case Qt::Key_Enter:     onButtonClicked('='); break;

        // editing
        case Qt::Key_Backspace: onButtonClicked(127); break;  // delete last digit

        // clear
        case Qt::Key_Delete:
        case Qt::Key_C:         onButtonClicked('c'); break;

        // decimal separator
        case Qt::Key_Comma:
        case Qt::Key_Period:    onButtonClicked('.'); break;

        // advanced operators
        case Qt::Key_AsciiCircum:
        case Qt::Key_P:           onButtonClicked('^'); break;  // power (x^y)
        case Qt::Key_R:           onButtonClicked('r'); break;  // nth root
        case Qt::Key_F:
        case Qt::Key_Exclam:      onButtonClicked('!'); break;  // factorial
        case Qt::Key_N:           onButtonClicked('n'); break;  // negate (+/-)

        // close application
        case Qt::Key_Escape: {
            QuitDialog dialog(this);
            dialog.exec();
            break;
        }

        // help dialog
        case Qt::Key_F1: {
            HelpDialog dialog(this);
            dialog.exec();
            break;
        }

        // memory — Shift+X/Y/Z = write, x/y/z = read
        case Qt::Key_X:
            if (event->modifiers() & Qt::ShiftModifier)
                onButtonClicked('X');  // memory write X
            else
                onButtonClicked('x');  // memory read x
            break;
        case Qt::Key_Y:
            if (event->modifiers() & Qt::ShiftModifier)
                onButtonClicked('Y');  // memory write Y
            else
                onButtonClicked('y');  // memory read y
            break;
        case Qt::Key_Z:
            if (event->modifiers() & Qt::ShiftModifier)
                onButtonClicked('Z');  // memory write Z
            else
                onButtonClicked('z');  // memory read z
            break;

        default: break;
    }
}

/**
 * @brief Updates both display labels from calculator state.
 *
 * Reads display_result and display_number from the Calculator
 * instance and updates the Qt labels accordingly.
 */
void MainWindow::updateDisplay() {
    
    display_operation->setText(QString::fromStdString(calc.display_result));

    std::string numStr = calc.display_number.empty() ? "0" : calc.display_number;
    QString displayed;

    if (calc.display_number == "CHYBA!") {
        displayed = QString::fromStdString(numStr);
    } else if (calc.state == ENTERING_NUMBER) {
        QString s = QString::fromStdString(numStr);
        int dotPos = s.indexOf(',');
        QString intPart = (dotPos == -1) ? s : s.left(dotPos);
        QString decPart = (dotPos == -1) ? "" : s.mid(dotPos);
        bool negative = intPart.startsWith('-');
        if (negative) intPart.remove(0, 1);
        for (int i = intPart.length() - 3; i > 0; i -= 3)
            intPart.insert(i, ' ');
        if (negative) intPart.prepend('-');
        displayed = intPart + decPart;
    } else {
        displayed = QString::fromStdString(numStr);
    }

    display_number->setText(displayed);

    // Dynamic font size
    int len = displayed.length();
    int fontSize;
    if (len <= 14)      fontSize = 34;
    else if (len <= 19) fontSize = 26;
    else                fontSize = 20;

    display_number->setStyleSheet(
        QString("font-size: %1px; font-weight: 500; color: #2C2C2A; min-height: 42px;")
            .arg(fontSize)
    );
}