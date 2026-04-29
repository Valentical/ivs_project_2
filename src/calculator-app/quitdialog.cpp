/**
 * @file quitdialog.cpp
 * @author Matouš Pekař (xpekarm00)
 * @brief Quit confirmation dialog implementation
 */

#include "quitdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QFile>
#include <QApplication>

/**
 * @brief Constructs the quit dialog, builds UI and loads stylesheet.
 * @param parent Parent widget, nullptr if top-level window.
 */
QuitDialog::QuitDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Zavřít aplikaci");
    setFixedSize(280, 140);
    setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // --- Header ---
    QWidget *header = new QWidget();
    header->setObjectName("header");
    QVBoxLayout *headerLayout = new QVBoxLayout(header);
    headerLayout->setContentsMargins(16, 14, 16, 12);
    QLabel *title = new QLabel("Zavřít Kamkumačku?");
    title->setObjectName("quitTitle");
    QLabel *subtitle = new QLabel("Neuložené výpočty budou ztraceny.");
    subtitle->setObjectName("quitSubtitle");
    headerLayout->addWidget(title);
    headerLayout->addWidget(subtitle);
    root->addWidget(header);

    // --- Buttons ---
    QFrame *divider = new QFrame();
    divider->setFrameShape(QFrame::HLine);
    divider->setObjectName("divider");
    root->addWidget(divider);

    QWidget *footer = new QWidget();
    QHBoxLayout *footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(12, 10, 12, 10);
    footerLayout->setSpacing(8);

    QPushButton *cancelBtn = new QPushButton("Zrušit");
    cancelBtn->setObjectName("cancelBtn");
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    QPushButton *quitBtn = new QPushButton("Zavřít");
    quitBtn->setObjectName("quitBtn");
    connect(quitBtn, &QPushButton::clicked, this, []() {
        QApplication::quit();
    });

    footerLayout->addStretch();
    footerLayout->addWidget(cancelBtn);
    footerLayout->addWidget(quitBtn);
    root->addWidget(footer);

    // --- Stylesheet ---
    QFile styleFile(":/styles/quitdialog.qss");
    styleFile.open(QFile::ReadOnly);
    setStyleSheet(styleFile.readAll());
}