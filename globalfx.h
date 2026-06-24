#ifndef GLOBALFX_H
#define GLOBALFX_H

#include "fx.h"

#include <QAudioEngine>
#include <QSpatialSound>

class GlobalFX : public FX
{
public:
    GlobalFX(QAudioEngine *engine, QWidget *parent = nullptr);

    void setAudioFX(const QUrl &newAudioFX) override;

    QJsonObject Save() override;

    void setVolume(float newVolume) override;
    void setOcclusion(float newOcclusion) override;
    void onPlay();

private:
    QSpatialSound *m_rightSound;
    QSpatialSound *m_leftSound;

    QUrl m_right;
    QUrl m_left;

    bool m_playing{false};

    void SetupAmbient();
    QUrl makeRelativePath(const QString &relativePath);
};

#endif // GLOBALFX_H
