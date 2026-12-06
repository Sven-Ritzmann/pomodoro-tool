# 🍅 pomodoro-tool

A simple Pomodoro timer built with C++ and Qt (Widgets).

## Screenshot
![Screenshot of pomodoro-tool](img/screenshot_pomodoro_tool.png)

## Features
- Pomodoro cycle: work phase, short break, long break
- Configure durations (1-60 minutes) and cycle count
- Completed work session counter
- Progress bar for the current phase
- Acoustic signal on phase change
- Combined start/pause toggle button
- Skip phase button to jump to the next phase
- GUI-independent countdown engine (pure C++, no Qt dependency) with unit tests

## Requirements

- Qt 6
- A compiler with C++17 support
- CMake 3.19+

## Build

```bash
# Clone the repository
git clone https://github.com/Sven-Ritzmann/pomodoro-tool.git
```

The easiest way to build this project is with [Qt Creator](https://www.qt.io/development/tools/qt-creator-ide):

1. Clone the repository and open the `CMakeLists.txt` via **File → Open File or Project...**
2. Select your preferred kit (e.g. Desktop Qt 6.x MinGW or MSVC)
3. Press **Run** (Ctrl+R) — Qt Creator configures and builds automatically.



## Usage

1. Adjust the durations in the options panel
2. Press **Start** to begin the countdown — the same button pauses and resumes the timer
3. Press **Skip phase** to end the current phase early and jump to the next one
4. Take your break when the phase changes automatically
5. Press **Reset** to restart the current phase from the beginning

## Tests

The countdown logic lives in `pomodoroEngine` and is fully separated from the GUI,
so it is covered by unit tests based on Qt Test

## Project structure
```bash
|- CMakeLists.txt     # Build configuration
|- LICENSE
|- main.cpp           # Application entry point
|- mainwindow.h       # GUI declaration
|- mainwindow.cpp     # GUI implementation
|- pomodoroEngine.h   # Countdown logic declaration (pure C++)
|- pomodoroEngine.cpp # Countdown logic implementation
|- testEngine.cpp     # Unit tests for the engine (Qt Test)
|- img/               # Screenshot
|- README.md
```

## Disclaimer
This tool is provided "as is", without warranty of any kind. Use at your own risk. See [LICENSE](LICENSE) for details.
