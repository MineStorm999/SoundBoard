#include "fx.h"
#include "QLabel"

FX::FX(QWidget *parent)
    : QWidget{parent}
{
    setType(local);
    setMinimumSize(100, 60);
    auto *layout = new QVBoxLayout(this);
    {
        m_nameLabel = new QLabel("Name");
        {
            //layout->addWidget(m_nameLabel);
        }

        auto *volumeLayout = new QHBoxLayout;
        {
            {
                m_volumeSlider = new QSlider(Qt::Horizontal);

                m_volumeSlider->setRange(0, 2000);
                m_volumeSlider->setValue(1000);
                connect(m_volumeSlider, &QSlider::sliderMoved, this, &FX::setVolumeInt);
                volumeLayout->addWidget(m_volumeSlider);
            }
            {
                m_volumeText = new QLabel("Volume: 1");
                volumeLayout->addWidget(m_volumeText);
            }
        }
        layout->addLayout(volumeLayout);

        auto *occlusionLayout = new QHBoxLayout;
        {
            {
                m_occlusionSlider = new QSlider(Qt::Horizontal);

                m_occlusionSlider->setRange(0, 1500);
                m_occlusionSlider->setValue(0);
                connect(m_occlusionSlider, &QSlider::sliderMoved, this, &FX::setocclusionInt);
                occlusionLayout->addWidget(m_occlusionSlider);
            }
            {
                m_occlusionText = new QLabel("Occlusion: 0");
                occlusionLayout->addWidget(m_occlusionText);
            }
        }
        layout->addLayout(occlusionLayout);

        auto *lastRowLayout = new QHBoxLayout;
        {
            {
                m_loopCheckBox = new QCheckBox("loop");
                //lastRowLayout->addWidget(m_loopCheckBox);
            }
            {
                selectButton = new QPushButton("Select");
                connect(selectButton, &QPushButton::clicked, this, &FX::onSelected);
                lastRowLayout->addWidget(selectButton);
            }
        }
        layout->addLayout(lastRowLayout);

        {
            m_urlBox = new QLabel("Path/to/Audio.xy");
            //connect(m_urlBox, &QLineEdit::editingFinished, this, &FX::audioFXEditFinished);
            layout->addWidget(m_urlBox);
        }
    }
    // TODO JSON init
}

FX::Type FX::type() const
{
    return m_type;
}

void FX::setType(Type newType)
{
    if (m_type == newType)
        return;
    m_type = newType;
    emit typeChanged();
}

QJsonObject FX::Save()
{
    QJsonObject obj;
    obj.insert("AudioFX", m_audioFX.path());
    obj.insert("Loop", m_loop);
    obj.insert("Volume", m_volume);
    obj.insert("Occlusion", m_occlusion);

    return obj;
}

QUrl FX::audioFX() const
{
    return m_audioFX;
}

void FX::setAudioFX(const QUrl &newAudioFX)
{
    if (m_audioFX == newAudioFX)
        return;
    m_audioFX = newAudioFX;
    m_urlBox->setText(newAudioFX.toDisplayString());
    setname(m_audioFX.fileName());
    emit audioFXChanged();
}

void FX::audioFXEditFinished()
{
    QUrl url = m_urlBox->text();
    if (!url.isValid()) {
        return;
    }
    setAudioFX(url);
}

bool FX::loop() const
{
    return m_loop;
}

void FX::setLoop(bool newLoop)
{
    if (m_loop == newLoop)
        return;
    m_loop = newLoop;
    emit loopChanged();
}

float FX::volume() const
{
    return m_volume;
}

void FX::setVolume(float newVolume)
{
    if (qFuzzyCompare(m_volume, newVolume))
        return;
    m_volume = newVolume;
    m_volumeText->setText(QString{"Volume %1"}.arg(m_volume, 4, 'f', 2, '0'));
    m_volumeSlider->setValue(newVolume * 1000);
    emit volumeChanged();
}

void FX::setVolumeInt(int newVolume)
{
    /*if (qFuzzyCompare(m_volume, newVolume))
        return;*/
    setVolume((float) newVolume / 1000.0f);
}

void FX::onSelected()
{
    emit selected();
}

float FX::occlusion() const
{
    return m_occlusion;
}

void FX::setOcclusion(float newOcclusion)
{
    if (qFuzzyCompare(m_occlusion, newOcclusion))
        return;
    m_occlusion = newOcclusion;
    m_occlusionText->setText(QString{"Occlusion: %1"}.arg(m_occlusion, 4, 'f', 2, '0'));
    m_occlusionSlider->setValue(newOcclusion * 1000);
    emit occlusionChanged();
}

void FX::setocclusionInt(int newOcclusion)
{
    setOcclusion((float) newOcclusion / 1000.0f);
}

QString FX::name() const
{
    return m_name;
}

void FX::setname(const QString &newName)
{
    if (m_name == newName)
        return;
    m_name = newName;
    m_nameLabel->setText(m_name);
    emit nameChanged();
}
