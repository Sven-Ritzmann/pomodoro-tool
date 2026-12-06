cmake_minimum_required(VERSION 3.19)
project(pomodoro-tool LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Test)

qt_standard_project_setup()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)


qt_add_executable(pomodoro-tool
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    pomodoroEngine.h pomodoroEngine.cpp
)

qt_add_executable(tst_engine
    WIN32 MACOSX_BUNDLE
    pomodoroEngine.cpp
    testEngine.cpp
)

target_link_libraries(pomodoro-tool
    PRIVATE
        Qt::Core
        Qt::Widgets
)

target_link_libraries(tst_engine
    PRIVATE
        Qt::Test
        Qt::Widgets
)

add_test(Name tst_engine COMMNAND TestEngine)

install(TARGETS pomodoro-tool
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET pomodoro-tool
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
