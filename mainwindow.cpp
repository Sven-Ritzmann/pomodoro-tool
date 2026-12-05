#include "mainwindow.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QSpinBox>
#include <QString>
#include <QProgressBar>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Create central widget
    QWidget *centralWidget  = new QWidget(this);

    // Create main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Create phase label
    m_phaseLabel = new QLabel(currentPhaseText(), this);
    m_phaseLabel->setAlignment(Qt::AlignCenter);
    QFont phaseFont = m_phaseLabel->font();
    phaseFont.setPointSize(16);
    phaseFont.setBold(true);
    m_phaseLabel->setFont(phaseFont);

    // Create progress bar
    m_timeProgressBar = new QProgressBar(this);
    m_timeProgressBar->setAlignment(Qt::AlignCenter);
    m_timeProgressBar->setTextVisible(false);

    // Create time label
    m_timeLabel = new QLabel("--:--", this);
    m_timeLabel->setAlignment(Qt::AlignCenter);
    QFont timeLabelFont = m_timeLabel->font();
    timeLabelFont.setPointSize(48);
    timeLabelFont.setBold(true);
    m_timeLabel->setFont(timeLabelFont);

    // Create completed work sessions label
    m_completedWorkSessionsLabel = new QLabel(this);
    m_completedWorkSessionsLabel->setAlignment(Qt::AlignCenter);
    updateSessionCounter();

    // Create button layout
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    // Create control buttons
    m_startButton = new QPushButton("Start", this);
    m_pauseButton = new QPushButton("Pause", this);
    m_resetButton = new QPushButton("Reset", this);

    // Create time options
    QGridLayout *optionsLayout = new QGridLayout();
    m_workTimeLabel = new QLabel("Worktime:", this);
    m_workTimeSpinBox = new QSpinBox(this);
    m_workTimeSpinBox->setRange(1, 60);
    m_workTimeSpinBox->setValue(25);
    m_remainingSeconds = m_workTimeSpinBox->value() * 60;

    m_shortBreakTimeLabel = new QLabel("Short break:", this);
    m_shortBreakTimeSpinBox = new QSpinBox(this);
    m_shortBreakTimeSpinBox->setRange(1, 60);
    m_shortBreakTimeSpinBox->setValue(5);

    m_longBreakTimeLabel = new QLabel("Long break:", this);
    m_longBreakTimeSpinBox = new QSpinBox(this);
    m_longBreakTimeSpinBox->setRange(1, 60);
    m_longBreakTimeSpinBox->setValue(15);

    m_cycleLabel = new QLabel("Cycles till long break:", this);
    m_cycleSpinBox = new QSpinBox(this);
    m_cycleSpinBox->setRange(1, 60);
    m_cycleSpinBox->setValue(4);


    QGroupBox *optionsGroup = new QGroupBox("Options", this);

    // Add buttons to button layout
    buttonLayout->addWidget(m_startButton);
    buttonLayout->addWidget(m_pauseButton);
    buttonLayout->addWidget(m_resetButton);

    // Add options to option layout
    optionsLayout->addWidget(m_workTimeLabel, 0, 0);
    optionsLayout->addWidget(m_workTimeSpinBox, 0, 1);
    optionsLayout->addWidget(m_shortBreakTimeLabel, 0, 2);
    optionsLayout->addWidget(m_shortBreakTimeSpinBox, 0, 3);
    optionsLayout->addWidget(m_longBreakTimeLabel, 1, 0);
    optionsLayout->addWidget(m_longBreakTimeSpinBox, 1, 1);
    optionsLayout->addWidget(m_cycleLabel, 1, 2);
    optionsLayout->addWidget(m_cycleSpinBox, 1, 3);

    optionsGroup->setLayout(optionsLayout);

    // Add widgets to main layout
    mainLayout->addWidget(m_phaseLabel);
    mainLayout->addWidget(m_timeLabel);
    mainLayout->addWidget(m_timeProgressBar);
    mainLayout->addWidget(m_completedWorkSessionsLabel);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(optionsGroup);

    setCentralWidget(centralWidget);
    resize(475, 300);
    setWindowTitle("Pomodoro Tool");

    // Adjust layout
    mainLayout->setContentsMargins(25, 25, 25, 25); // Border space
    mainLayout->setSpacing(16); // Space between elements

    // Create countdown timer
    m_countdownTimer = new QTimer(this);
    m_countdownTimer->setInterval(1000);

    // Connect countdown timer
    connect(m_countdownTimer, &QTimer::timeout, this, &MainWindow::onTimeout);

    // Connect control buttons
    connect(m_startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    connect(m_pauseButton, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
    connect(m_resetButton, &QPushButton::clicked, this, &MainWindow::onResetClicked);

    // Connect option spin boxes
    connect(m_workTimeSpinBox, &QSpinBox::valueChanged, this, &MainWindow::onWorkTimeChanged);
    connect(m_shortBreakTimeSpinBox, &QSpinBox::valueChanged, this, &MainWindow::onShortBreakTimeChanged);
    connect(m_longBreakTimeSpinBox, &QSpinBox::valueChanged, this, &MainWindow::onLongBreakTimeChanged);

    // Show the initial remaining time
    updateDisplay();


}

MainWindow::~MainWindow() = default;

void MainWindow::updateDisplay()
{
    // Format remaining seconds as mm:ss
    const int minutes { m_remainingSeconds / 60 };
    const int seconds { m_remainingSeconds % 60 };

    m_timeLabel->setText(QString("%1:%2")
                           .arg(minutes, 2, 10, QChar('0'))
                           .arg(seconds, 2, 10, QChar('0')));

    m_timeProgressBar->setRange(0, currentPhaseDuration());
    m_timeProgressBar->setValue((currentPhaseDuration()-m_remainingSeconds));
}

void MainWindow::onTimeout()
{
    // Decrease remaining time on every tick
    --m_remainingSeconds;

    if (m_remainingSeconds <= 0)
    {
        switchToNextPhase();
    }

    updateDisplay();
}

void MainWindow::onStartClicked()
{
    // Start/Resume the countdown
    m_countdownTimer->start();
}

void MainWindow::onPauseClicked()
{
    // Pause the countdown
    m_countdownTimer->stop();
}

void MainWindow::onResetClicked()
{
    // Stop and reset the countdown
    m_countdownTimer->stop();
    m_remainingSeconds = currentPhaseDuration();
    updateDisplay();
}

/**
 * @brief Returns the configured duration of the current phase.
 * @return Duration in seconds.
 */
int MainWindow::currentPhaseDuration() const
{
    switch(m_phase)
    {
    case Phase::workTime:
        return m_workTimeSpinBox->value() * 60;
    case Phase::shortBreak:
        return m_shortBreakTimeSpinBox->value() * 60;
    case Phase::longBreak:
        return m_longBreakTimeSpinBox->value() * 60;
    }
    return 0;
}

/**
 * @brief Returns the display name of the current phase
 * @return string e.g. "Work phase", "Short break", "Long break"
 */
QString MainWindow::currentPhaseText() const
{
    switch(m_phase)
    {
    case Phase::workTime:
        return "Work phase";
    case Phase::shortBreak:
        return "Short break";
    case Phase::longBreak:
        return "Long break";
    }

    return "-";
}

/**
 * @brief Updates the completed work sessions label.
 */
void MainWindow::updateSessionCounter()
{
    m_completedWorkSessionsLabel->setText(
        QString("Completed work sessions: %1").arg(m_completedWorkSessions));
}

/**
 * @brief switches to the next phase and restarts the countdown.
 */
void MainWindow::switchToNextPhase()
{
    QApplication::beep();

    if(m_phase == Phase::workTime)
    {
        ++m_completedWorkSessions;

        // After the configured number of work cycles -> long break
        if (m_completedWorkSessions >= m_cycleSpinBox->value())
        {
            m_phase = Phase::longBreak;
        }
        else
        {
            m_phase = Phase::shortBreak;
        }
    }
    else
    {
        if (m_phase == Phase::longBreak)
        {
            m_completedWorkSessions = 0; // new round
        }
        m_phase = Phase::workTime;
    }

    updateSessionCounter();
    m_remainingSeconds = currentPhaseDuration();
    m_phaseLabel->setText(currentPhaseText());
    m_countdownTimer->start();
    updateDisplay();
}

void MainWindow::onWorkTimeChanged()
{
    // Check if countdown running
    if (!m_countdownTimer->isActive() &&
        Phase::workTime == m_phase)
    {
        m_remainingSeconds = currentPhaseDuration();
        updateDisplay();
    }

}

void MainWindow::onShortBreakTimeChanged()
{
    // Check if countdown running
    if (!m_countdownTimer->isActive() &&
        Phase::shortBreak == m_phase)
    {
        m_remainingSeconds = currentPhaseDuration();
        updateDisplay();
    }
}

void MainWindow::onLongBreakTimeChanged()
{
    // Check if countdown running
    if (!m_countdownTimer->isActive() &&
        Phase::longBreak == m_phase)
    {
        m_remainingSeconds = currentPhaseDuration();
        updateDisplay();
    }
}

