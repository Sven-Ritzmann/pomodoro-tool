#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/*
 * Contains the GUI declarations for the phase- and time-labels, progress bar,
 * the control buttons and uses the pomodoroEngine.
 */

#include "pomodoroEngine.h"

#include <QMainWindow>

class QLabel;
class QPushButton;
class QTimer;
class QSpinBox;
class QString;
class QProgressBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onStartAndPauseClicked();  // start and pause the countdown
    void onResetClicked();  // reset the countdown
    void onSkipClicked();   // skip the current phase and jumps to the next phase

    void onTimeChanged();
    void onCycleChanged();

    void onTimeout();       // called every second

private:
    void updateDisplay();   // render remaining time as mm:ss
    void updateButtonStates(); // updates label of start and pause button
    void updateSessionCounter();

    // GUI elements
    QLabel *m_phaseLabel          = nullptr; // work phase or break
    QLabel *m_timeLabel           = nullptr; // remaining time
    QProgressBar *m_timeProgressBar = nullptr;
    QLabel *m_completedWorkSessionsLabel = nullptr;
    QPushButton *m_startAndPauseButton     = nullptr;
    QPushButton *m_resetButton    = nullptr;
    QPushButton *m_skipButton = nullptr; // skips current phase

    QLabel *m_workTimeLabel       = nullptr;
    QLabel *m_shortBreakTimeLabel = nullptr;
    QLabel *m_longBreakTimeLabel  = nullptr;
    QLabel *m_cycleLabel          = nullptr; // cycle till long pause
    QSpinBox *m_workTimeSpinBox   = nullptr;
    QSpinBox *m_shortBreakTimeSpinBox = nullptr;
    QSpinBox *m_longBreakTimeSpinBox  = nullptr;
    QSpinBox *m_cycleSpinBox          = nullptr;

    PomodoroEngine m_pomodoroEngine;

    QTimer *m_countdownTimer = nullptr;
};
#endif // MAINWINDOW_H
