/**
 * @file mainwindow.h
 * @author Matouš Pekař (xpekarm00)
 * @brief Main window of the calculator
 */

#pragma once

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QKeyEvent>
#include "../calc.h"

class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onButtonClicked(char input);

private:
    Calculator calc;

    QLabel *display_number;
    QLabel *display_operation;
    QPushButton *btnMemX;
    QPushButton *btnMemY;
    QPushButton *btnMemZ;

    QPushButton *makeButton(const QString &label, char input,
                            const QString &style = "digit");

    void updateDisplay();
};