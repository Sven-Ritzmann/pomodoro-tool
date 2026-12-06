#include "pomodoroEngine.h"

#include <QTest>

class TestEngine: public QObject
{
    Q_OBJECT

private slots:
    void setWorkTimeTest();
};

void TestEngine::setWorkTimeTest()
{
    PomodoroEngine pomodoroEngine;
    pomodoroEngine.setWorkTime(5);
    QCOMPARE(pomodoroEngine.getWorkTime(), 5);
}

QTEST_MAIN(TestEngine)
#include "testEngine.moc"