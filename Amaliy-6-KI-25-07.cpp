// =============================================================
// GUI_KI_25_07 — Uyga vazifa 6: Birliklar konvertori
// KI_25_07 — MAMADALIYEV JAVLONBEK
// Alohida (mustaqil) dastur. Qt Widgets.
// =============================================================

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>
#include <QFont>
#include <QStringList>

static QWidget *task6()
{
    QWidget *w = new QWidget;
    auto *root = new QVBoxLayout(w);
    auto *title = new QLabel("UZUNLIK KONVERTORI");
    QFont tf = title->font(); tf.setBold(true); tf.setPointSize(14); title->setFont(tf);
    root->addWidget(title);

    auto *value = new QLineEdit; value->setPlaceholderText("Qiymat");
    auto *from = new QComboBox;
    auto *to = new QComboBox;
    from->addItems(QStringList() << "km" << "m" << "sm" << "mm");
    to->addItems(QStringList() << "km" << "m" << "sm" << "mm");
    auto *result = new QLineEdit; result->setReadOnly(true);

    auto *grid = new QGridLayout;
    grid->addWidget(new QLabel("Qiymat:"), 0, 0); grid->addWidget(value, 0, 1);
    grid->addWidget(new QLabel("Dan:"), 1, 0);     grid->addWidget(from, 1, 1);
    grid->addWidget(new QLabel("Ga:"), 2, 0);      grid->addWidget(to, 2, 1);
    grid->addWidget(new QLabel("Natija:"), 3, 0);  grid->addWidget(result, 3, 1);
    root->addLayout(grid);

    auto *calc = new QPushButton("Hisoblash");
    auto *clear = new QPushButton("Tozalash");
    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch(); btnRow->addWidget(calc); btnRow->addWidget(clear);
    root->addLayout(btnRow);
    root->addStretch();

    auto factor = [](const QString &u) -> double {
        if (u == "km") return 1000.0;
        if (u == "m")  return 1.0;
        if (u == "sm") return 0.01;
        return 0.001;
    };
    QObject::connect(calc, &QPushButton::clicked, [=]() {
        bool ok = false;
        double v = value->text().toDouble(&ok);
        if (!ok) {
            QMessageBox::warning(w, "Xato", "Noto'g'ri qiymat kiritildi."); return;
        }
        double meters = v * factor(from->currentText());
        result->setText(QString::number(meters / factor(to->currentText()), 'f', 6)
                        + " " + to->currentText());
    });
    QObject::connect(clear, &QPushButton::clicked, [=]() {
        value->clear(); result->clear();
    });
    return w;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget *w = task6();
    w->setWindowTitle("6-vazifa — Birliklar konvertori");
    w->resize(520, 340);
    w->show();
    return app.exec();
}
