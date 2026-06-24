#ifndef FX_H
#define FX_H

#include <QCheckBox>
#include <QGridLayout>
#include <QJsonObject>
#include <QObject>
#include <QSlider>
#include <QWidget>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>

class FX : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(Type type READ type WRITE setType NOTIFY typeChanged FINAL)
    Q_PROPERTY(QUrl audioFX READ audioFX WRITE setAudioFX NOTIFY audioFXChanged FINAL)
    Q_PROPERTY(bool loop READ loop WRITE setLoop NOTIFY loopChanged FINAL)
    Q_PROPERTY(float volume READ volume WRITE setVolume NOTIFY volumeChanged FINAL)
    Q_PROPERTY(float occlusion READ occlusion WRITE setOcclusion NOTIFY occlusionChanged FINAL)
    Q_PROPERTY(QString name READ name WRITE setname NOTIFY nameChanged FINAL)

public:
    explicit FX(QWidget *parent = nullptr);
    enum Type { local, global };
    Q_ENUM(Type)

    Type type() const;
    void setType(Type newType);

    virtual QJsonObject Save();
    QUrl audioFX() const;
    virtual void setAudioFX(const QUrl &newAudioFX);
    void audioFXEditFinished();

    bool loop() const;
    void setLoop(bool newLoop);

    float volume() const;
    virtual void setVolume(float newVolume);
    void setVolumeInt(int newVolume);

    QPushButton *selectButton = nullptr;

    void onSelected();

    float occlusion() const;
    virtual void setOcclusion(float newOcclusion);
    void setocclusionInt(int newOcclusion);

    QString name() const;
    void setname(const QString &newName);

signals:
    void typeChanged();

    void audioFXChanged();

    void loopChanged();

    void volumeChanged();

    void selected();

    void occlusionChanged();

    void nameChanged();

protected:
    Type m_type{Type::local};
    QUrl m_audioFX{""};
    bool m_loop{false};
    float m_volume{1.0f};
    QString m_name{};
    float m_occlusion{0.0f};

    QLabel *m_volumeText = nullptr;
    QLabel *m_urlBox; // TODO File picker
private:
    QSlider *m_volumeSlider = nullptr;
    QSlider *m_occlusionSlider = nullptr;
    QCheckBox *m_loopCheckBox = nullptr;
    QLabel *m_nameLabel = nullptr;
    QLabel *m_occlusionText = nullptr;
    //QGridLayout *m_layout;
};

#endif // FX_H
