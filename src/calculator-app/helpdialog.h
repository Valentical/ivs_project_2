/**
 * @file helpdialog.h
 * @author Matouš Pekař (xpekarm00)
 * @brief Help dialog for the calculator
 */

#pragma once

#include <QDialog>

class HelpDialog : public QDialog {
    Q_OBJECT

public:
    explicit HelpDialog(QWidget *parent = nullptr);
};