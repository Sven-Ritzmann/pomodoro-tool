#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/*
 * Contains the GUI declarations for the phase- and time-labels, progress bar,
 * the control buttons and the countdown logic.
 */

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
    void onStartClicked();  // start the countdown
    void onPauseClicked();  // pause the countdown
    void onResetClicked();  // reset the countdown

    void onWorkTimeChanged();
    void onShortBreakTimeChanged();
    void onLongBreakTimeChanged();

    void onTimeout();       // called every second

private:
    void updateDisplay();   // render remaining time as mm:ss

    // GUI elements
    QLabel *m_phaseLabel          = nullptr; // work phase or break
    QLabel *m_timeLabel           = nullptr; // remaining time
    QProgressBar *m_timeProgressBar = nullptr;
    QLabel *m_completedWorkSessionsLabel = nullptr;
    QPushButton *m_startButton    = nullptr;
    QPushButton *m_pauseButton    = nullptr;
    QPushButton *m_resetButton    = nullptr;

    QLabel *m_workTimeLabel       = nullptr;
    QLabel *m_shortBreakTimeLabel = nullptr;
    QLabel *m_longBreakTimeLabel  = nullptr;
    QLabel *m_cycleLabel          = nullptr; // cycle till long pause
    QSpinBox *m_workTimeSpinBox   = nullptr;
    QSpinBox *m_shortBreakTimeSpinBox = nullptr;
    QSpinBox *m_longBreakTimeSpinBox  = nullptr;
    QSpinBox *m_cycleSpinBox          = nullptr;

    // Timer state
    enum class Phase {workTime, shortBreak, longBreak};

    Phase m_phase = Phase::workTime;
    int m_completedWorkSessions = 0;

    void updateSessionCounter();
    void switchToNextPhase();
    int currentPhaseDuration() const; // duration of the current phase in seconds
    QString currentPhaseText() const; // "Focus", "Short pause", "Long pause"

    QTimer *m_countdownTimer = nullptr;
    int m_remainingSeconds = 0;
};
#endif // MAINWINDOW_H
