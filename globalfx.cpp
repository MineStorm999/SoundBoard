#include "globalfx.h"
#include <QCoreApplication>
#include <QDir>
#include <QProcess>

GlobalFX::GlobalFX(QAudioEngine *engine, QWidget *parent)
    : FX{parent}
{
    setType(global);
    m_rightSound = new QSpatialSound(engine);
    m_leftSound = new QSpatialSound(engine);

    m_rightSound->setPosition({200, 0, 0});
    m_leftSound->setPosition({-200, 0, 0});

    m_rightSound->stop();
    m_leftSound->stop();

    m_rightSound->setAutoPlay(false);
    m_leftSound->setAutoPlay(false);

    m_rightSound->setLoops(QSpatialSound::Loops::Infinite);
    m_leftSound->setLoops(QSpatialSound::Loops::Infinite);

    m_rightSound->setVolume(1);
    m_leftSound->setVolume(1);

    selectButton->setText("Play");
    connect(selectButton, &QPushButton::clicked, this, &GlobalFX::onPlay);
}

void GlobalFX::setAudioFX(const QUrl &newAudioFX)
{
    if (m_audioFX == newAudioFX)
        return;
    m_audioFX = newAudioFX;
    m_urlBox->setText(newAudioFX.toDisplayString());

    setname(m_audioFX.fileName());

    SetupAmbient();
    //TODO m_sound->setSource(m_audioFX);
    emit audioFXChanged();
}

QJsonObject GlobalFX::Save()
{
    return FX::Save();
}

void GlobalFX::setVolume(float newVolume)
{
    FX::setVolume(newVolume);
    m_rightSound->setVolume(newVolume);
    m_leftSound->setVolume(newVolume);

    emit volumeChanged();
}

void GlobalFX::setOcclusion(float newOcclusion)
{
    FX::setOcclusion(newOcclusion);

    m_rightSound->setOcclusionIntensity(newOcclusion);
    m_leftSound->setOcclusionIntensity(newOcclusion);
}

void GlobalFX::onPlay()
{
    m_playing = !m_playing;
    if (m_playing) {
        if (!m_left.isValid() || !m_right.isValid()) {
            m_rightSound->pause();
            m_leftSound->pause();
            selectButton->setText("Play");
            m_playing = false;
        } else {
            m_rightSound->play();
            m_leftSound->play();
            m_rightSound->setVolume(m_volume);
            m_leftSound->setVolume(m_volume);
            selectButton->setText("Pause");
        }
    } else {
        m_rightSound->pause();
        m_leftSound->pause();
        selectButton->setText("Play");
    }
}

void GlobalFX::SetupAmbient()
{
    m_right = makeRelativePath({m_audioFX.fileName() + "/right.mp3"});
    m_left = makeRelativePath({m_audioFX.fileName() + "/left.mp3"});

    if (QFileInfo::exists(m_right.path()) && QFileInfo::exists(m_left.path())) {
        m_rightSound->setSource(m_right);
        m_leftSound->setSource(m_left);
        return;
    }

    QProcess ff; /*
    QStringList args;
    args << "-i" << "\"" + m_audioFX.path() + "\"" << "-filter_complex"
         << " \"[0:0]pan=1|c0=c0[left];" << "[0:0]pan=1|c0=c1[right]\" "
         << "-map" << "\"[left]\" " << "\"" + m_left.path() + "\"" << "\"-map" << " \"[right]\" "
         << "\"" + m_right.path() + "\"";*/
    QStringList args = {"-i",
                        m_audioFX.path(),
                        "-filter_complex",
                        "[0:a]pan=mono|c0=FL[left];[0:a]pan=mono|c0=FR[right]",
                        "-map",
                        "[left]",
                        "" + m_left.path() + "",
                        "-map",
                        "[right]",
                        "" + m_right.path() + ""};

    ff.execute("ffmpeg", args);
    ff.waitForFinished(-1);
    ff.close();
    qDebug() << args << "\n";

    m_rightSound->setSource(m_right);
    m_leftSound->setSource(m_left);
}

QUrl GlobalFX::makeRelativePath(const QString &relativePath)
{
    QString base = QCoreApplication::applicationDirPath();
    QString full = QDir::cleanPath(base + "/" + relativePath);

    QFileInfo info(full);
    QDir dir;
    dir.mkpath(info.path()); // erstellt alle fehlenden Ordner

    return full;
}
