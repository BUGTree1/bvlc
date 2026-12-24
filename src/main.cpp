#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("BVLC");
    window.resize(300, 150);

    QVBoxLayout *layout = new QVBoxLayout(&window);

    QLabel *label = new QLabel("Press the button below:", &window);
    label->setAlignment(Qt::AlignCenter);

    QPushButton *button = new QPushButton("Press me!", &window);

    layout->addWidget(label);
    layout->addWidget(button);

    int counter = 0;
    QObject::connect(button, &QPushButton::clicked, [label, &counter]() {
        counter++;
        label->setText(QString("Pressed %1 times!").arg(counter));
    });

    window.show();
    return app.exec();
}
