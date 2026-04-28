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
#include <QString>
#include "../calc.h"

class MainWindow : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructs the main window and initializes the UI.
     * @param parent Parent widget, nullptr if top-level window.
     */
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    /**
     * @brief Handles keyboard input and maps keys to calculator actions.
     * @param event Keyboard event from Qt.
     */
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    /**
     * @brief Handles button click and updates calculator state.
     * @param input Character representing the button action.
     */
    void onButtonClicked(char input);

private:
    Calculator calc;         ///< Calculator logic instance.

    QLabel *display_number;     ///< Bottom display label — current number or result.
    QLabel *display_operation;  ///< Top display label — current operation and intermediate result.
    QPushButton *btnMemX;       ///< Memory write button X with fill indicator.
    QPushButton *btnMemY;       ///< Memory write button Y with fill indicator.
    QPushButton *btnMemZ;       ///< Memory write button Z with fill indicator.

    /**
     * @brief Creates a styled QPushButton connected to onButtonClicked.
     * @param label Text shown on the button.
     * @param input Character sent to onButtonClicked on click.
     * @param style Style type property used for QSS styling.
     * @return Pointer to the created QPushButton.
     */
    QPushButton *makeButton(const QString &label, char input,
                            const QString &style = "digit");

    /**
     * @brief Updates both display labels from calculator state.
     */
    void updateDisplay();
};