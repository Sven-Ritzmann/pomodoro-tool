#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>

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

    // Add buttons to button layout
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(pauseButton);
    buttonLayout->addWidget(resetButton);

    // Add widgets to main layout
    mainLayout->addWidget(phaseLabel);
    mainLayout->addWidget(timeLabel);
    mainLayout->addLayout(buttonLayout);

    setCentralWidget(centralWidget);
    resize(300, 100);
    setWindowTitle("Pomodoro Tool");

}

MainWindow::~MainWindow() = default;
