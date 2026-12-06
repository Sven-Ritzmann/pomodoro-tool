#include "pomodoroEngine.h"

PomodoroEngine::PomodoroEngine()
{
    m_remainingSeconds = getCurrentPhaseDuration();
    m_currentTimeDuration = m_remainingSeconds;
}

// GETTER

Phase PomodoroEngine::getPhase() const
{
    return m_phase;
}

int PomodoroEngine::getCompletedWorkSessions() const
{
    return m_completedWorkSessions;
}

int PomodoroEngine::getRemainingSeconds() const
{
    return m_remainingSeconds;
}

/**
 * @brief Returns the display name of the current phase
 * @return string e.g. "Work phase", "Short break", "Long break"
 */
std::string PomodoroEngine::getCurrentPhaseText() const
{
    switch(getPhase())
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
 * @brief Returns the configured duration of the current phase.
 * @return Duration in seconds.
 */
int PomodoroEngine::getCurrentPhaseDuration() const
{
    switch(getPhase())
    {
    case Phase::workTime:
        return m_workTime * 60;
    case Phase::shortBreak:
        return m_shortBreakTime * 60;
    case Phase::longBreak:
        return m_longBreakTime * 60;
    }
    return 0;
}

int PomodoroEngine::getCurrentTimeDuration() const
{
    return m_currentTimeDuration;
}

int PomodoroEngine::getWorkTime() const
{
    return m_workTime;
}
int PomodoroEngine::getShortBreakTime() const
{
    return m_shortBreakTime;
}
int PomodoroEngine::getLongBreakTime() const
{
    return m_longBreakTime;
}
int PomodoroEngine::getCycles() const
{
    return m_cycles;
}

// SETTER
void PomodoroEngine::setWorkTime(int minutes)
{
    m_workTime = minutes;
}

void PomodoroEngine::setShortBreakTime(int minutes)
{
    m_shortBreakTime = minutes;
}

void PomodoroEngine::setLongBreakTime(int minutes)
{
    m_longBreakTime = minutes;
}

void PomodoroEngine::setCycles(int cycles)
{
    m_cycles = cycles;
}

void PomodoroEngine::onTimeChanged()
{
    // Check if timer running
    if (!m_running)
    {
        m_remainingSeconds = getCurrentPhaseDuration();
        m_currentTimeDuration = m_remainingSeconds;
    }
}

// TIMER METHODS

bool PomodoroEngine::isRunning() const
{
    return m_running;
}

void PomodoroEngine::reset()
{
    // stop and reset the counter;
    pause();
    m_remainingSeconds = getCurrentPhaseDuration();
    m_currentTimeDuration = m_remainingSeconds;
}

void PomodoroEngine::skipPhase()
{
    switchToNextPhase();
}

void PomodoroEngine::start()
{
    // Start/Resume the countdown
    m_running = true;
}

void PomodoroEngine::pause()
{
    // Pause the countdown
    m_running = false;
}

/**
 * @brief switches to the next phase and restarts the countdown.
 */
void PomodoroEngine::switchToNextPhase()
{

    if(m_phase == Phase::workTime)
    {
        ++m_completedWorkSessions;

        // After the configured number of work cycles -> long break
        if (m_completedWorkSessions >= m_cycles)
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

    m_remainingSeconds = getCurrentPhaseDuration();
    m_currentTimeDuration = m_remainingSeconds;
}

void PomodoroEngine::tick()
{
    if (!isRunning())
        return;
    // Decrease remaining time on every tick
    --m_remainingSeconds;

    if (m_remainingSeconds <= 0)
    {
        switchToNextPhase();
    }
}