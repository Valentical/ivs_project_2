/**
 * @file helpdialog.h
 * @author Matouš Pekař (xpekarm00)
 * @brief Help dialog for the calculator
 */

#pragma once

#include <QDialog>

/**
 * @brief Dialog window displaying keyboard shortcuts and usage instructions.
 *
 * Shows a scrollable reference guide with sections for basic operations,
 * advanced operations, memory functions, and display description.
 */
class HelpDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief Constructs the help dialog and initializes its UI components.
     * @param parent Parent widget, nullptr if top-level window.
     */
    explicit HelpDialog(QWidget *parent = nullptr);
};