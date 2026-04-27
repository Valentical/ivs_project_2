/**
 * @file helpdialog.cpp
 * @author Matouš Pekař (xpekarm00)
 * @brief Help dialog implementation
 */

#include "helpdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QFrame>

HelpDialog::HelpDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Nápověda — Kamkumačka");
    setFixedSize(340, 480);
    setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // --- Header ---
    QWidget *header = new QWidget();
    header->setObjectName("header");
    QVBoxLayout *headerLayout = new QVBoxLayout(header);
    headerLayout->setContentsMargins(16, 14, 16, 12);
    QLabel *title = new QLabel("Kamkumačka");
    title->setObjectName("helpTitle");
    QLabel *subtitle = new QLabel("Uživatelská příručka");
    subtitle->setObjectName("helpSubtitle");
    headerLayout->addWidget(title);
    headerLayout->addWidget(subtitle);
    root->addWidget(header);

    // --- Scroll area ---
    QScrollArea *scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    QWidget *content = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(16, 12, 16, 12);
    contentLayout->setSpacing(16);

    // Helper lambda pro sekci
    auto addSection = [&](const QString &heading, const QList<QPair<QString,QString>> &rows) {
        QLabel *sectionLabel = new QLabel(heading);
        sectionLabel->setObjectName("sectionHeading");
        contentLayout->addWidget(sectionLabel);

        QFrame *table = new QFrame();
        QVBoxLayout *tableLayout = new QVBoxLayout(table);
        tableLayout->setContentsMargins(0, 0, 0, 0);
        tableLayout->setSpacing(0);

        bool alternate = false;
        for (const auto &row : rows) {
            QWidget *rowWidget = new QWidget();
            if (alternate)
                rowWidget->setObjectName("rowAlt");
            QHBoxLayout *rowLayout = new QHBoxLayout(rowWidget);
            rowLayout->setContentsMargins(8, 6, 8, 6);

            QLabel *key = new QLabel(row.first);
            key->setObjectName("keyLabel");
            key->setFixedWidth(110);

            QLabel *desc = new QLabel(row.second);
            desc->setObjectName("descLabel");
            desc->setWordWrap(true);

            rowLayout->addWidget(key);
            rowLayout->addWidget(desc, 1);
            tableLayout->addWidget(rowWidget);
            alternate = !alternate;
        }
        contentLayout->addWidget(table);
    };

    addSection("Základní operace", {
        {"0 – 9",           "Zadání čísla"},
        {"+ - * /",         "Sčítání, odčítání, násobení, dělení"},
        {"Enter / Return",  "Výpočet výsledku (=)"},
        {", nebo .",        "Desetinná čárka"},
        {"Backspace",       "Smazání posledního znaku"},
        {"Delete / Esc",    "Vymazání (C)"},
        {"C",               "Vymazání (C)"},
    });

    addSection("Pokročilé operace", {
        {"^ nebo P",        "Obecná mocnina (xʸ)"},
        {"R",               "Obecná odmocnina (ʸ√x)"},
        {"F nebo !",        "Faktoriál (n!)"},
        {"N",               "Negace (+/−)"},
        {"% ",              "Modulo"},
    });

    addSection("Paměť", {
        {"Shift+X / X",     "Uložení do paměti X / Načtení z paměti x"},
        {"Shift+Y / Y",     "Uložení do paměti Y / Načtení z paměti y"},
        {"Shift+Z / Z",     "Uložení do paměti Z / Načtení z paměti z"},
    });

    addSection("Displej", {
        {"Horní řádek",     "Aktuální operace a mezivýsledek"},
        {"Dolní řádek",     "Zadávané číslo nebo výsledek"},
    });

    contentLayout->addStretch();
    scroll->setWidget(content);
    root->addWidget(scroll);

    // --- Footer s tlačítkem ---
    QFrame *footerDiv = new QFrame();
    footerDiv->setFrameShape(QFrame::HLine);
    footerDiv->setObjectName("footerDiv");
    root->addWidget(footerDiv);

    QWidget *footer = new QWidget();
    QHBoxLayout *footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(12, 8, 12, 8);
    QPushButton *closeBtn = new QPushButton("Zavřít");
    closeBtn->setObjectName("closeBtn");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    footerLayout->addStretch();
    footerLayout->addWidget(closeBtn);
    root->addWidget(footer);

    // --- Stylesheet ---
    setStyleSheet(R"(
        QDialog {
            font-family: sans-serif;
        }
        QWidget#header {
            background-color: #F1EFE8;
            border-bottom: 1px solid #D3D1C7;
        }
        QLabel#helpTitle {
            font-size: 16px;
            font-weight: 500;
            color: #2C2C2A;
        }
        QLabel#helpSubtitle {
            font-size: 11px;
            color: #888780;
        }
        QLabel#sectionHeading {
            font-size: 11px;
            font-weight: 500;
            color: #888780;
            letter-spacing: 0.05em;
        }
        QLabel#keyLabel {
            font-family: monospace;
            font-size: 13px;
            color: #2C2C2A;
        }
        QLabel#descLabel {
            font-size: 13px;
            color: #5F5E5A;
        }
        QWidget#rowAlt {
            background-color: #F8F7F3;
        }
        QFrame#footerDiv {
            color: #D3D1C7;
        }
        QPushButton#closeBtn {
            padding: 6px 20px;
            border-radius: 8px;
            border: 1px solid #B4B2A9;
            background-color: #F1EFE8;
            color: #2C2C2A;
            font-size: 13px;
        }
        QPushButton#closeBtn:pressed {
            background-color: #D3D1C7;
        }
    )");
}