#include <QtGui/QPixmap>
#include <QtGui/QImage>
#include <QtGui/QIcon>
#include <QtCore/QUrl>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStyle>
#include <QtWidgets/QFileDialog>
#include <QtMultimedia/QAudioOutput>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimediaWidgets/QVideoWidget>

extern "C" {
    extern const uint8_t _binary_assets_icon_png_start[];
    extern const uint8_t _binary_assets_icon_png_end[];
}

int main(int argc, char *argv[]) {

    QApplication app = QApplication(argc, argv);

    QWidget* window = new QWidget();
    window->setWindowTitle("BVLC");

    QPixmap* window_icon_pixmap = new QPixmap();
    window_icon_pixmap->loadFromData(_binary_assets_icon_png_start, _binary_assets_icon_png_end - _binary_assets_icon_png_start);

    QIcon* window_icon = new QIcon();
    window_icon->addPixmap(*window_icon_pixmap);

    window->setWindowIcon(*window_icon);

    QStyle* style = window->style();

    QIcon file_icon = QIcon::fromTheme(QIcon::ThemeIcon::DocumentOpen, style->standardIcon(QStyle::SP_FileIcon));

    QVBoxLayout* v_layout = new QVBoxLayout(window);

    QMenuBar* menu_bar = new QMenuBar();
    menu_bar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    QMenu* file_menu = menu_bar->addMenu("File");
    QAction* open_action = new QAction(file_icon, "Open");
    file_menu->addAction(open_action);

    QAudioOutput* audioOutput = new QAudioOutput();
    audioOutput->setVolume(0.5);
    QMediaPlayer* player = new QMediaPlayer();
    player->setAudioOutput(audioOutput);
    //connect(player, &QMediaPlayer::positionChanged, this, &MediaExample::positionChanged);
    //player->setSource(QUrl::fromLocalFile("/media/D/Pulpit2-desktop2/Wideo/9convert.com - stan postanowień noworocznych.mp4"));
    //player->play();

    QVideoWidget* video = new QVideoWidget();
    player->setVideoOutput(video);

    QHBoxLayout* h_layout = new QHBoxLayout(window);

    QIcon play_icon  = QIcon::fromTheme(QIcon::ThemeIcon::MediaPlaybackStart, style->standardIcon(QStyle::SP_MediaPlay));
    QIcon pause_icon = QIcon::fromTheme(QIcon::ThemeIcon::MediaPlaybackPause, style->standardIcon(QStyle::SP_MediaPause));
    QIcon stop_icon  = QIcon::fromTheme(QIcon::ThemeIcon::MediaPlaybackStop,  style->standardIcon(QStyle::SP_MediaStop));

    //QLabel* play_icon_label  = new QLabel();
    //QLabel* pause_icon_label = new QLabel();
    //QLabel* stop_icon_label  = new QLabel();
    //play_icon_label->setPixmap(play_icon.pixmap(32));
    //pause_icon_label->setPixmap(pause_icon.pixmap(32));
    //stop_icon_label->setPixmap(stop_icon.pixmap(32));

    QPushButton *play_button  = new QPushButton();
    QPushButton *stop_button  = new QPushButton();
    play_button->setIcon(play_icon);
    stop_button->setIcon(stop_icon);

    // TODO: Add timeline bar
    // TODO: Add volume bar
    // TODO: Add more buttons

    h_layout->addWidget(play_button);
    h_layout->addWidget(stop_button);
    h_layout->setAlignment(Qt::AlignLeft);

    v_layout->addWidget(menu_bar);
    v_layout->addWidget(video);
    v_layout->addLayout(h_layout);

    QObject::connect(play_button, &QPushButton::clicked, player, [player, play_icon, pause_icon]() {
        switch (player->playbackState()) {
            case QMediaPlayer::PlayingState:
                player->pause();
            break;
            case QMediaPlayer::PausedState:
            case QMediaPlayer::StoppedState:
                player->play();
            break;
        }
    });
    QObject::connect(player, &QMediaPlayer::playbackStateChanged, play_button, [player, play_button, play_icon, pause_icon](QMediaPlayer::PlaybackState state) {
        switch (state) {
            case QMediaPlayer::PlayingState:
                play_button->setIcon(pause_icon);
            break;
            case QMediaPlayer::PausedState:
            case QMediaPlayer::StoppedState:
                play_button->setIcon(play_icon);
            break;
        }
    });
    QObject::connect(stop_button, &QPushButton::clicked, player, &QMediaPlayer::stop);

    QObject::connect(open_action, &QAction::triggered, file_menu, [window, player]() {
        QUrl url = QFileDialog::getOpenFileUrl(window, "Open File");
        player->setSource(url);
    });

    window->show();

    return app.exec();
}
