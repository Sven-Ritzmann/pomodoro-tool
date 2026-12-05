#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/*
 * Contains the GUI declarations for the phase- and time-labels,
 * the control buttons and the countdown logic.
 */

#include <QMainWindow>

class QLabel;
class QPushButton;
class QTimer;
class QSpinBox;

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

    void onWorkTimeChanged();

    void onTimeout();       // called every second

private:
    void updateDisplay();   // render remaining time as mm:ss

    // GUI elements
    QLabel *m_phaseLabel          = nullptr; // work phase or break
    QLabel *m_timeLabel           = nullptr; // remaining time
    QPushButton *m_startButton    = nullptr;
    QPushButton *m_pauseButton    = nullptr;
    QPushButton *m_resetButton    = nullptr;

    QLabel *m_workTimeLabel       = nullptr;
    QLabel *m_shortPauseTimeLabel = nullptr;
    QLabel *m_longPauseTimeLabel  = nullptr;
    QLabel *m_cycleLabel          = nullptr; // cycle till long pause
    QSpinBox *m_workTimeSpinBox   = nullptr;
    QSpinBox *m_shortPauseTimeSpinBox = nullptr;
    QSpinBox *m_longPauseTimeSpinBox  = nullptr;
    QSpinBox *m_cycleSpinBox          = nullptr;

    // Timer state
    QTimer *m_countdownTimer = nullptr;
    int m_remainingSeconds = 0;
};
#endif // MAINWINDOW_H
