#pragma once
#include <QSettings>
#include <QStringList>
#include <QVariantMap>
#include <QDate>
#include <QLocale>

class Core {
public:
    QStringList recipes;
    QVariantMap calendar;
    int weekOffset = 0;

    QString dayStr(int i) {
        QDate d = QDate::currentDate().addDays(weekOffset * 7 + i);
        return QLocale(QLocale::Russian).toString(d, "dd.MM (ddd)");
    }

    QStringList getDates() {
        return { dayStr(0), dayStr(1), dayStr(2), dayStr(3), dayStr(4), dayStr(5), dayStr(6) };
    }

    QStringList getWeekMenu() {
        return {
            dayStr(0) + ": " + calendar.value(dayStr(0), "-").toString(),
            dayStr(1) + ": " + calendar.value(dayStr(1), "-").toString(),
            dayStr(2) + ": " + calendar.value(dayStr(2), "-").toString(),
            dayStr(3) + ": " + calendar.value(dayStr(3), "-").toString(),
            dayStr(4) + ": " + calendar.value(dayStr(4), "-").toString(),
            dayStr(5) + ": " + calendar.value(dayStr(5), "-").toString(),
            dayStr(6) + ": " + calendar.value(dayStr(6), "-").toString()
        };
    }

    void add(QString text) {
        if (text != "") recipes.append(text);
    }

    void remove(int row) {
        if (row >= 0 && row < recipes.size()) recipes.removeAt(row);
    }

    void setDay(QString date, QString dish) {
        if (date != "" && dish != "") calendar[date] = dish;
    }

    void clearDay(int dayIndex) {
        if (dayIndex >= 0 && dayIndex < 7) calendar.remove(dayStr(dayIndex));
    }

    void save(QString path = "db.ini") {
        QSettings s(path, QSettings::IniFormat);
        s.setValue("recipes", recipes);
        s.setValue("calendar", calendar);
    }

    void load(QString path = "db.ini") {
        QSettings s(path, QSettings::IniFormat);
        recipes = s.value("recipes").toStringList();
        calendar = s.value("calendar").toMap();
    }
};
