#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/*
 * Contains the GUI declarations for the phase- and time-labels
 * and the control buttons.
 */

#include <QMainWindow>

#include <QLabel>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    // GUI elements
    QLabel *phaseLabel = nullptr; // work phase or break
    QLabel *timeLabel = nullptr;  // remaining time
    QPushButton *startButton = nullptr;
    QPushButton *pauseButton = nullptr;
    QPushButton *resetButton = nullptr;
};
#endif // MAINWINDOW_H
