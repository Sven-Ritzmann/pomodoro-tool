#include "pomodoroEngine.h"

#include <QTest>

class TestEngine: public QObject
{
    Q_OBJECT

private slots:
    void simpleSettersAndGettersTest();
    void initialPhaseAndDurationTest();
    void workPhaseEndsInShortBreakTest();
    void shortBreakEndsInWorkPhaseTest();
    void workPhaseEndsInLongBreakTest();
    void longBreakEndsInWorkPhaseAndResetsCounterTest();
    void skipPhaseAdvancesPhaseTest();

private:
    void runTicks(PomodoroEngine &engine, int count)
        {
            for (int i = 0; i < count; ++i)
                engine.tick();
        }
};

void TestEngine::simpleSettersAndGettersTest()
{
    int setValue = 42;
    PomodoroEngine engine;

    engine.setWorkTime(setValue);
    engine.setShortBreakTime(setValue);
    engine.setLongBreakTime(setValue);
    engine.setCycles(setValue);

    QCOMPARE(engine.getWorkTime(), setValue);
    QCOMPARE(engine.getShortBreakTime(), setValue);
    QCOMPARE(engine.getLongBreakTime(), setValue);
    QCOMPARE(engine.getCycles(), setValue);
}

void TestEngine::initialPhaseAndDurationTest()
{
    PomodoroEngine engine;

    QCOMPARE(engine.getPhase(), Phase::workTime);
    QCOMPARE(engine.getCurrentPhaseDuration(), engine.getWorkTime() * 60);
    QCOMPARE(engine.getRemainingSeconds(), engine.getCurrentPhaseDuration());
    QVERIFY(!engine.isRunning());
}

void TestEngine::workPhaseEndsInShortBreakTest()
{
    PomodoroEngine engine;

    engine.setWorkTime(1);
    engine.onTimeChanged();
    engine.start();
    runTicks(engine, (engine.getWorkTime()*60));

    QCOMPARE(engine.getPhase(), Phase::shortBreak);
    QCOMPARE(engine.getCompletedWorkSessions(), 1);
    QCOMPARE(engine.getRemainingSeconds(), engine.getShortBreakTime() * 60);
}

void TestEngine::shortBreakEndsInWorkPhaseTest()
{
    PomodoroEngine engine;

    engine.setWorkTime(2);
    engine.setShortBreakTime(1);
    engine.onTimeChanged();
    engine.start();

    // skip first work phase
    engine.skipPhase();

    // run first short break with ticks
    runTicks(engine, (engine.getShortBreakTime()*60));

    QCOMPARE(engine.getPhase(), Phase::workTime);
    QCOMPARE(engine.getRemainingSeconds(), engine.getWorkTime() * 60);
}

void TestEngine::workPhaseEndsInLongBreakTest()
{
    PomodoroEngine engine;

    engine.setWorkTime(2);
    engine.setShortBreakTime(1);
    engine.setLongBreakTime(3);
    engine.setCycles(4);
    engine.onTimeChanged();
    engine.start();

    // skip 3 full (work + short break) pairs -> sessions = 3,
    // so the NEXT work phase ends in the long break
    for (int phaseIdx = 0; phaseIdx < (2 * (engine.getCycles() - 1)); ++phaseIdx)
    {
        engine.skipPhase();
    }

    // run till long break with ticks
    runTicks(engine, (engine.getWorkTime()*60));

    QCOMPARE(engine.getPhase(), Phase::longBreak);
    QCOMPARE(engine.getRemainingSeconds(), engine.getLongBreakTime() * 60);
}

void TestEngine::longBreakEndsInWorkPhaseAndResetsCounterTest()
{
    PomodoroEngine engine;
    engine.setWorkTime(1);
    engine.setShortBreakTime(1);
    engine.setLongBreakTime(1);
    engine.setCycles(2);
    engine.onTimeChanged();
    engine.start();

    runTicks(engine, 4 * 60);   // work + short + work -> = long break start

    QCOMPARE(engine.getPhase(), Phase::workTime);
    QCOMPARE(engine.getCompletedWorkSessions(), 0);
}

void TestEngine::skipPhaseAdvancesPhaseTest()
{
    PomodoroEngine engine;
    QCOMPARE(engine.getPhase(), Phase::workTime);

    engine.skipPhase();

    QCOMPARE(engine.getPhase(), Phase::shortBreak);
    QCOMPARE(engine.getCompletedWorkSessions(), 1);
    QCOMPARE(engine.getRemainingSeconds(), engine.getShortBreakTime() * 60);
}




QTEST_MAIN(TestEngine)
#include "testEngine.moc"