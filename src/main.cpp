#include <iostream>
#include <algorithm>
#include <cmath>
#include <QtGui/QPixmap>
#include <QtGui/QImage>
#include <QtGui/QIcon>
#include <QtGui/QMouseEvent>
#include <QtGui/QResizeEvent>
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
#include <QtWidgets/QProgressBar>
#include <QtMultimedia/QAudioOutput>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimediaWidgets/QVideoWidget>

extern "C" {
    extern const uint8_t _binary_assets_icon_png_start[];
    extern const uint8_t _binary_assets_icon_png_end[];
}

class PlaybackBar : public QProgressBar {
    Q_OBJECT

    Q_PROPERTY(float fvalue READ fvalue WRITE setFValue NOTIFY fvalueChanged)

public:
    explicit PlaybackBar(QWidget* parent = nullptr) : QProgressBar(parent) {
        setTextVisible(false);
    }

    float fvalue() const {
        return m_fvalue;
    }

public Q_SLOTS:
    void setFValue(float value) {
        value = std::clamp(value, 0.0f, 1.0f);
        if (std::abs(m_fvalue - value) < 1e-6f) return;
        m_fvalue = value;
        setValue(f_to_i(m_fvalue));
        emit fvalueChanged(m_fvalue);
    }

Q_SIGNALS:
    void fvalueChanged(float value);
    void clicked(float value);

protected:
    float x_to_f(float x, int width) {
        if (width <= 0) return 0.0f;
        float clamped_x = std::clamp(x, 0.0f, (float)width);
        return clamped_x / (float)width;
    }

    int f_to_i(float f) {
        return qRound(f * maximum());
    }

    void resizeEvent(QResizeEvent* event) {
        setRange(0, event->size().width());
        setValue(f_to_i(m_fvalue));
        QProgressBar::resizeEvent(event);
    }

    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() == Qt::LeftButton) {
            updateValueFromPos(event->position().x());
        }
        QProgressBar::mousePressEvent(event);
        emit clicked(m_fvalue);
    }

    void mouseMoveEvent(QMouseEvent* event) override {
        if (event->buttons() & Qt::LeftButton) {
            updateValueFromPos(event->position().x());
        }
        QProgressBar::mouseMoveEvent(event);
        emit clicked(m_fvalue);
    }

private:
    float m_fvalue = 0.0f;

    void updateValueFromPos(float x) {
        setFValue(x_to_f(x, width()));
    }
};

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

    QHBoxLayout* buttons_layout = new QHBoxLayout();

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

    QHBoxLayout* playback_bar_layout = new QHBoxLayout();

    QLabel* playback_label = new QLabel();
    QLabel* playback_length_label = new QLabel();
    QTime playback_time = QTime::fromMSecsSinceStartOfDay(0);
    QTime playback_length_time = QTime::fromMSecsSinceStartOfDay(0);
    playback_label->setText(playback_time.toString("mm:ss"));
    playback_length_label->setText(playback_length_time.toString("mm:ss"));
    PlaybackBar* playback_bar = new PlaybackBar();

    // TODO: Add volume bar
    // TODO: Add more buttons

    playback_bar_layout->addWidget(playback_label);
    playback_bar_layout->addWidget(playback_bar);
    playback_bar_layout->addWidget(playback_length_label);
    playback_bar_layout->setAlignment(Qt::AlignLeft | Qt::AlignBottom);

    buttons_layout->addWidget(play_button);
    buttons_layout->addWidget(stop_button);
    buttons_layout->setAlignment(Qt::AlignLeft | Qt::AlignBottom);

    v_layout->addWidget(menu_bar);
    v_layout->addWidget(video, 1);
    v_layout->addLayout(playback_bar_layout);
    v_layout->addLayout(buttons_layout);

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
    QObject::connect(player, &QMediaPlayer::durationChanged, play_button, [playback_length_label, &playback_length_time](int64_t duration) {
        playback_length_time = QTime::fromMSecsSinceStartOfDay(duration);
        if(playback_length_time.hour() < 1) {
            playback_length_label->setText(playback_length_time.toString("mm:ss"));
        }else{
            playback_length_label->setText(playback_length_time.toString("HH:mm:ss"));
        }
    });

    QObject::connect(open_action, &QAction::triggered, file_menu, [window, player]() {
        QUrl url = QFileDialog::getOpenFileUrl(window, "Open File");
        player->setSource(url);
    });

    QObject::connect(player, &QMediaPlayer::positionChanged, playback_label, [playback_label, &playback_time, player, playback_bar](int64_t pos) {
        //printf("%ld\n", pos);
        playback_time = QTime::fromMSecsSinceStartOfDay(pos);
        if(playback_time.hour() < 1) {
            playback_label->setText(playback_time.toString("mm:ss"));
        }else{
            playback_label->setText(playback_time.toString("HH:mm:ss"));
        }
        playback_bar->setFValue((float)pos / (float)player->duration());
    });

    QObject::connect(playback_bar, &PlaybackBar::clicked, window, [player](float v) {
        //printf("%f\n", v);
        player->setPosition(v * (float)player->duration());
    });

    window->show();

    return app.exec();
}
