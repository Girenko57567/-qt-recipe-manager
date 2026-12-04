#include <QtWidgets>
#include "core.hpp"

class Window : public QWidget {
    Q_OBJECT
public:
    Core db;
    QVBoxLayout lay;
    QLineEdit input;
    QPushButton addBtn;
    QListWidget list;
    QPushButton delBtn;
    QHBoxLayout nav;
    QPushButton prevBtn;
    QPushButton nextBtn;
    QComboBox days;
    QPushButton dayBtn;
    QListWidget weekList;
    QPushButton clearDayBtn;

    Window() : lay(this), addBtn("Добавить рецепт"), delBtn("Удалить рецепт"), prevBtn("< Пред."), nextBtn("След. >"), dayBtn("В меню"), clearDayBtn("Убрать из меню") {
        db.load();
        setWindowTitle("Менеджер рецептов и меню на неделю");
        resize(420, 560);
        input.setPlaceholderText("Блюдо и рецепт (например: Борщ - свекла, мясо)");

        nav.addWidget(&prevBtn);
        nav.addWidget(&nextBtn);

        lay.addWidget(&input);
        lay.addWidget(&addBtn);
        lay.addWidget(&list);
        lay.addWidget(&delBtn);
        lay.addLayout(&nav);
        lay.addWidget(&days);
        lay.addWidget(&dayBtn);
        lay.addWidget(&weekList);
        lay.addWidget(&clearDayBtn);

        connect(&addBtn, SIGNAL(clicked()), this, SLOT(onAdd()));
        connect(&delBtn, SIGNAL(clicked()), this, SLOT(onDel()));
        connect(&dayBtn, SIGNAL(clicked()), this, SLOT(onDay()));
        connect(&clearDayBtn, SIGNAL(clicked()), this, SLOT(onClearDay()));
        connect(&prevBtn, SIGNAL(clicked()), this, SLOT(onPrev()));
        connect(&nextBtn, SIGNAL(clicked()), this, SLOT(onNext()));
        update();
    }

public slots:
    void update() {
        list.clear();
        list.addItems(db.recipes);
        days.clear();
        days.addItems(db.getDates());
        weekList.clear();
        weekList.addItems(db.getWeekMenu());
    }

    void onAdd() {
        db.add(input.text());
        db.save();
        input.clear();
        update();
    }

    void onDel() {
        db.remove(list.currentRow());
        db.save();
        update();
    }

    void onDay() {
        if (list.currentRow() >= 0) {
            db.setDay(days.currentText(), db.recipes.at(list.currentRow()));
            db.save();
            update();
        }
    }

    void onClearDay() {
        if (weekList.currentRow() >= 0) {
            db.clearDay(weekList.currentRow());
            db.save();
            update();
        }
    }

    void onPrev() { db.weekOffset--; update(); }
    void onNext() { db.weekOffset++; update(); }
};

int main(int argc, char* argv[]) {
    QApplication a(argc, argv);
    Window w;
    w.show();
    return a.exec();
}
#include "main.moc"
