#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QTabWidget>
#include <QVBoxLayout>

static QHBoxLayout *row(QVBoxLayout *gallery, const char *caption)
{
    auto *line = new QHBoxLayout;
    line->setSpacing(8);
    auto *label = new QLabel(caption);
    label->setFixedWidth(120);
    line->addWidget(label);
    gallery->addLayout(line);
    return line;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Redmond2K Reference - Qt 6");
    window.resize(640, 540);
    auto *gallery = new QVBoxLayout(&window);
    gallery->setContentsMargins(12, 12, 12, 12);
    gallery->setSpacing(8);

    auto *line = row(gallery, "Buttons");
    auto *button = new QPushButton("Enabled");
    line->addWidget(button);
    auto *disabledButton = new QPushButton("Disabled");
    disabledButton->setEnabled(false);
    line->addWidget(disabledButton);
    line->addStretch();

    line = row(gallery, "Text fields");
    line->addWidget(new QLineEdit("Editable"), 1);
    auto *disabledText = new QLineEdit("Disabled");
    disabledText->setEnabled(false);
    line->addWidget(disabledText, 1);

    line = row(gallery, "Check boxes");
    auto *checked = new QCheckBox("Checked");
    checked->setChecked(true);
    line->addWidget(checked);
    line->addWidget(new QCheckBox("Unchecked"));
    auto *disabledCheck = new QCheckBox("Disabled");
    disabledCheck->setChecked(true);
    disabledCheck->setEnabled(false);
    line->addWidget(disabledCheck);
    line->addStretch();

    line = row(gallery, "Radio buttons");
    auto *first = new QRadioButton("First");
    first->setChecked(true);
    line->addWidget(first);
    line->addWidget(new QRadioButton("Second"));
    line->addStretch();

    line = row(gallery, "Drop-down");
    auto *choice = new QComboBox;
    choice->addItems({"Choice A", "Choice B", "Choice C"});
    line->addWidget(choice);
    line->addStretch();

    line = row(gallery, "Progress (60%)");
    auto *progress = new QProgressBar;
    progress->setValue(60);
    progress->setTextVisible(false);
    line->addWidget(progress, 1);

    auto *tabs = new QTabWidget;
    auto *list = new QListWidget;
    list->setMinimumHeight(140);
    list->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    for (int i = 1; i <= 24; ++i)
        list->addItem(QString("Item %1").arg(i, 2, 10, QChar('0')));
    list->setCurrentRow(1);
    tabs->addTab(list, "List");
    auto *other = new QLabel("Second tab");
    other->setAlignment(Qt::AlignCenter);
    tabs->addTab(other, "Other");
    gallery->addWidget(tabs, 1);
    button->setFocus();

    window.show();
    return app.exec();
}
