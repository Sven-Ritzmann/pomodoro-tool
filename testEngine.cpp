#include "pomodoroEngine.h"

#include <QTest>

class TestEngine: public QObject
{
    Q_OBJECT

private slots:
    void simpleSettersAndGettersTest();
    void initialPhaseAndDurationTest();
    void workPhaseEndsInShortBreakTest();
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