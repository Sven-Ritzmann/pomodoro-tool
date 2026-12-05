#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Create central widget
    QWidget *centralWidget  = new QWidget(this);

    // Create main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Create phase label
    phaseLabel = new QLabel("Focus", this);
    phaseLabel->setAlignment(Qt::AlignCenter);

    // Create time label
    timeLabel = new QLabel("--:--", this);
    timeLabel->setAlignment(Qt::AlignCenter);


    // Create button layout
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    // Create control buttons
    startButton = new QPushButton("Start", this);
    pauseButton = new QPushButton("Pause", this);
    resetButton = new QPushButton("Reset", this);

    // Create time options
    QGridLayout *optionsLayout = new QGridLayout();
    workTimeLabel = new QLabel("Worktime:", this);
    workTimeSpinBox = new QSpinBox(this);
    workTimeSpinBox->setRange(0, 60);
    workTimeSpinBox->setValue(25);

    shortPauseTimeLabel = new QLabel("Short pause:", this);
    shortPauseTimeSpinBox = new QSpinBox(this);
    shortPauseTimeSpinBox->setRange(0, 60);
    shortPauseTimeSpinBox->setValue(5);

    longPauseTimeLabel = new QLabel("Long pause:", this);
    longPauseTimeSpinBox = new QSpinBox(this);
    longPauseTimeSpinBox->setRange(0, 60);
    longPauseTimeSpinBox->setValue(15);

    cycleLabel = new QLabel("Cycles till long pause:", this);
    cycleSpinBox = new QSpinBox(this);
    cycleSpinBox->setRange(0, 60);
    cycleSpinBox->setValue(4);


    QGroupBox *optionsGroup = new QGroupBox("Options", this);

    // Add buttons to button layout
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(pauseButton);
    buttonLayout->addWidget(resetButton);

    // Add options to option layout
    optionsLayout->addWidget(workTimeLabel);
    optionsLayout->addWidget(workTimeSpinBox);
    optionsLayout->addWidget(shortPauseTimeLabel);
    optionsLayout->addWidget(shortPauseTimeSpinBox);
    optionsLayout->addWidget(longPauseTimeLabel);
    optionsLayout->addWidget(longPauseTimeSpinBox);
    optionsLayout->addWidget(cycleLabel);
    optionsLayout->addWidget(cycleSpinBox);

    optionsGroup->setLayout(optionsLayout);

    // Add widgets to main layout
    mainLayout->addWidget(phaseLabel);
    mainLayout->addWidget(timeLabel);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(optionsGroup);

    setCentralWidget(centralWidget);
    setWindowTitle("Pomodoro Tool");

    // Create countdown timer
    countdownTimer = new QTimer(this);
    countdownTimer->setInterval(1000);

    // Connect countdown timer
    connect(countdownTimer, &QTimer::timeout, this, &MainWindow::onTimeout);

    // Connect control buttons
    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    connect(pauseButton, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::onResetClicked);



    // Show the initial remaining time
    updateDisplay();


}

MainWindow::~MainWindow() = default;

void MainWindow::updateDisplay()
{
    // Format remaining seconds as mm:ss
    const int minutes { remainingSeconds / 60 };
    const int seconds { remainingSeconds % 60 };

    timeLabel->setText(QString("%1:%2")
                           .arg(minutes, 2, 10, QChar('0'))
                           .arg(seconds, 2, 10, QChar('0')));
}

void MainWindow::onTimeout()
{
    // Decrease remaining time on every tick
    --remainingSeconds;

    if (remainingSeconds <= 0)
    {
        remainingSeconds = 0;
        countdownTimer->stop();
    }

    updateDisplay();
}

void MainWindow::onStartClicked()
{
    // Start/Resume the countdown
    countdownTimer->start();
}

void MainWindow::onPauseClicked()
{
    // Pause the countdown
    countdownTimer->stop();
}

void MainWindow::onResetClicked()
{
    // Stop and reset the countdown
    countdownTimer->stop();
    remainingSeconds = 25 * 60; // 25 minutes -> classic pomodoro 25min-5min
    updateDisplay();
}

