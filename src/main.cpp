#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtMultimedia/QAudioOutput>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimediaWidgets/QVideoWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("BVLC");

    QVBoxLayout* layout = new QVBoxLayout(&window);

    QAudioOutput* audioOutput = new QAudioOutput();
    audioOutput->setVolume(0.5);
    QMediaPlayer* player = new QMediaPlayer();
    player->setAudioOutput(audioOutput);
    //connect(player, &QMediaPlayer::positionChanged, this, &MediaExample::positionChanged);
    player->setSource(QUrl::fromLocalFile("/media/D/Pulpit2-desktop2/Wideo/video-2026-04-12_11-03-33 (trimmed).mp4"));
    player->play();

    QVideoWidget* video = new QVideoWidget();
    player->setVideoOutput(video);

    QLabel *label = new QLabel("Press the button below:", &window);
    label->setAlignment(Qt::AlignCenter);

    QPushButton *button = new QPushButton("Press me!", &window);

    layout->addWidget(video);
    layout->addWidget(label);
    layout->addWidget(button);

    window.show();
    return app.exec();
}
