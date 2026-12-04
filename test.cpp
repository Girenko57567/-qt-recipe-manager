#include <QtTest>
#include "core.hpp"

class TestCore : public QObject {
    Q_OBJECT
private slots:
    void test() {
        Core c;
        c.add("");
        QCOMPARE(c.recipes.size(), 0);

        c.add("Борщ");
        QString today = c.dayStr(0);
        c.setDay(today, "Борщ");
        c.save("t.ini");

        Core c2;
        c2.load("t.ini");
        QCOMPARE(c2.getWeekMenu().at(0), today + ": Борщ");

        c2.clearDay(0);
        QCOMPARE(c2.getWeekMenu().at(0), today + ": -");

        c2.remove(0);
        QCOMPARE(c2.recipes.size(), 0);

        c2.weekOffset = 2;
        QCOMPARE(c2.getWeekMenu().at(0), c2.dayStr(0) + ": -");

        QFile::remove("t.ini");
    }
};
QTEST_MAIN(TestCore)
#include "test.moc"
