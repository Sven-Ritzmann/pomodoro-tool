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
    m_phaseLabel = new QLabel(QString::fromStdString(m_pomodoroEngine.getCurrentPhaseText()), this);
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
    m_startAndPauseButton = new QPushButton(this);
    m_resetButton = new QPushButton("Reset", this);
    m_skipButton = new QPushButton("Skip phase", this);

    // Create time options
    QGridLayout *optionsLayout = new QGridLayout();
    m_workTimeLabel = new QLabel("Worktime:", this);
    m_workTimeSpinBox = new QSpinBox(this);
    m_workTimeSpinBox->setRange(1, 60);
    m_workTimeSpinBox->setValue(m_pomodoroEngine.getWorkTime());

    m_shortBreakTimeLabel = new QLabel("Short break:", this);
    m_shortBreakTimeSpinBox = new QSpinBox(this);
    m_shortBreakTimeSpinBox->setRange(1, 60);
    m_shortBreakTimeSpinBox->setValue(m_pomodoroEngine.getShortBreakTime());

    m_longBreakTimeLabel = new QLabel("Long break:", this);
    m_longBreakTimeSpinBox = new QSpinBox(this);
    m_longBreakTimeSpinBox->setRange(1, 60);
    m_longBreakTimeSpinBox->setValue(m_pomodoroEngine.getLongBreakTime());

    m_cycleLabel = new QLabel("Cycles till long break:", this);
    m_cycleSpinBox = new QSpinBox(this);
    m_cycleSpinBox->setRange(1, 60);
    m_cycleSpinBox->setValue(m_pomodoroEngine.getCycles());


    QGroupBox *optionsGroup = new QGroupBox("Options", this);

    // Add buttons to button layout
    buttonLayout->addWidget(m_startAndPauseButton);
    buttonLayout->addWidget(m_resetButton);
    buttonLayout->addWidget(m_skipButton);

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
    connect(m_startAndPauseButton, &QPushButton::clicked, this, &MainWindow::onStartAndPauseClicked);
    connect(m_resetButton, &QPushButton::clicked, this, &MainWindow::onResetClicked);
    connect(m_skipButton, &QPushButton::clicked, this, &MainWindow::onSkipClicked);

    // Connect option spin boxes
    connect(m_workTimeSpinBox, &QSpinBox::valueChanged, this, &MainWindow::onTimeChanged);
    connect(m_shortBreakTimeSpinBox, &QSpinBox::valueChanged, this, &MainWindow::onTimeChanged);
    connect(m_longBreakTimeSpinBox, &QSpinBox::valueChanged, this, &MainWindow::onTimeChanged);
    connect(m_cycleSpinBox, &QSpinBox::valueChanged, this,  &MainWindow::onCycleChanged);

    // Show the initial remaining time
    updateButtonStates();
    updateDisplay();


}

MainWindow::~MainWindow() = default;

void MainWindow::updateDisplay()
{
    // Format remaining seconds as mm:ss
    const int minutes { m_pomodoroEngine.getRemainingSeconds() / 60 };
    const int seconds { m_pomodoroEngine.getRemainingSeconds() % 60 };

    m_timeLabel->setText(QString("%1:%2")
                           .arg(minutes, 2, 10, QChar('0'))
                           .arg(seconds, 2, 10, QChar('0')));

    m_timeProgressBar->setRange(0, m_pomodoroEngine.getCurrentTimeDuration());
    m_timeProgressBar->setValue((m_pomodoroEngine.getCurrentTimeDuration() - m_pomodoroEngine.getRemainingSeconds()));
}

void MainWindow::updateButtonStates()
{
    if (m_pomodoroEngine.isRunning())
    {
        m_startAndPauseButton->setText("Pause");
    } else
    {
        m_startAndPauseButton->setText("Start");
    }
}

void MainWindow::onStartAndPauseClicked()
{
    // Start/Resume the countdown
    if (!m_pomodoroEngine.isRunning())
    {
        m_pomodoroEngine.start();
        m_countdownTimer->start();
    } else
    {
        // Pause the countdown
        m_pomodoroEngine.pause();
        m_countdownTimer->stop();
    }
    updateButtonStates();
}

void MainWindow::onResetClicked()
{
    // Stop and reset the countdown
    m_pomodoroEngine.reset();
    m_countdownTimer->stop();
    updateButtonStates();
    updateDisplay();
}

void MainWindow::onSkipClicked()
{
    m_pomodoroEngine.skipPhase();
    updateSessionCounter();
    m_phaseLabel->setText(QString::fromStdString(m_pomodoroEngine.getCurrentPhaseText()));
    updateDisplay();
}

/**
 * @brief Updates the completed work sessions label.
 */
void MainWindow::updateSessionCounter()
{
    m_completedWorkSessionsLabel->setText(
        QString("Completed work sessions: %1").arg(m_pomodoroEngine.getCompletedWorkSessions()));
}

void MainWindow::onTimeout()
{
    const Phase phaseBefore = m_pomodoroEngine.getPhase();

    m_pomodoroEngine.tick();

    if (m_pomodoroEngine.getPhase() != phaseBefore) {
        QApplication::beep();
        updateSessionCounter();
        m_phaseLabel->setText(QString::fromStdString(m_pomodoroEngine.getCurrentPhaseText()));
    }

    updateDisplay();
}

void MainWindow::onTimeChanged()
{
    // Check if countdown running
    m_pomodoroEngine.setWorkTime(m_workTimeSpinBox->value());

    m_pomodoroEngine.setShortBreakTime(m_shortBreakTimeSpinBox->value());

    m_pomodoroEngine.setLongBreakTime(m_longBreakTimeSpinBox->value());

    m_pomodoroEngine.onTimeChanged();
    updateDisplay();
}

void MainWindow::onCycleChanged()
{
    m_pomodoroEngine.setCycles(m_cycleSpinBox->value());
}