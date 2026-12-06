#ifndef POMODOROENGINE_H
#define POMODOROENGINE_H

#include <string>


// Timer state
enum class Phase {workTime, shortBreak, longBreak};


/*
 * The countdown logic
 */

class PomodoroEngine
{
public:
    PomodoroEngine();

    // can be used for slots, observers

    void onTimeChanged();

    // options

    void start();
    void pause();
    void reset();
    void skipPhase();
    bool isRunning() const;

    // clock - tick - call it once per second
    void tick();

    // getter
    Phase getPhase() const;
    int getRemainingSeconds() const;
    int getCompletedWorkSessions() const;
    std::string getCurrentPhaseText() const; // "Focus", "Short break", "Long break"
    int getCurrentPhaseDuration() const; // duration of the current phase in seconds
    int getCurrentTimeDuration() const;

    int getWorkTime() const;
    int getShortBreakTime() const;
    int getLongBreakTime() const;
    int getCycles() const;


    // setter
    void setWorkTime(int minutes);
    void setShortBreakTime(int minutes);
    void setLongBreakTime(int minutes);
    void setCycles(int cycles);

private:
    void switchToNextPhase();

    int m_completedWorkSessions = 0;

    Phase m_phase = Phase::workTime;

    bool m_running = false;

    int m_currentTimeDuration  = 0;

    int m_workTime = 25;
    int m_shortBreakTime = 5;
    int m_longBreakTime = 15;
    int m_cycles = 4;  // cycle till long pause

    int m_remainingSeconds = 0;
};

#endif // POMODOROENGINE_H
