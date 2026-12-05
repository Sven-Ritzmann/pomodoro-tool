#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/*
 * Contains the GUI declarations for the phase- and time-labels,
 * the control buttons and the countdown logic.
 */

#include <QMainWindow>

#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QSpinBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onStartClicked();  // start the countdown
    void onPauseClicked();  // pause the countdown
    void onResetClicked();  // reset the countdown
    void onTimeout();       // called every second

private:
    void updateDisplay();   // render remaining time as mm:ss

    // GUI elements
    QLabel *phaseLabel          = nullptr; // work phase or break
    QLabel *timeLabel           = nullptr; // remaining time
    QPushButton *startButton    = nullptr;
    QPushButton *pauseButton    = nullptr;
    QPushButton *resetButton    = nullptr;

    QLabel *workTimeLabel       = nullptr;
    QLabel *shortPauseTimeLabel = nullptr;
    QLabel *longPauseTimeLabel  = nullptr;
    QLabel *cycleLabel          = nullptr; // cycle till long pause
    QSpinBox *workTimeSpinBox   = nullptr;
    QSpinBox *shortPauseTimeSpinBox = nullptr;
    QSpinBox *longPauseTimeSpinBox  = nullptr;
    QSpinBox *cycleSpinBox          = nullptr;

    // Timer state
    QTimer *countdownTimer = nullptr;
    int remainingSeconds = 25 * 60;
};
#endif // MAINWINDOW_H
