/**
 * @file quitdialog.h
 * @author Matouš Pekař (xpekarm00)
 * @brief Quit confirmation dialog for the calculator
 */

#pragma once

#include <QDialog>

/**
 * @brief Dialog window asking the user to confirm closing the application.
 */
class QuitDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief Constructs the quit confirmation dialog.
     * @param parent Parent widget, nullptr if top-level window.
     */
    explicit QuitDialog(QWidget *parent = nullptr);
};