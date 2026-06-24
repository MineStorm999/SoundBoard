#ifndef MAP_H
#define MAP_H

#include <QAudioEngine>
#include <QWidget>
#include "fx.h"

class Map : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(float roomSize READ roomSize WRITE setRoomSize NOTIFY roomSizeChanged FINAL)
public:
    explicit Map(QAudioEngine *engine, QWidget *parent = nullptr);

    void setCurrentFX(FX *fx);

    float roomSize() const;
    void setRoomSize(float newRoomSize);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
signals:

    void roomSizeChanged();

private:
    FX *m_currentFX = nullptr;
    QAudioEngine *m_engine = nullptr;
    float m_roomSize;
};

#endif // MAP_H
