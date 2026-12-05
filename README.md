# 🍅 pomodoro-tool

A simple Pomodoro timer built with C++ and Qt (Widgets).

## Screenshot
![Screenshot of pomodoro-tool](img/screenshot_pomodoro_tool.png)

## Features
- Pomodoro cycle: work phase, short pause, long pause
- Configure durations (1-60 minutes) and cycle count
- Completed work session counter
- Progress bar for the current phase
- Acoustic signal on phase change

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
2. Press **Start** to begin the countdown
3. Take your break when the phase changes automatically
4. Press **Reset** to restart the current phase from the beginning

## Project structure
``` bash
|- CMakeLists.txt # Build configuration
|- LICENSE
|- main.cpp
|- mainwindow.cpp
|- mainwindow.h
|- README.md 
```


## Disclaimer
This tool is provided "as is", without warranty of any kind. Use at your own risk. See [LICENSE](LICENSE) for details.
